#if defined(_WIN32)

#include "render.h"

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static HWND window;
static int window_width;
static int window_height;
static int view_x;
static int view_y;
static int view_width = 1;
static int view_height = 1;
static const SbImage *shown;
static uint32_t pressed[256];
static uint32_t pending_surrogate;

static void layout_view(int image_width, int image_height) {
  // keep the stage's shape please
  double fit = fmin((double)window_width / image_width, (double)window_height / image_height);
  view_width = (int)floor((image_width * fit) + 0.5);
  view_height = (int)floor((image_height * fit) + 0.5);
  view_width = view_width < 1 ? 1 : view_width;
  view_height = view_height < 1 ? 1 : view_height;
  view_x = (window_width - view_width) / 2;
  view_y = (window_height - view_height) / 2;
}

static void paint_bars(HDC dc) {
  int view_right = view_x + view_width;
  int view_bottom = view_y + view_height;
  if (view_width < window_width) {
    PatBlt(dc, 0, 0, view_x, window_height, BLACKNESS);
    PatBlt(dc, view_right, 0, window_width - view_right, window_height, BLACKNESS);
  }
  if (view_height < window_height) {
    PatBlt(dc, 0, 0, window_width, view_y, BLACKNESS);
    PatBlt(dc, 0, view_bottom, window_width, window_height - view_bottom, BLACKNESS);
  }
}

static void paint(HDC dc) {
  if (!shown || !shown->pixels) {
    return;
  }
  layout_view(shown->width, shown->height);
  BITMAPINFO info;
  memset(&info, 0, sizeof(info));
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = shown->width;
  // negative height means the first row is the top one
  info.bmiHeader.biHeight = -shown->height;
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;
  paint_bars(dc);
  SetStretchBltMode(dc, COLORONCOLOR);
  StretchDIBits(dc, view_x, view_y, view_width, view_height, 0, 0, shown->width, shown->height, shown->pixels, &info, DIB_RGB_COLORS, SRCCOPY);
}

static uint32_t key_from_virtual(WPARAM code) {
  switch (code) {
    case VK_RETURN:
      return SB_KEY_ENTER;
    case VK_BACK:
      return SB_KEY_BACKSPACE;
    case VK_LEFT:
      return SB_KEY_LEFT;
    case VK_UP:
      return SB_KEY_UP;
    case VK_RIGHT:
      return SB_KEY_RIGHT;
    case VK_DOWN:
      return SB_KEY_DOWN;
    case VK_SPACE:
      return SB_KEY_SPACE;
    default:
      break;
  }
  if (code >= VK_NUMPAD0 && code <= VK_NUMPAD9) {
    return (uint32_t)('0' + (code - VK_NUMPAD0));
  }
  UINT letter = MapVirtualKeyW((UINT)code, MAPVK_VK_TO_CHAR) & 0xFFFF;
  if (letter > 32) {
    return sb_key_upper(letter);
  }
  return 0xFFFFFFFFu;
}

static void pointer_event(LPARAM where, int change) {
  double x = (double)(short)LOWORD(where);
  double y = (double)(short)HIWORD(where);
  double stage_x = ((x - view_x) / view_width) * (double)sb_project.stage_width;
  double stage_y = ((y - view_y) / view_height) * (double)sb_project.stage_height;
  sb_input_pointer(stage_x, stage_y, change);
}

static LRESULT CALLBACK window_proc(HWND handle, UINT message, WPARAM wide, LPARAM value) {
  switch (message) {
    case WM_CLOSE:
      sb_rt.quit = true;
      return 0;
    case WM_SIZE:
      window_width = LOWORD(value);
      window_height = HIWORD(value);
      InvalidateRect(handle, NULL, FALSE);
      return 0;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      PAINTSTRUCT paint_info;
      HDC dc = BeginPaint(handle, &paint_info);
      paint(dc);
      EndPaint(handle, &paint_info);
      return 0;
    }
    case WM_KEYDOWN: {
      uint32_t key = key_from_virtual(wide);
      if (key != 0xFFFFFFFFu) {
        pressed[wide & 0xFF] = key + 1;
        sb_input_key_event(key, true);
      }
      return 0;
    }
    case WM_KEYUP: {
      if (pressed[wide & 0xFF]) {
        sb_input_key_event(pressed[wide & 0xFF] - 1, false);
        pressed[wide & 0xFF] = 0;
      }
      return 0;
    }
    case WM_CHAR: {
      uint32_t unit = (uint32_t)wide;
      if (unit >= 0xD800 && unit <= 0xDBFF) {
        pending_surrogate = unit;
      } else if (unit >= 0xDC00 && unit <= 0xDFFF && pending_surrogate) {
        sb_input_text(0x10000 + ((pending_surrogate - 0xD800) << 10) + (unit - 0xDC00));
        pending_surrogate = 0;
      } else {
        sb_input_text(unit);
      }
      return 0;
    }
    case WM_LBUTTONDOWN:
      SetCapture(handle);
      pointer_event(value, 1);
      return 0;
    case WM_LBUTTONUP:
      ReleaseCapture();
      pointer_event(value, -1);
      return 0;
    case WM_MOUSEMOVE:
      pointer_event(value, 0);
      return 0;
    case WM_KILLFOCUS:
      memset(pressed, 0, sizeof(pressed));
      sb_input_release_all();
      return 0;
    default:
      break;
  }
  return DefWindowProcW(handle, message, wide, value);
}

bool sb_window_open(int width, int height, const char *title) {
  HINSTANCE instance = GetModuleHandleW(NULL);
  WNDCLASSW window_class;
  memset(&window_class, 0, sizeof(window_class));
  window_class.lpfnWndProc = window_proc;
  window_class.hInstance = instance;
  window_class.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
  window_class.lpszClassName = L"sb3c";
  if (!RegisterClassW(&window_class)) {
    return false;
  }
  wchar_t wide_title[256];
  if (!MultiByteToWideChar(CP_UTF8, 0, title, -1, wide_title, 256)) {
    wide_title[0] = 0;
  }
  RECT area = {0, 0, width, height};
  DWORD style = WS_OVERLAPPEDWINDOW;
  AdjustWindowRect(&area, style, FALSE);
  window = CreateWindowExW(0, L"sb3c", wide_title, style, CW_USEDEFAULT, CW_USEDEFAULT, area.right - area.left, area.bottom - area.top, NULL, NULL, instance, NULL);
  if (!window) {
    return false;
  }
  window_width = width;
  window_height = height;
  layout_view(width, height);
  ShowWindow(window, SW_SHOW);
  return true;
}

void sb_window_close(void) {
  if (window) {
    DestroyWindow(window);
    window = NULL;
  }
}

void sb_window_present(const SbImage *image) {
  if (!window) {
    return;
  }
  shown = image;
  HDC dc = GetDC(window);
  paint(dc);
  ReleaseDC(window, dc);
}

void sb_window_poll(void) {
  MSG message;
  while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&message);
    DispatchMessageW(&message);
  }
}

#endif
