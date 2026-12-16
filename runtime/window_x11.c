#if !defined(_WIN32) && !defined(__APPLE__) && !defined(__EMSCRIPTEN__)

#include "render.h"

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct XDisplay XDisplay;
typedef unsigned long XWindow;
typedef unsigned long XAtom;
typedef struct XGraphics *XGc;

typedef struct XImageData {
  int width;
  int height;
  int xoffset;
  int format;
  char *data;
  int byte_order;
  int bitmap_unit;
  int bitmap_bit_order;
  int bitmap_pad;
  int depth;
  int bytes_per_line;
  int bits_per_pixel;
  unsigned long red_mask;
  unsigned long green_mask;
  unsigned long blue_mask;
  char *obdata;
  struct {
    void *create_image;
    int (*destroy_image)(struct XImageData *image);
    void *get_pixel;
    void *put_pixel;
    void *sub_image;
    void *add_pixel;
  } f;
} XImageData;

typedef struct XKeyOrButton {
  int type;
  unsigned long serial;
  int send_event;
  XDisplay *display;
  XWindow window;
  XWindow root;
  XWindow subwindow;
  unsigned long time;
  int x;
  int y;
  int x_root;
  int y_root;
  unsigned int state;
  unsigned int detail;
  int same_screen;
} XKeyOrButton;

typedef struct XConfigure {
  int type;
  unsigned long serial;
  int send_event;
  XDisplay *display;
  XWindow event;
  XWindow window;
  int x;
  int y;
  int width;
  int height;
} XConfigure;

typedef struct XClientMessage {
  int type;
  unsigned long serial;
  int send_event;
  XDisplay *display;
  XWindow window;
  XAtom message_type;
  int format;
  long data[5];
} XClientMessage;

typedef union XAnyEvent {
  int type;
  XKeyOrButton input;
  XConfigure configure;
  XClientMessage client;
  long pad[24];
} XAnyEvent;

enum {
  X_KEY_PRESS = 2,
  X_KEY_RELEASE = 3,
  X_BUTTON_PRESS = 4,
  X_BUTTON_RELEASE = 5,
  X_MOTION = 6,
  X_FOCUS_OUT = 10,
  X_EXPOSE = 12,
  X_CONFIGURE = 22,
  X_CLIENT_MESSAGE = 33
};

#define X_EVENT_MASK ((1L << 0) | (1L << 1) | (1L << 2) | (1L << 3) | (1L << 6) | (1L << 15) | (1L << 17) | (1L << 21))

typedef struct XApi {
  XDisplay *(*open_display)(const char *name);
  int (*close_display)(XDisplay *display);
  int (*default_screen)(XDisplay *display);
  XWindow (*root_window)(XDisplay *display, int screen);
  void *(*default_visual)(XDisplay *display, int screen);
  int (*default_depth)(XDisplay *display, int screen);
  XWindow (*create_simple_window)(XDisplay *display, XWindow parent, int x, int y, unsigned int width, unsigned int height, unsigned int border, unsigned long border_color, unsigned long background);
  int (*store_name)(XDisplay *display, XWindow window, const char *name);
  int (*select_input)(XDisplay *display, XWindow window, long mask);
  int (*map_window)(XDisplay *display, XWindow window);
  XAtom (*intern_atom)(XDisplay *display, const char *name, int only_if_exists);
  int (*set_wm_protocols)(XDisplay *display, XWindow window, XAtom *protocols, int count);
  int (*change_property)(XDisplay *display, XWindow window, XAtom property, XAtom type, int format, int mode, const unsigned char *data, int count);
  XGc (*create_gc)(XDisplay *display, XWindow window, unsigned long mask, void *values);
  XImageData *(*create_image)(XDisplay *display, void *visual, unsigned int depth, int format, int offset, char *data, unsigned int width, unsigned int height, int pad, int bytes_per_line);
  int (*put_image)(XDisplay *display, XWindow window, XGc gc, XImageData *image, int src_x, int src_y, int dst_x, int dst_y, unsigned int width, unsigned int height);
  int (*pending)(XDisplay *display);
  int (*next_event)(XDisplay *display, XAnyEvent *event);
  int (*lookup_string)(XKeyOrButton *event, char *buffer, int size, unsigned long *keysym, void *status);
  int (*flush)(XDisplay *display);
  int (*destroy_window)(XDisplay *display, XWindow window);
  int (*detectable_repeat)(XDisplay *display, int detectable, int *supported);
} XApi;

static XApi x;
static XDisplay *display;
static XWindow window;
static XGc gc;
static void *visual;
static int depth;
static XAtom wm_delete;
static XImageData *ximage;
static int window_width;
static int window_height;
static uint32_t *scaled;
static int scaled_width;
static int scaled_height;
// where the stage sits inside the window
static int view_x;
static int view_y;
static int view_width;
static int view_height;
static uint32_t pressed[256];
static bool needs_present;

static bool load_api(void) {
  void *lib = dlopen("libX11.so.6", RTLD_NOW | RTLD_GLOBAL);
  if (!lib) {
    lib = dlopen("libX11.so", RTLD_NOW | RTLD_GLOBAL);
  }
  if (!lib) {
    return false;
  }
  struct {
    const char *name;
    void **slot;
  } symbols[] = {
    {"XOpenDisplay", (void **)&x.open_display},
    {"XCloseDisplay", (void **)&x.close_display},
    {"XDefaultScreen", (void **)&x.default_screen},
    {"XRootWindow", (void **)&x.root_window},
    {"XDefaultVisual", (void **)&x.default_visual},
    {"XDefaultDepth", (void **)&x.default_depth},
    {"XCreateSimpleWindow", (void **)&x.create_simple_window},
    {"XStoreName", (void **)&x.store_name},
    {"XSelectInput", (void **)&x.select_input},
    {"XMapWindow", (void **)&x.map_window},
    {"XInternAtom", (void **)&x.intern_atom},
    {"XSetWMProtocols", (void **)&x.set_wm_protocols},
    {"XChangeProperty", (void **)&x.change_property},
    {"XCreateGC", (void **)&x.create_gc},
    {"XCreateImage", (void **)&x.create_image},
    {"XPutImage", (void **)&x.put_image},
    {"XPending", (void **)&x.pending},
    {"XNextEvent", (void **)&x.next_event},
    {"XLookupString", (void **)&x.lookup_string},
    {"XFlush", (void **)&x.flush},
    {"XDestroyWindow", (void **)&x.destroy_window},
    {"XkbSetDetectableAutoRepeat", (void **)&x.detectable_repeat}
  };
  for (size_t i = 0; i < sizeof(symbols) / sizeof(symbols[0]); i++) {
    *symbols[i].slot = dlsym(lib, symbols[i].name);
    if (!*symbols[i].slot) {
      return false;
    }
  }
  return true;
}

static void layout_view(int image_width, int image_height) {
  // keep the stage's shape, with black bars if the window disagrees
  double fit = fmin((double)window_width / image_width, (double)window_height / image_height);
  view_width = (int)floor((image_width * fit) + 0.5);
  view_height = (int)floor((image_height * fit) + 0.5);
  view_width = view_width < 1 ? 1 : view_width;
  view_height = view_height < 1 ? 1 : view_height;
  view_x = (window_width - view_width) / 2;
  view_y = (window_height - view_height) / 2;
}

bool sb_window_open(int width, int height, const char *title) {
  if (!load_api()) {
    fprintf(stderr, "libX11 is missing, a window needs it\n");
    return false;
  }
  display = x.open_display(NULL);
  // no display found for some odd reason
  if (!display) {
    fprintf(stderr, "no display found, is DISPLAY set?\n");
    return false;
  }
  int screen = x.default_screen(display);
  visual = x.default_visual(display, screen);
  depth = x.default_depth(display, screen);
  if (depth != 24 && depth != 32) {
    fprintf(stderr, "this display uses %d bit color, only 24 and 32 work\n", depth);
    return false;
  }
  window = x.create_simple_window(display, x.root_window(display, screen), 0, 0, (unsigned int)width, (unsigned int)height, 0, 0, 0);
  x.store_name(display, window, title);
  XAtom name_atom = x.intern_atom(display, "_NET_WM_NAME", 0);
  XAtom utf8_atom = x.intern_atom(display, "UTF8_STRING", 0);
  x.change_property(display, window, name_atom, utf8_atom, 8, 0, (const unsigned char *)title, (int)strlen(title));
  x.select_input(display, window, X_EVENT_MASK);
  wm_delete = x.intern_atom(display, "WM_DELETE_WINDOW", 0);
  x.set_wm_protocols(display, window, &wm_delete, 1);
  int supported = 0;
  x.detectable_repeat(display, 1, &supported);
  gc = x.create_gc(display, window, 0, NULL);
  x.map_window(display, window);
  x.flush(display);
  window_width = width;
  window_height = height;
  layout_view(width, height);
  return true;
}

void sb_window_close(void) {
  if (!display) {
    return;
  }
  x.destroy_window(display, window);
  x.close_display(display);
  display = NULL;
}

// stretches the picture to the window with pixel doubling
static const uint32_t *scale_to_view(const SbImage *image) {
  if (scaled_width != window_width || scaled_height != window_height) {
    free(scaled);
    scaled = malloc(sizeof(uint32_t) * (size_t)window_width * (size_t)window_height);
    scaled_width = window_width;
    scaled_height = window_height;
  }
  memset(scaled, 0, sizeof(uint32_t) * (size_t)window_width * (size_t)window_height);
  for (int y = 0; y < view_height; y++) {
    int src_y = (int)(((int64_t)y * image->height) / view_height);
    const uint32_t *in = image->pixels + ((size_t)src_y * (size_t)image->width);
    uint32_t *out = scaled + ((size_t)(y + view_y) * (size_t)window_width) + (size_t)view_x;
    for (int col = 0; col < view_width; col++) {
      out[col] = in[((int64_t)col * image->width) / view_width];
    }
  }
  return scaled;
}

void sb_window_present(const SbImage *image) {
  if (!display) {
    return;
  }
  layout_view(image->width, image->height);
  const uint32_t *pixels = image->pixels;
  int width = image->width;
  int height = image->height;
  if (window_width != image->width || window_height != image->height) {
    pixels = scale_to_view(image);
    width = window_width;
    height = window_height;
  }
  if (!ximage || ximage->width != width || ximage->height != height) {
    if (ximage) {
      ximage->data = NULL;
      ximage->f.destroy_image(ximage);
    }
    ximage = x.create_image(display, visual, (unsigned int)depth, 2, 0, NULL, (unsigned int)width, (unsigned int)height, 32, width * 4);
  }
  if (!ximage) {
    return;
  }
  ximage->data = (char *)pixels;
  x.put_image(display, window, gc, ximage, 0, 0, 0, 0, (unsigned int)width, (unsigned int)height);
  x.flush(display);
  needs_present = false;
}

static uint32_t key_from_keysym(unsigned long keysym) {
  switch (keysym) {
    case 0xFF0D:
    case 0xFF8D:
      return SB_KEY_ENTER;
    case 0xFF08:
      return SB_KEY_BACKSPACE;
    case 0xFF51:
    case 0xFF96:
      return SB_KEY_LEFT;
    case 0xFF52:
    case 0xFF97:
      return SB_KEY_UP;
    case 0xFF53:
    case 0xFF98:
      return SB_KEY_RIGHT;
    case 0xFF54:
    case 0xFF99:
      return SB_KEY_DOWN;
    case 0x20:
      return SB_KEY_SPACE;
    default:
      break;
  }
  if (keysym >= 0xFFB0 && keysym <= 0xFFB9) {
    // number pad digits
    return (uint32_t)('0' + (keysym - 0xFFB0));
  }
  if (keysym > 0x20 && keysym <= 0xFF) {
    return sb_key_upper((uint32_t)keysym);
  }
  if (keysym >= 0x01000100 && keysym <= 0x0110FFFF) {
    return (uint32_t)(keysym - 0x01000000);
  }
  return 0xFFFFFFFFu;
}

static void pointer_event(const XKeyOrButton *event, int change) {
  double stage_x = (((double)event->x - view_x) / view_width) * (double)sb_project.stage_width;
  double stage_y = (((double)event->y - view_y) / view_height) * (double)sb_project.stage_height;
  sb_input_pointer(stage_x, stage_y, change);
}

void sb_window_poll(void) {
  if (!display) {
    return;
  }
  while (x.pending(display) > 0) {
    XAnyEvent event;
    memset(&event, 0, sizeof(event));
    x.next_event(display, &event);
    switch (event.type) {
      case X_KEY_PRESS: {
        char text[16];
        unsigned long keysym = 0;
        int count = x.lookup_string(&event.input, text, sizeof(text), &keysym, NULL);
        uint32_t key = key_from_keysym(keysym);
        unsigned int code = event.input.detail & 0xFF;
        if (key != 0xFFFFFFFFu) {
          pressed[code] = key + 1;
          sb_input_key_event(key, true);
        }
        if (keysym >= 0x01000100 && keysym <= 0x0110FFFF) {
          sb_input_text((uint32_t)(keysym - 0x01000000));
        } else {
          for (int i = 0; i < count; i++) {
            sb_input_text((uint8_t)text[i]);
          }
        }
        break;
      }
      case X_KEY_RELEASE: {
        // let go of whatever this physical key pressed, shift may have changed since
        unsigned int code = event.input.detail & 0xFF;
        if (pressed[code]) {
          sb_input_key_event(pressed[code] - 1, false);
          pressed[code] = 0;
        }
        break;
      }
      case X_BUTTON_PRESS:
        if (event.input.detail == 1) {
          pointer_event(&event.input, 1);
        }
        break;
      case X_BUTTON_RELEASE:
        if (event.input.detail == 1) {
          pointer_event(&event.input, -1);
        }
        break;
      case X_MOTION:
        pointer_event(&event.input, 0);
        break;
      case X_FOCUS_OUT:
        memset(pressed, 0, sizeof(pressed));
        sb_input_release_all();
        break;
      case X_EXPOSE:
        needs_present = true;
        break;
      case X_CONFIGURE:
        if (event.configure.width != window_width || event.configure.height != window_height) {
          window_width = event.configure.width;
          window_height = event.configure.height;
          needs_present = true;
        }
        break;
      case X_CLIENT_MESSAGE:
        if ((XAtom)event.client.data[0] == wm_delete) {
          sb_rt.quit = true;
        }
        break;
      default:
        break;
    }
  }
  if (needs_present && sb_render.screen.image.pixels) {
    sb_window_present(&sb_render.screen.image);
  }
}

#endif
