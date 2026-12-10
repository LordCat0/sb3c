#include "render.h"

#include <stdlib.h>

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "third_party/stb_truetype.h"

typedef struct Glyph {
  uint32_t codepoint;
  uint32_t size_key;
  bool used;
  int width;
  int height;
  int offset_x;
  int offset_y;
  double advance;
  uint8_t *cover;
} Glyph;

#define GLYPH_SLOTS 4096

static stbtt_fontinfo font;
static bool font_ready;
static Glyph glyphs[GLYPH_SLOTS];
static int glyph_count;

void sb_text_init(void) {
  int32_t index = sb_project.font_asset;
  if (index < 0 || index >= sb_project.asset_count) {
    return;
  }
  const uint8_t *data = sb_project.asset_data + sb_project.assets[index].offset;
  if (stbtt_InitFont(&font, data, stbtt_GetFontOffsetForIndex(data, 0))) {
    font_ready = true;
  }
}

static void glyphs_reset(void) {
  for (int i = 0; i < GLYPH_SLOTS; i++) {
    free(glyphs[i].cover);
  }
  memset(glyphs, 0, sizeof(glyphs));
  glyph_count = 0;
}

static Glyph *glyph_get(uint32_t codepoint, double size) {
  uint32_t size_key = (uint32_t)((size * 16.0) + 0.5);
  if (glyph_count > (GLYPH_SLOTS * 3) / 4) {
    // way too many shapes cached, start over
    glyphs_reset();
  }
  uint32_t slot = ((codepoint * 2654435761u) ^ (size_key * 40503u)) % GLYPH_SLOTS;
  for (;;) {
    Glyph *glyph = &glyphs[slot];
    if (!glyph->used) {
      glyph->used = true;
      glyph->codepoint = codepoint;
      glyph->size_key = size_key;
      float scale = stbtt_ScaleForMappingEmToPixels(&font, (float)size);
      int advance = 0;
      int bearing = 0;
      stbtt_GetCodepointHMetrics(&font, (int)codepoint, &advance, &bearing);
      glyph->advance = (double)advance * scale;
      glyph->cover = stbtt_GetCodepointBitmap(&font, scale, scale, (int)codepoint, &glyph->width, &glyph->height, &glyph->offset_x, &glyph->offset_y);
      glyph_count++;
      return glyph;
    }
    if (glyph->codepoint == codepoint && glyph->size_key == size_key) {
      return glyph;
    }
    slot = (slot + 1) % GLYPH_SLOTS;
  }
}

static uint32_t next_codepoint(const uint16_t *chars, size_t len, size_t *at) {
  uint32_t unit = chars[(*at)++];
  if (unit >= 0xD800 && unit <= 0xDBFF && *at < len) {
    uint32_t low = chars[*at];
    if (low >= 0xDC00 && low <= 0xDFFF) {
      (*at)++;
      return 0x10000 + ((unit - 0xD800) << 10) + (low - 0xDC00);
    }
  }
  return unit;
}

double sb_text_width(const uint16_t *chars, size_t len, double size) {
  if (!font_ready) {
    return (double)len * size * 0.5;
  }
  float scale = stbtt_ScaleForMappingEmToPixels(&font, (float)size);
  double width = 0;
  size_t at = 0;
  while (at < len) {
    uint32_t codepoint = next_codepoint(chars, len, &at);
    int advance = 0;
    int bearing = 0;
    stbtt_GetCodepointHMetrics(&font, (int)codepoint, &advance, &bearing);
    width += (double)advance * scale;
  }
  return width;
}

void sb_text_draw(SbImage *dst, double x, double baseline, const uint16_t *chars, size_t len, double size, uint32_t color) {
  if (!font_ready) {
    return;
  }
  size_t at = 0;
  int base_y = (int)floor(baseline + 0.5);
  while (at < len) {
    uint32_t codepoint = next_codepoint(chars, len, &at);
    Glyph *glyph = glyph_get(codepoint, size);
    int left = (int)floor(x + 0.5) + glyph->offset_x;
    int top = base_y + glyph->offset_y;
    for (int gy = 0; gy < glyph->height && glyph->cover; gy++) {
      int y = top + gy;
      if (y < 0 || y >= dst->height) {
        continue;
      }
      uint32_t *row = dst->pixels + ((size_t)y * (size_t)dst->width);
      const uint8_t *cover = glyph->cover + ((size_t)gy * (size_t)glyph->width);
      for (int gx = 0; gx < glyph->width; gx++) {
        int px = left + gx;
        uint32_t amount = cover[gx];
        if (px < 0 || px >= dst->width || amount == 0) {
          continue;
        }
        row[px] = sb_px_over(row[px], sb_px_scale(color, amount + (amount >> 7)));
      }
    }
    x += glyph->advance;
  }
}

// distance based rounded box
void sb_fill_round_rect(SbImage *dst, double x, double y, double width, double height, double radius, uint32_t color) {
  if (width <= 0 || height <= 0) {
    return;
  }
  radius = fmin(radius, fmin(width, height) / 2.0);
  int x0 = (int)floor(x);
  int y0 = (int)floor(y);
  int x1 = (int)ceil(x + width);
  int y1 = (int)ceil(y + height);
  x0 = x0 < 0 ? 0 : x0;
  y0 = y0 < 0 ? 0 : y0;
  x1 = x1 > dst->width ? dst->width : x1;
  y1 = y1 > dst->height ? dst->height : y1;
  double center_x = x + (width / 2.0);
  double center_y = y + (height / 2.0);
  double half_x = (width / 2.0) - radius;
  double half_y = (height / 2.0) - radius;
  // columns safely away from the rounded ends, a full row of those needs no distance maths
  double inner = half_x + fmin(0, radius - 0.5);
  int solid_first = (int)ceil(center_x - inner) + 1;
  int solid_last = (int)floor(center_x + inner) - 2;
  solid_first = solid_first < x0 ? x0 : solid_first;
  solid_last = solid_last >= x1 ? x1 - 1 : solid_last;
  for (int py = y0; py < y1; py++) {
    uint32_t *row = dst->pixels + ((size_t)py * (size_t)dst->width);
    double dy = fabs(((double)py + 0.5) - center_y) - half_y;
    bool solid = dy <= radius - 0.5 && solid_first <= solid_last;
    for (int px = x0; px < x1; px++) {
      if (solid && px == solid_first) {
        if ((color >> 24) == 255) {
          for (; px <= solid_last; px++) {
            row[px] = color;
          }
        } else {
          for (; px <= solid_last; px++) {
            row[px] = sb_px_over(row[px], color);
          }
        }
        px--;
        continue;
      }
      double dx = fabs(((double)px + 0.5) - center_x) - half_x;
      double outside_x = dx > 0 ? dx : 0;
      double outside_y = dy > 0 ? dy : 0;
      double distance = sqrt((outside_x * outside_x) + (outside_y * outside_y)) + fmin(fmax(dx, dy), 0) - radius;
      double cover = 0.5 - distance;
      if (cover <= 0) {
        continue;
      }
      if (cover >= 1) {
        row[px] = sb_px_over(row[px], color);
      } else {
        row[px] = sb_px_over(row[px], sb_px_scale(color, (uint32_t)((cover * 256.0) + 0.5)));
      }
    }
  }
}
