#include "sb_internal.h"

#include <stdio.h>
#include <stdlib.h>

#include "unicode_data.h"

static const uint16_t chars_true[] = {'t', 'r', 'u', 'e'};
static const uint16_t chars_false[] = {'f', 'a', 'l', 's', 'e'};
static const uint16_t chars_nan[] = {'N', 'a', 'N'};
static const uint16_t chars_inf[] = {'I', 'n', 'f', 'i', 'n', 'i', 't', 'y'};
static const uint16_t chars_neg_inf[] = {'-', 'I', 'n', 'f', 'i', 'n', 'i', 't', 'y'};
static const uint16_t chars_zero[] = {'0'};

#define STATIC_FLAGS (SB_STR_NUM_KNOWN | SB_STR_ASCII_KNOWN | SB_STR_ASCII | SB_STR_STATIC)

SbString sb_const_true;
SbString sb_const_false;

SbString sb_str_empty = {0, STATIC_FLAGS, 0.0, chars_true};
SbString sb_str_true = {4, STATIC_FLAGS, NAN, chars_true};
SbString sb_str_false = {5, STATIC_FLAGS, NAN, chars_false};
static SbString str_nan = {3, STATIC_FLAGS, NAN, chars_nan};
static SbString str_inf = {8, STATIC_FLAGS, INFINITY, chars_inf};
static SbString str_neg_inf = {9, STATIC_FLAGS, -INFINITY, chars_neg_inf};
static SbString str_zero = {1, STATIC_FLAGS, 0.0, chars_zero};

// one ready made string per latin-1 letter, letter-of loops hit these constantly
static SbString char_cache[256];
static uint16_t char_cache_units[256];
static bool char_cache_ready;

// and the first few whole numbers as text
#define INT_CACHE_SIZE 1024
static SbString *int_cache[INT_CACHE_SIZE];

SB_COLD double sb_zero_cold(void) {
  return 0.0;
}

SbString *sb_str_alloc(size_t len, uint16_t **chars_out) {
  SbString *s = sb_gc_alloc(sizeof(SbString) + len * sizeof(uint16_t));
  uint16_t *chars = (uint16_t *)(s + 1);
  s->len = (uint32_t)len;
  s->flags = 0;
  s->num = 0.0;
  s->chars = chars;
  *chars_out = chars;
  return s;
}

SbString *sb_str_new(const uint16_t *chars, size_t len) {
  if (len == 0) {
    return &sb_str_empty;
  }
  if (len == 1) {
    return sb_str_char(chars[0]);
  }
  uint16_t *out;
  SbString *s = sb_str_alloc(len, &out);
  memcpy(out, chars, len * sizeof(uint16_t));
  return s;
}

static void char_cache_init(void) {
  for (int i = 0; i < 256; i++) {
    char_cache_units[i] = (uint16_t)i;
    char_cache[i].len = 1;
    char_cache[i].flags = SB_STR_STATIC;
    char_cache[i].chars = &char_cache_units[i];
  }
  char_cache_ready = true;
}

SbString *sb_str_char(uint16_t unit) {
  if (unit < 256) {
    if (SB_UNLIKELY(!char_cache_ready)) {
      char_cache_init();
    }
    return &char_cache[unit];
  }
  uint16_t *out;
  SbString *s = sb_str_alloc(1, &out);
  out[0] = unit;
  return s;
}

SbString *sb_str_from_utf8(const char *utf8, size_t byte_len) {
  const uint8_t *p = (const uint8_t *)utf8;
  const uint8_t *end = p + byte_len;
  // worst case is one unit per byte
  uint16_t stack_buf[256];
  uint16_t *buf = stack_buf;
  stack_buf[0] = 0;
  if (byte_len > 256) {
    buf = malloc(byte_len * sizeof(uint16_t));
  }
  size_t n = 0;
  while (p < end) {
    uint32_t c = *p++;
    uint32_t cp = c;
    int extra = 0;
    if (c >= 0xF0) {
      cp = c & 0x07;
      extra = 3;
    } else if (c >= 0xE0) {
      cp = c & 0x0F;
      extra = 2;
    } else if (c >= 0xC0) {
      cp = c & 0x1F;
      extra = 1;
    }
    while (extra-- > 0 && p < end) {
      cp = (cp << 6) | (*p++ & 0x3F);
    }
    if (cp >= 0x10000) {
      cp -= 0x10000;
      buf[n++] = (uint16_t)(0xD800 + (cp >> 10));
      buf[n++] = (uint16_t)(0xDC00 + (cp & 0x3FF));
    } else {
      buf[n++] = (uint16_t)cp;
    }
  }
  SbString *s = sb_str_new(buf, n);
  if (buf != stack_buf) {
    free(buf);
  }
  return s;
}

SbString *sb_str_from_cstr(const char *utf8) {
  return sb_str_from_utf8(utf8, strlen(utf8));
}

char *sb_str_to_utf8(const SbString *s, size_t *len_out) {
  char *out = malloc((size_t)s->len * 3 + 1);
  size_t n = 0;
  for (uint32_t i = 0; i < s->len; i++) {
    uint32_t cp = s->chars[i];
    if (cp >= 0xD800 && cp < 0xDC00 && i + 1 < s->len) {
      uint32_t lo = s->chars[i + 1];
      if (lo >= 0xDC00 && lo < 0xE000) {
        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
        i++;
      }
    }
    if (cp < 0x80) {
      out[n++] = (char)cp;
    } else if (cp < 0x800) {
      out[n++] = (char)(0xC0 | (cp >> 6));
      out[n++] = (char)(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
      out[n++] = (char)(0xE0 | (cp >> 12));
      out[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
      out[n++] = (char)(0x80 | (cp & 0x3F));
    } else {
      out[n++] = (char)(0xF0 | (cp >> 18));
      out[n++] = (char)(0x80 | ((cp >> 12) & 0x3F));
      out[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
      out[n++] = (char)(0x80 | (cp & 0x3F));
    }
  }
  out[n] = 0;
  if (len_out) {
    *len_out = n;
  }
  return out;
}

#define STR_BUFFER_MIN 1024u

typedef struct StrBuffer {
  size_t used;
  size_t cap;
} StrBuffer;

static SbString *join_copy(SbString *a, SbString *b) {
  size_t a_len = a->len;
  size_t b_len = b->len;
  uint16_t *out;
  SbString *s = sb_str_alloc(a_len + b_len, &out);
  memcpy(out, a->chars, a_len * sizeof(uint16_t));
  memcpy(out + a_len, b->chars, b_len * sizeof(uint16_t));
  s->flags = SB_STR_JOINED;
  return s;
}

static SbString *view_new(StrBuffer *buffer, size_t len) {
  SbString *s = sb_gc_alloc(sizeof(SbString));
  s->len = (uint32_t)len;
  s->flags = SB_STR_JOINED | SB_STR_VIEW;
  s->num = 0.0;
  s->chars = (const uint16_t *)(buffer + 1);
  return s;
}

static SB_COLD SbString *join_long(SbString *a, SbString *b) {
  size_t a_len = a->len;
  size_t b_len = b->len;
  size_t total = a_len + b_len;
  if (a->flags & SB_STR_VIEW) {
    StrBuffer *buffer = (StrBuffer *)(uintptr_t)a->chars - 1;
    if (buffer->used != a_len) {
      return join_copy(a, b);
    }
    if (total <= buffer->cap) {
      SbString *s = view_new(buffer, total);
      memcpy((uint16_t *)(buffer + 1) + a_len, b->chars, b_len * sizeof(uint16_t));
      buffer->used = total;
      return s;
    }
  }
  size_t cap = total * 2;
  StrBuffer *buffer = sb_gc_alloc(sizeof(StrBuffer) + (cap * sizeof(uint16_t)));
  uint16_t *out = (uint16_t *)(buffer + 1);
  memcpy(out, a->chars, a_len * sizeof(uint16_t));
  memcpy(out + a_len, b->chars, b_len * sizeof(uint16_t));
  buffer->used = total;
  buffer->cap = cap;
  return view_new(buffer, total);
}

SbString *sb_str_join(SbString *a, SbString *b) {
  if (a->len == 0) {
    return b;
  }
  if (b->len == 0) {
    return a;
  }
  if (SB_UNLIKELY((size_t)a->len + b->len >= STR_BUFFER_MIN) && (a->flags & SB_STR_JOINED)) {
    return join_long(a, b);
  }
  return join_copy(a, b);
}

bool sb_str_eq_exact(const SbString *a, const SbString *b) {
  if (a == b) {
    return true;
  }
  if (a->len != b->len) {
    return false;
  }
  return memcmp(a->chars, b->chars, (size_t)a->len * sizeof(uint16_t)) == 0;
}

bool sb_str_is_ascii(SbString *s) {
  if (s->flags & SB_STR_ASCII_KNOWN) {
    return (s->flags & SB_STR_ASCII) != 0;
  }
  bool ascii = true;
  for (uint32_t i = 0; i < s->len; i++) {
    if (s->chars[i] >= 0x80) {
      ascii = false;
      break;
    }
  }
  s->flags |= SB_STR_ASCII_KNOWN | (ascii ? SB_STR_ASCII : 0);
  return ascii;
}

static bool is_js_space(uint16_t c) {
  if (c == 0x20 || (c >= 0x09 && c <= 0x0D)) {
    return true;
  }
  if (c < 0xA0) {
    return false;
  }
  return c == 0xA0 || c == 0x1680 || (c >= 0x2000 && c <= 0x200A) || c == 0x2028 || c == 0x2029 ||
    c == 0x202F || c == 0x205F || c == 0x3000 || c == 0xFEFF;
}

bool sb_str_is_blank(const SbString *s) {
  for (uint32_t i = 0; i < s->len; i++) {
    if (!is_js_space(s->chars[i])) {
      return false;
    }
  }
  return true;
}

static int digit_value(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'a' && c <= 'z') {
    return c - 'a' + 10;
  }
  if (c >= 'A' && c <= 'Z') {
    return c - 'A' + 10;
  }
  return 99;
}

static double parse_radix(const char *p, size_t len, int radix) {
  if (len == 0) {
    return NAN;
  }
  double value = 0.0;
  for (size_t i = 0; i < len; i++) {
    int digit = digit_value(p[i]);
    if (digit >= radix) {
      return NAN;
    }
    value = value * radix + digit;
  }
  return value;
}

// the same answer Number(text) gives in javascript
static double parse_js_number(const uint16_t *chars, size_t len) {
  while (len > 0 && is_js_space(chars[0])) {
    chars++;
    len--;
  }
  while (len > 0 && is_js_space(chars[len - 1])) {
    len--;
  }
  if (len == 0) {
    return 0.0;
  }

  // plain whole numbers are by far the usual case
  if (len <= 15) {
    uint64_t whole = 0;
    size_t i = 0;
    for (; i < len; i++) {
      uint32_t digit = (uint32_t)chars[i] - '0';
      if (digit > 9) {
        break;
      }
      whole = whole * 10 + digit;
    }
    if (i == len) {
      return (double)whole;
    }
  }

  char stack_buf[128];
  char *buf = stack_buf;
  if (len >= sizeof(stack_buf)) {
    buf = malloc(len + 1);
  }
  double result = NAN;
  for (size_t i = 0; i < len; i++) {
    if (chars[i] >= 0x80) {
      goto done;
    }
    buf[i] = (char)chars[i];
  }
  buf[len] = 0;

  if (len > 2 && buf[0] == '0') {
    char kind = buf[1] | 0x20;
    if (kind == 'x') {
      result = parse_radix(buf + 2, len - 2, 16);
      goto done;
    }
    if (kind == 'b') {
      result = parse_radix(buf + 2, len - 2, 2);
      goto done;
    }
    if (kind == 'o') {
      result = parse_radix(buf + 2, len - 2, 8);
      goto done;
    }
  }

  {
    size_t i = 0;
    bool negative = false;
    if (buf[i] == '+' || buf[i] == '-') {
      negative = buf[i] == '-';
      i++;
    }
    if (strcmp(buf + i, "Infinity") == 0) {
      result = negative ? -INFINITY : INFINITY;
      goto done;
    }
    // check the shape by hand, strtod is far too forgiving
    size_t int_digits = 0;
    size_t frac_digits = 0;
    while (buf[i] >= '0' && buf[i] <= '9') {
      i++;
      int_digits++;
    }
    if (buf[i] == '.') {
      i++;
      while (buf[i] >= '0' && buf[i] <= '9') {
        i++;
        frac_digits++;
      }
    }
    if (int_digits + frac_digits == 0) {
      goto done;
    }
    if (buf[i] == 'e' || buf[i] == 'E') {
      i++;
      if (buf[i] == '+' || buf[i] == '-') {
        i++;
      }
      size_t exp_digits = 0;
      while (buf[i] >= '0' && buf[i] <= '9') {
        i++;
        exp_digits++;
      }
      if (exp_digits == 0) {
        goto done;
      }
    }
    if (i != len) {
      goto done;
    }
    result = strtod(buf, NULL);
  }

done:
  if (buf != stack_buf) {
    free(buf);
  }
  return result;
}

double sb_str_to_num_or_nan(SbString *s) {
  if (SB_LIKELY(s->flags & SB_STR_NUM_KNOWN)) {
    return s->num;
  }
  double n = parse_js_number(s->chars, s->len);
  s->num = n;
  s->flags |= SB_STR_NUM_KNOWN;
  return n;
}

double sb_str_to_num(SbString *s) {
  double n = sb_str_to_num_or_nan(s);
  if (n != n) {
    return 0.0;
  }
  return n;
}

double sb_to_num_slow(SbValue v) {
  if (sb_is_str(v)) {
    return sb_str_to_num(sb_as_str(v));
  }
  if (sb_is_bool(v)) {
    return sb_as_bool(v) ? 1.0 : 0.0;
  }
  return 0.0;
}

double sb_to_num_or_nan(SbValue v) {
  if (sb_is_str(v)) {
    return sb_str_to_num_or_nan(sb_as_str(v));
  }
  if (sb_is_bool(v)) {
    return sb_as_bool(v) ? 1.0 : 0.0;
  }
  return v.d;
}

static SbString *str_from_ascii(const char *text, size_t len) {
  uint16_t *out;
  SbString *s = sb_str_alloc(len, &out);
  for (size_t i = 0; i < len; i++) {
    out[i] = (uint8_t)text[i];
  }
  s->flags |= SB_STR_ASCII_KNOWN | SB_STR_ASCII;
  return s;
}

static SbString *int_to_str(int64_t value) {
  char buf[24];
  char *end = buf + sizeof(buf);
  char *p = end;
  uint64_t magnitude = value < 0 ? (uint64_t)(-value) : (uint64_t)value;
  do {
    *--p = (char)('0' + magnitude % 10);
    magnitude /= 10;
  } while (magnitude);
  if (value < 0) {
    *--p = '-';
  }
  SbString *s = str_from_ascii(p, (size_t)(end - p));
  s->num = (double)value;
  s->flags |= SB_STR_NUM_KNOWN;
  return s;
}

static SbString *int_cached(int64_t value) {
  SbString *cached = int_cache[value];
  if (cached) {
    return cached;
  }
  // these live forever, so keep them off the collected heap
  char buf[8];
  int len = snprintf(buf, sizeof(buf), "%d", (int)value);
  SbString *s = malloc(sizeof(SbString) + (size_t)len * sizeof(uint16_t));
  uint16_t *chars = (uint16_t *)(s + 1);
  for (int i = 0; i < len; i++) {
    chars[i] = (uint8_t)buf[i];
  }
  s->len = (uint32_t)len;
  s->flags = STATIC_FLAGS;
  s->num = (double)value;
  s->chars = chars;
  int_cache[value] = s;
  return s;
}

// writes the shortest digits that still read back as the same double
size_t sb_format_number(double d, char *out) {
  if (d != d) {
    memcpy(out, "NaN", 3);
    return 3;
  }
  if (d == 0.0) {
    out[0] = '0';
    return 1;
  }
  size_t n = 0;
  if (d < 0) {
    out[n++] = '-';
    d = -d;
  }
  if (d == INFINITY) {
    memcpy(out + n, "Infinity", 8);
    return n + 8;
  }

  // numbers like 2.5 or 0.001 only need a few digits, so try those before asking the C library
  if (d >= 1e-6 && d < 1e15) {
    double scale = 1.0;
    uint64_t divisor = 1;
    for (int places = 0; places <= 15; places++) {
      double scaled = rint(d * scale);
      if (scaled >= 1125899906842624.0) {
        break;
      }
      if (scaled / scale == d) {
        uint64_t digits = (uint64_t)scaled;
        char whole[24];
        int count = 0;
        uint64_t left = digits / divisor;
        do {
          whole[count++] = (char)('0' + (left % 10));
          left /= 10;
        } while (left);
        while (count > 0) {
          out[n++] = whole[--count];
        }
        if (places > 0) {
          out[n++] = '.';
          uint64_t rest = digits % divisor;
          for (int i = places - 1; i >= 0; i--) {
            out[n + (size_t)i] = (char)('0' + (rest % 10));
            rest /= 10;
          }
          n += (size_t)places;
        }
        return n;
      }
      scale *= 10.0;
      divisor *= 10;
    }
  }

  char sci[40];
  int precision = d < 2.2250738585072014e-308 ? 1 : 15;
  for (; precision <= 17; precision++) {
    snprintf(sci, sizeof(sci), "%.*e", precision - 1, d);
    if (precision == 17 || strtod(sci, NULL) == d) {
      break;
    }
  }

  // pull the digits and exponent back out of d.dddde+xx
  char digits[24];
  int count = 0;
  const char *p = sci;
  for (; *p && *p != 'e'; p++) {
    if (*p != '.') {
      digits[count++] = *p;
    }
  }
  int exponent = atoi(p + 1);
  while (count > 1 && digits[count - 1] == '0') {
    count--;
  }
  int point = exponent + 1;

  if (count <= point && point <= 21) {
    memcpy(out + n, digits, (size_t)count);
    n += (size_t)count;
    for (int i = count; i < point; i++) {
      out[n++] = '0';
    }
  } else if (point > 0 && point <= 21) {
    memcpy(out + n, digits, (size_t)point);
    n += (size_t)point;
    out[n++] = '.';
    memcpy(out + n, digits + point, (size_t)(count - point));
    n += (size_t)(count - point);
  } else if (point > -6 && point <= 0) {
    out[n++] = '0';
    out[n++] = '.';
    for (int i = point; i < 0; i++) {
      out[n++] = '0';
    }
    memcpy(out + n, digits, (size_t)count);
    n += (size_t)count;
  } else {
    out[n++] = digits[0];
    if (count > 1) {
      out[n++] = '.';
      memcpy(out + n, digits + 1, (size_t)(count - 1));
      n += (size_t)(count - 1);
    }
    out[n++] = 'e';
    int e = point - 1;
    out[n++] = e < 0 ? '-' : '+';
    n += (size_t)snprintf(out + n, 8, "%d", e < 0 ? -e : e);
  }
  return n;
}

SbString *sb_num_to_str(double d) {
  if (d == floor(d) && fabs(d) < 1e15) {
    int64_t whole = (int64_t)d;
    if (whole >= 0 && whole < INT_CACHE_SIZE) {
      return int_cached(whole);
    }
    return int_to_str(whole);
  }
  if (d != d) {
    return &str_nan;
  }
  if (d == INFINITY) {
    return &str_inf;
  }
  if (d == -INFINITY) {
    return &str_neg_inf;
  }
  char buf[40];
  size_t len = sb_format_number(d, buf);
  SbString *s = str_from_ascii(buf, len);
  s->num = d;
  s->flags |= SB_STR_NUM_KNOWN;
  return s;
}

SbString *sb_num_letter(double d, double index) {
  if (SB_LIKELY(d >= 0.0 && d < 1e15 && d == floor(d))) {
    uint64_t whole = (uint64_t)d;
    uint64_t place = 1;
    double count = 1.0;
    while (whole / place >= 10) {
      place *= 10;
      count += 1.0;
    }
    if (!(index >= 1.0 && index <= count)) {
      return &sb_str_empty;
    }
    for (size_t skip = (size_t)index - 1; skip > 0; skip--) {
      place /= 10;
    }
    return sb_str_char((uint16_t)('0' + ((whole / place) % 10)));
  }
  return sb_str_letter(sb_num_to_str(d), index);
}

SbString *sb_to_str_slow(SbValue v) {
  if (sb_is_str(v)) {
    return sb_as_str(v);
  }
  if (sb_is_bool(v)) {
    return sb_as_bool(v) ? &sb_str_true : &sb_str_false;
  }
  if (v.d == 0.0) {
    return &str_zero;
  }
  return sb_num_to_str(v.d);
}

SB_INLINE uint16_t lower_unit(uint16_t c) {
  if (c < 0x80) {
    if (c >= 'A' && c <= 'Z') {
      return (uint16_t)(c + 32);
    }
    return c;
  }
  return (uint16_t)(c + sb_lower_blocks[sb_lower_block_index[c >> 8]][c & 0xFF]);
}

static bool unit_is_cased(uint16_t c) {
  return (sb_cased_bits[c >> 5] >> (c & 31)) & 1;
}

static bool str_needs_full_lower(const SbString *s) {
  for (uint32_t i = 0; i < s->len; i++) {
    uint16_t c = s->chars[i];
    if (c == 0x0130 || c == 0x03A3 || (c >= 0xD800 && c <= 0xDBFF)) {
      return true;
    }
  }
  return false;
}

SbString *sb_str_lower(const SbString *s) {
  size_t cap = (size_t)s->len * 2 + 1;
  uint16_t *buf = malloc(cap * sizeof(uint16_t));
  size_t n = 0;
  for (uint32_t i = 0; i < s->len; i++) {
    uint16_t c = s->chars[i];
    if (c == 0x0130) {
      buf[n++] = 'i';
      buf[n++] = 0x0307;
    } else if (c == 0x03A3) {
      // hi
      bool before = i > 0 && unit_is_cased(s->chars[i - 1]);
      bool after = i + 1 < s->len && unit_is_cased(s->chars[i + 1]);
      buf[n++] = (before && !after) ? 0x03C2 : 0x03C3;
    } else if (c >= 0xD800 && c <= 0xDBFF && i + 1 < s->len &&
      s->chars[i + 1] >= 0xDC00 && s->chars[i + 1] <= 0xDFFF) {
      uint32_t cp = 0x10000 + (((uint32_t)c - 0xD800) << 10) + ((uint32_t)s->chars[i + 1] - 0xDC00);
      for (int r = 0; r < SB_ASTRAL_LOWER_COUNT; r++) {
        if (cp >= sb_astral_lower[r].start && cp <= sb_astral_lower[r].end) {
          cp = (uint32_t)((int32_t)cp + sb_astral_lower[r].delta);
          break;
        }
      }
      cp -= 0x10000;
      buf[n++] = (uint16_t)(0xD800 + (cp >> 10));
      buf[n++] = (uint16_t)(0xDC00 + (cp & 0x3FF));
      i++;
    } else {
      buf[n++] = lower_unit(c);
    }
  }
  SbString *out = sb_str_new(buf, n);
  free(buf);
  return out;
}

int sb_str_cmp_ci(const SbString *a, const SbString *b) {
  if (SB_UNLIKELY(str_needs_full_lower(a) || str_needs_full_lower(b))) {
    SbString *la = sb_str_lower(a);
    SbString *lb = sb_str_lower(b);
    uint32_t n = la->len < lb->len ? la->len : lb->len;
    for (uint32_t i = 0; i < n; i++) {
      if (la->chars[i] != lb->chars[i]) {
        return la->chars[i] < lb->chars[i] ? -1 : 1;
      }
    }
    return (la->len > lb->len) - (la->len < lb->len);
  }
  uint32_t n = a->len < b->len ? a->len : b->len;
  for (uint32_t i = 0; i < n; i++) {
    uint16_t x = a->chars[i];
    uint16_t y = b->chars[i];
    if (x != y) {
      x = lower_unit(x);
      y = lower_unit(y);
      if (x != y) {
        return x < y ? -1 : 1;
      }
    }
  }
  return (a->len > b->len) - (a->len < b->len);
}

bool sb_str_eq_ci(const SbString *a, const SbString *b) {
  if (a == b) {
    return true;
  }
  return sb_str_cmp_ci(a, b) == 0;
}

bool sb_str_is_plain(const SbString *s) {
  for (uint32_t i = 0; i < s->len; i++) {
    uint16_t c = s->chars[i];
    if (c == 0x0130 || c == 0x03A3 || c == 0x0307 || (c >= 0xD800 && c <= 0xDFFF)) {
      return false;
    }
  }
  return true;
}

bool sb_str_eq_ci_plain(const SbString *s, const SbString *plain) {
  uint32_t len = plain->len;
  for (uint32_t i = 0; i < len; i++) {
    uint16_t x = s->chars[i];
    uint16_t y = plain->chars[i];
    if (x == y) {
      continue;
    }
    if (SB_UNLIKELY(x == 0x0130 || x == 0x03A3 || (x >= 0xD800 && x <= 0xDFFF))) {
      return sb_str_cmp_ci(s, plain) == 0;
    }
    if (lower_unit(x) != lower_unit(y)) {
      return false;
    }
  }
  return true;
}

bool sb_str_contains_ci(const SbString *hay, const SbString *needle) {
  if (SB_UNLIKELY(str_needs_full_lower(hay) || str_needs_full_lower(needle))) {
    hay = sb_str_lower(hay);
    needle = sb_str_lower(needle);
  }
  if (needle->len == 0) {
    return true;
  }
  if (needle->len > hay->len) {
    return false;
  }
  uint16_t first = lower_unit(needle->chars[0]);
  uint32_t last_start = hay->len - needle->len;
  for (uint32_t i = 0; i <= last_start; i++) {
    if (lower_unit(hay->chars[i]) != first) {
      continue;
    }
    uint32_t j = 1;
    while (j < needle->len && lower_unit(hay->chars[i + j]) == lower_unit(needle->chars[j])) {
      j++;
    }
    if (j == needle->len) {
      return true;
    }
  }
  return false;
}

// blank text is not really zero, except tabs, which the scratch forgets to trim iirc
static bool value_is_blank(SbValue v) {
  if (!sb_is_str(v)) {
    return false;
  }
  const SbString *s = sb_as_str(v);
  for (uint32_t i = 0; i < s->len; i++) {
    if ((s->chars[i] >= '0' && s->chars[i] <= '9') || s->chars[i] == '\t') {
      return false;
    }
  }
  return true;
}

double sb_compare(SbValue a, SbValue b) {
  double n1 = sb_to_num_or_nan(a);
  double n2 = sb_to_num_or_nan(b);
  if (n1 == 0.0 && value_is_blank(a)) {
    n1 = NAN;
  } else if (n2 == 0.0 && value_is_blank(b)) {
    n2 = NAN;
  }
  if (n1 != n1 || n2 != n2) {
    return (double)sb_str_cmp_ci(sb_to_str(a), sb_to_str(b));
  }
  if (n1 == n2) {
    return 0.0;
  }
  return n1 - n2;
}

// a plain number against text, where only text that reads as that same number can match
static bool num_eq_str(double d, SbString *s) {
  if (sb_str_to_num_or_nan(s) != d) {
    return false;
  }
  return d != 0.0 || !value_is_blank(sb_str(s));
}

bool sb_eq_slow(SbValue a, SbValue b) {
  if (sb_is_str(b) && a.d - a.d == 0.0) {
    return num_eq_str(a.d, sb_as_str(b));
  }
  if (sb_is_str(a) && b.d - b.d == 0.0) {
    return num_eq_str(b.d, sb_as_str(a));
  }
  return sb_compare(a, b) == 0.0;
}

bool sb_lt_slow(SbValue a, SbValue b) {
  return sb_compare(a, b) < 0.0;
}

bool sb_gt_slow(SbValue a, SbValue b) {
  return sb_compare(a, b) > 0.0;
}

bool sb_str_to_bool(const SbString *s) {
  if (s->len == 0) {
    return false;
  }
  if (s->len == 1 && s->chars[0] == '0') {
    return false;
  }
  if (s->len == 5) {
    return !sb_str_eq_ci(s, &sb_str_false);
  }
  return true;
}

bool sb_to_bool_slow(SbValue v) {
  if (sb_is_bool(v)) {
    return sb_as_bool(v);
  }
  if (sb_is_str(v)) {
    return sb_str_to_bool(sb_as_str(v));
  }
  return v.d == v.d && v.d != 0.0;
}

static uint64_t rng_state[2];

void sb_random_seed(uint64_t seed) {
  // splitmix to spread a boring seed around
  for (int i = 0; i < 2; i++) {
    seed += 0x9E3779B97F4A7C15ull;
    uint64_t z = seed;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    rng_state[i] = z ^ (z >> 31);
  }
}

double sb_random_unit(void) {
  uint64_t s1 = rng_state[0];
  uint64_t s0 = rng_state[1];
  uint64_t result = s0 + s1;
  rng_state[0] = s0;
  s1 ^= s1 << 23;
  rng_state[1] = s1 ^ s0 ^ (s1 >> 18) ^ (s0 >> 5);
  return (double)(result >> 11) * (1.0 / 9007199254740992.0);
}

static bool num_is_int(double d) {
  if (d != d) {
    return true;
  }
  return d == floor(d) && fabs(d) < 1e21;
}

static bool value_is_int(SbValue v) {
  if (sb_is_bool(v)) {
    return true;
  }
  if (sb_is_str(v)) {
    const SbString *s = sb_as_str(v);
    for (uint32_t i = 0; i < s->len; i++) {
      if (s->chars[i] == '.') {
        return false;
      }
    }
    return true;
  }
  return num_is_int(v.d);
}

double sb_random_num(double from, double to, bool both_int) {
  double low = from <= to ? from : to;
  double high = from <= to ? to : from;
  if (low == high) {
    return low;
  }
  if (both_int) {
    return low + floor(sb_random_unit() * ((high + 1.0) - low));
  }
  return (sb_random_unit() * (high - low)) + low;
}

double sb_random_dd(double from, double to) {
  return sb_random_num(from, to, num_is_int(from) && num_is_int(to));
}

double sb_random(SbValue from, SbValue to) {
  return sb_random_num(sb_to_num(from), sb_to_num(to), value_is_int(from) && value_is_int(to));
}

double sb_mod_slow(double n, double modulus) {
  double result;
  double size = fabs(modulus);
  uint64_t bits;
  memcpy(&bits, &size, sizeof(bits));
  if ((bits & 0x000FFFFFFFFFFFFFull) == 0 && size >= 1.0 && size <= 1.7976931348623157e308 && fabs(n) <= 1.7976931348623157e308) {
    result = n - (size * trunc(n / size));
    if (result == 0.0) {
      result = copysign(0.0, n);
    }
  } else {
    result = fmod(n, modulus);
  }
  if (result / modulus < 0) {
    result += modulus;
  }
  return result;
}

double sb_tan(double degrees) {
  double angle = fmod(degrees, 360.0);
  if (angle == -270.0 || angle == 90.0) {
    return INFINITY;
  }
  if (angle == -90.0 || angle == 270.0) {
    return -INFINITY;
  }
  return sb_round(tan((3.141592653589793 * angle) / 180.0) * 1e10) / 1e10;
}
