#include "render.h"

#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_NO_STDIO
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STBI_NO_PSD
#define STBI_NO_TGA
#include "third_party/stb_image.h"

static uint32_t premultiply(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
  if (a == 255) {
    return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
  }
  uint32_t pr = ((uint32_t)r * a + 127) / 255;
  uint32_t pg = ((uint32_t)g * a + 127) / 255;
  uint32_t pb = ((uint32_t)b * a + 127) / 255;
  return ((uint32_t)a << 24) | (pr << 16) | (pg << 8) | pb;
}

static void skin_decode(SbSkin *skin, const SbCostumeInfo *costume) {
  skin->loaded = true;
  if (costume->asset < 0 || costume->asset >= sb_project.asset_count) {
    return;
  }
  const SbAssetInfo *asset = &sb_project.assets[costume->asset];
  int width = 0;
  int height = 0;
  int channels = 0;
  stbi_uc *data = stbi_load_from_memory(sb_project.asset_data + asset->offset, (int)asset->size, &width, &height, &channels, 4);
  if (!data || width <= 0 || height <= 0) {
    stbi_image_free(data);
    return;
  }

  // scratch doubles low resolution bitmaps when it loads them, so we do too
  int grow = (costume->kind == SB_ASSET_BITMAP && costume->resolution == 1) ? 2 : 1;
  SbImage *image = &skin->levels[0];
  image->width = width * grow;
  image->height = height * grow;
  image->pixels = malloc((size_t)image->width * (size_t)image->height * sizeof(uint32_t));
  bool opaque = true;
  for (int y = 0; y < height; y++) {
    const stbi_uc *row = data + ((size_t)y * (size_t)width * 4);
    for (int x = 0; x < width; x++) {
      uint8_t alpha = row[(x * 4) + 3];
      if (alpha != 255) {
        opaque = false;
      }
      uint32_t pixel = premultiply(row[x * 4], row[(x * 4) + 1], row[(x * 4) + 2], alpha);
      for (int gy = 0; gy < grow; gy++) {
        uint32_t *out = image->pixels + ((size_t)((y * grow) + gy) * (size_t)image->width) + ((size_t)x * (size_t)grow);
        for (int gx = 0; gx < grow; gx++) {
          out[gx] = pixel;
        }
      }
    }
  }
  stbi_image_free(data);
  skin->opaque = opaque;
  skin->level_count = 1;
}

SbSkin *sb_skin_for_costume(const SbCostumeInfo *costume) {
  if (costume->asset < 0 || costume->kind == SB_ASSET_NONE) {
    return NULL;
  }
  if (!sb_render.skins) {
    sb_render.skins = calloc((size_t)sb_project.asset_count + 1, sizeof(SbSkin));
  }
  SbSkin *skin = &sb_render.skins[costume->asset];
  if (!skin->loaded) {
    skin_decode(skin, costume);
  }
  if (skin->level_count == 0) {
    return NULL;
  }
  return skin;
}

// half sized copies, built the first time something gets drawn that small
const SbImage *sb_skin_level(SbSkin *skin, int level) {
  if (level < 0) {
    level = 0;
  }
  if (level >= SB_MAX_MIPS) {
    level = SB_MAX_MIPS - 1;
  }
  while (skin->level_count <= level) {
    const SbImage *from = &skin->levels[skin->level_count - 1];
    if (from->width <= 1 && from->height <= 1) {
      break;
    }
    SbImage *to = &skin->levels[skin->level_count];
    to->width = from->width > 1 ? from->width / 2 : 1;
    to->height = from->height > 1 ? from->height / 2 : 1;
    to->pixels = malloc((size_t)to->width * (size_t)to->height * sizeof(uint32_t));
    for (int y = 0; y < to->height; y++) {
      int y0 = y * 2;
      int y1 = (y0 + 1 < from->height) ? y0 + 1 : y0;
      const uint32_t *row0 = from->pixels + ((size_t)y0 * (size_t)from->width);
      const uint32_t *row1 = from->pixels + ((size_t)y1 * (size_t)from->width);
      uint32_t *out = to->pixels + ((size_t)y * (size_t)to->width);
      for (int x = 0; x < to->width; x++) {
        int x0 = x * 2;
        int x1 = (x0 + 1 < from->width) ? x0 + 1 : x0;
        uint32_t a = row0[x0];
        uint32_t b = row0[x1];
        uint32_t c = row1[x0];
        uint32_t d = row1[x1];
        uint32_t rb = ((a & 0x00FF00FFu) + (b & 0x00FF00FFu) + (c & 0x00FF00FFu) + (d & 0x00FF00FFu) + 0x00020002u) >> 2;
        uint32_t ag = (((a >> 8) & 0x00FF00FFu) + ((b >> 8) & 0x00FF00FFu) + ((c >> 8) & 0x00FF00FFu) + ((d >> 8) & 0x00FF00FFu) + 0x00020002u) >> 2;
        out[x] = (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
      }
    }
    skin->level_count++;
  }
  if (level >= skin->level_count) {
    level = skin->level_count - 1;
  }
  return &skin->levels[level];
}

static inline uint32_t alpha_at(const SbImage *image, int64_t x, int64_t y) {
  if (x < 0 || y < 0 || x >= image->width || y >= image->height) {
    return 0;
  }
  return image->pixels[((size_t)y * (size_t)image->width) + (size_t)x] >> 24;
}

bool sb_image_touching_nearest(const SbImage *image, double u, double v) {
  int64_t x = (int64_t)floor(u * (double)(image->width - 1));
  int64_t y = (int64_t)floor(v * (double)(image->height - 1));
  return alpha_at(image, x, y) > 0;
}

bool sb_image_touching_linear(const SbImage *image, double u, double v) {
  int64_t x = (int64_t)floor(u * (double)(image->width - 1));
  int64_t y = (int64_t)floor(v * (double)(image->height - 1));
  return alpha_at(image, x, y) > 0 ||
    alpha_at(image, x + 1, y) > 0 ||
    alpha_at(image, x, y + 1) > 0 ||
    alpha_at(image, x + 1, y + 1) > 0;
}

// png files, only used for screenshots
static uint32_t crc_table[256];

static uint32_t crc_update(uint32_t crc, const uint8_t *data, size_t len) {
  if (!crc_table[1]) {
    for (uint32_t n = 0; n < 256; n++) {
      uint32_t c = n;
      for (int k = 0; k < 8; k++) {
        c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
      }
      crc_table[n] = c;
    }
  }
  for (size_t i = 0; i < len; i++) {
    crc = crc_table[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
  }
  return crc;
}

static void put_be32(uint8_t *out, uint32_t value) {
  out[0] = (uint8_t)(value >> 24);
  out[1] = (uint8_t)(value >> 16);
  out[2] = (uint8_t)(value >> 8);
  out[3] = (uint8_t)value;
}

static void write_chunk(FILE *file, const char *type, const uint8_t *data, size_t len) {
  uint8_t header[8];
  put_be32(header, (uint32_t)len);
  memcpy(header + 4, type, 4);
  fwrite(header, 1, 8, file);
  if (len) {
    fwrite(data, 1, len, file);
  }
  uint32_t crc = crc_update(0xFFFFFFFFu, header + 4, 4);
  crc = crc_update(crc, data, len) ^ 0xFFFFFFFFu;
  uint8_t tail[4];
  put_be32(tail, crc);
  fwrite(tail, 1, 4, file);
}

// no compression!
bool sb_write_png(const char *path, const SbImage *image) {
  FILE *file = fopen(path, "wb");
  if (!file) {
    return false;
  }
  static const uint8_t signature[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
  fwrite(signature, 1, 8, file);

  uint8_t header[13];
  put_be32(header, (uint32_t)image->width);
  put_be32(header + 4, (uint32_t)image->height);
  header[8] = 8;
  header[9] = 2;
  header[10] = 0;
  header[11] = 0;
  header[12] = 0;
  write_chunk(file, "IHDR", header, 13);

  size_t row_bytes = ((size_t)image->width * 3) + 1;
  size_t raw_len = row_bytes * (size_t)image->height;
  size_t block_count = (raw_len + 65534) / 65535;
  size_t out_len = 2 + raw_len + (block_count * 5) + 4;
  uint8_t *out = malloc(out_len);
  uint8_t *raw = malloc(raw_len);
  for (int y = 0; y < image->height; y++) {
    uint8_t *row = raw + ((size_t)y * row_bytes);
    row[0] = 0;
    for (int x = 0; x < image->width; x++) {
      uint32_t pixel = image->pixels[((size_t)y * (size_t)image->width) + (size_t)x];
      row[1 + (x * 3)] = (uint8_t)(pixel >> 16);
      row[2 + (x * 3)] = (uint8_t)(pixel >> 8);
      row[3 + (x * 3)] = (uint8_t)pixel;
    }
  }

  size_t at = 0;
  out[at++] = 0x78;
  out[at++] = 0x01;
  uint32_t adler_a = 1;
  uint32_t adler_b = 0;
  for (size_t offset = 0; offset < raw_len; offset += 65535) {
    size_t len = raw_len - offset > 65535 ? 65535 : raw_len - offset;
    out[at++] = (offset + len >= raw_len) ? 1 : 0;
    out[at++] = (uint8_t)len;
    out[at++] = (uint8_t)(len >> 8);
    out[at++] = (uint8_t)~len;
    out[at++] = (uint8_t)(~len >> 8);
    memcpy(out + at, raw + offset, len);
    at += len;
  }
  for (size_t i = 0; i < raw_len; i++) {
    adler_a = (adler_a + raw[i]) % 65521;
    adler_b = (adler_b + adler_a) % 65521;
  }
  put_be32(out + at, (adler_b << 16) | adler_a);
  at += 4;
  write_chunk(file, "IDAT", out, at);
  write_chunk(file, "IEND", NULL, 0);
  free(raw);
  free(out);
  fclose(file);
  return true;
}
