#if defined(__APPLE__)

#include "render.h"

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <stdio.h>
#include <stdlib.h>

#define CLS(name) ((id)objc_getClass(name))
#define SEL(name) sel_registerName(name)

// objc_msgSend has to be cast to the exact shape of every call
#define MSG_ID(target, name) ((id (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))
#define MSG_VOID(target, name) ((void (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))
#define MSG_VOID_ID(target, name, a) ((void (*)(id, SEL, id))objc_msgSend)((id)(target), SEL(name), (id)(a))
#define MSG_VOID_BOOL(target, name, a) ((void (*)(id, SEL, BOOL))objc_msgSend)((id)(target), SEL(name), (BOOL)(a))
#define MSG_VOID_LONG(target, name, a) ((void (*)(id, SEL, long))objc_msgSend)((id)(target), SEL(name), (long)(a))
#define MSG_LONG(target, name) ((long (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))
#define MSG_BOOL(target, name) ((BOOL (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))
#define MSG_POINT(target, name) ((CGPoint (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))

#if defined(__x86_64__)
#define MSG_RECT(target, name) ((CGRect (*)(id, SEL))objc_msgSend_stret)((id)(target), SEL(name))
#else
#define MSG_RECT(target, name) ((CGRect (*)(id, SEL))objc_msgSend)((id)(target), SEL(name))
#endif

static id app;
static id window;
static id view;
static id layer;
static CGColorSpaceRef color_space;
static uint32_t pressed[256];
static int image_width = 1;
static int image_height = 1;

static id make_string(const char *text) {
  return ((id (*)(id, SEL, const char *))objc_msgSend)(CLS("NSString"), SEL("stringWithUTF8String:"), text);
}

bool sb_window_open(int width, int height, const char *title) {
  app = MSG_ID(CLS("NSApplication"), "sharedApplication");
  if (!app) {
    return false;
  }
  MSG_VOID_LONG(app, "setActivationPolicy:", 0);

  // retina screens count in points, so half the pixels make a same sized window
  CGRect frame = CGRectMake(0, 0, width / 2.0, height / 2.0);
  id allocated = MSG_ID(CLS("NSWindow"), "alloc");
  window = ((id (*)(id, SEL, CGRect, unsigned long, unsigned long, BOOL))objc_msgSend)(allocated, SEL("initWithContentRect:styleMask:backing:defer:"), frame, 15ul, 2ul, NO);
  if (!window) {
    return false;
  }
  MSG_VOID_ID(window, "setTitle:", make_string(title));
  MSG_VOID_BOOL(window, "setReleasedWhenClosed:", NO);
  MSG_VOID_BOOL(window, "setAcceptsMouseMovedEvents:", YES);
  MSG_VOID(window, "center");

  view = MSG_ID(window, "contentView");
  MSG_VOID_BOOL(view, "setWantsLayer:", YES);
  layer = MSG_ID(view, "layer");
  MSG_VOID_ID(layer, "setContentsGravity:", make_string("resizeAspect"));
  MSG_VOID_ID(layer, "setMagnificationFilter:", make_string("nearest"));
  CGColorRef black = CGColorCreateGenericRGB(0, 0, 0, 1);
  ((void (*)(id, SEL, CGColorRef))objc_msgSend)(layer, SEL("setBackgroundColor:"), black);
  CGColorRelease(black);

  color_space = CGColorSpaceCreateDeviceRGB();
  MSG_VOID_ID(window, "makeKeyAndOrderFront:", nil);
  MSG_VOID_BOOL(app, "activateIgnoringOtherApps:", YES);
  MSG_VOID(app, "finishLaunching");
  image_width = width;
  image_height = height;
  return true;
}

void sb_window_close(void) {
  if (window) {
    MSG_VOID(window, "close");
    window = nil;
  }
}

void sb_window_present(const SbImage *image) {
  if (!window) {
    return;
  }
  image_width = image->width;
  image_height = image->height;
  size_t bytes = (size_t)image->width * (size_t)image->height * 4;
  // the layer keeps its own copy, since ours is about to be drawn over
  CFDataRef data = CFDataCreate(NULL, (const UInt8 *)image->pixels, (CFIndex)bytes);
  CGDataProviderRef provider = CGDataProviderCreateWithCFData(data);
  CGImageRef picture = CGImageCreate((size_t)image->width, (size_t)image->height, 8, 32, (size_t)image->width * 4, color_space,
    kCGBitmapByteOrder32Little | kCGImageAlphaNoneSkipFirst, provider, NULL, false, kCGRenderingIntentDefault);
  MSG_VOID_ID(layer, "setContents:", picture);
  CGImageRelease(picture);
  CGDataProviderRelease(provider);
  CFRelease(data);
}

static uint32_t key_from_event(id event) {
  long code = (long)((unsigned short (*)(id, SEL))objc_msgSend)(event, SEL("keyCode"));
  switch (code) {
    case 36:
    case 76:
      return SB_KEY_ENTER;
    case 51:
      return SB_KEY_BACKSPACE;
    case 123:
      return SB_KEY_LEFT;
    case 124:
      return SB_KEY_RIGHT;
    case 125:
      return SB_KEY_DOWN;
    case 126:
      return SB_KEY_UP;
    case 49:
      return SB_KEY_SPACE;
    default:
      break;
  }
  id characters = MSG_ID(event, "charactersIgnoringModifiers");
  if (!characters || MSG_LONG(characters, "length") < 1) {
    return 0xFFFFFFFFu;
  }
  uint32_t unit = (uint32_t)((unsigned short (*)(id, SEL, unsigned long))objc_msgSend)(characters, SEL("characterAtIndex:"), 0ul);
  if (unit <= 32 || (unit >= 0xF700 && unit <= 0xF8FF)) {
    return 0xFFFFFFFFu;
  }
  return sb_key_upper(unit);
}

static void send_text(id event) {
  id characters = MSG_ID(event, "characters");
  if (!characters) {
    return;
  }
  long length = MSG_LONG(characters, "length");
  for (long i = 0; i < length; i++) {
    uint32_t unit = (uint32_t)((unsigned short (*)(id, SEL, unsigned long))objc_msgSend)(characters, SEL("characterAtIndex:"), (unsigned long)i);
    if (unit >= 32 && unit != 127 && !(unit >= 0xF700 && unit <= 0xF8FF)) {
      sb_input_text(unit);
    }
  }
}

static void pointer_event(id event, int change) {
  CGPoint where = MSG_POINT(event, "locationInWindow");
  CGRect bounds = MSG_RECT(view, "frame");
  if (bounds.size.width <= 0 || bounds.size.height <= 0) {
    return;
  }
  // the picture is centered and keeps its shape inside the view
  double fit = fmin(bounds.size.width / image_width, bounds.size.height / image_height);
  double shown_width = image_width * fit;
  double shown_height = image_height * fit;
  double left = (bounds.size.width - shown_width) / 2.0;
  double top = (bounds.size.height - shown_height) / 2.0;
  double from_top = bounds.size.height - where.y;
  double stage_x = ((where.x - left) / shown_width) * (double)sb_project.stage_width;
  double stage_y = ((from_top - top) / shown_height) * (double)sb_project.stage_height;
  sb_input_pointer(stage_x, stage_y, change);
}

void sb_window_poll(void) {
  if (!window) {
    return;
  }
  id pool = MSG_ID(MSG_ID(CLS("NSAutoreleasePool"), "alloc"), "init");
  id mode = make_string("kCFRunLoopDefaultMode");
  for (;;) {
    id event = ((id (*)(id, SEL, unsigned long long, id, id, BOOL))objc_msgSend)(app, SEL("nextEventMatchingMask:untilDate:inMode:dequeue:"), ~0ull, nil, mode, YES);
    if (!event) {
      break;
    }
    long type = MSG_LONG(event, "type");
    bool forward = true;
    if (type == 10) {
      uint32_t key = key_from_event(event);
      unsigned int code = (unsigned int)((unsigned short (*)(id, SEL))objc_msgSend)(event, SEL("keyCode")) & 0xFF;
      if (key != 0xFFFFFFFFu) {
        pressed[code] = key + 1;
        sb_input_key_event(key, true);
      }
      send_text(event);
      forward = false;
    } else if (type == 11) {
      unsigned int code = (unsigned int)((unsigned short (*)(id, SEL))objc_msgSend)(event, SEL("keyCode")) & 0xFF;
      if (pressed[code]) {
        sb_input_key_event(pressed[code] - 1, false);
        pressed[code] = 0;
      }
      forward = false;
    } else if (type == 1) {
      pointer_event(event, 1);
    } else if (type == 2) {
      pointer_event(event, -1);
    } else if (type == 5 || type == 6) {
      pointer_event(event, 0);
    }
    if (forward) {
      MSG_VOID_ID(app, "sendEvent:", event);
    }
  }
  MSG_VOID(app, "updateWindows");
  if (!MSG_BOOL(window, "isVisible")) {
    sb_rt.quit = true;
  }
  MSG_VOID(pool, "drain");
}

#endif
