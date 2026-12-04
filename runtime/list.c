#include "sb_internal.h"

#include <stdlib.h>

size_t sb_list_limit = 200000;

static const uint16_t chars_last[] = {'l', 'a', 's', 't'};
static const uint16_t chars_all[] = {'a', 'l', 'l'};
static const uint16_t chars_random[] = {'r', 'a', 'n', 'd', 'o', 'm'};
static const uint16_t chars_any[] = {'a', 'n', 'y'};

static bool str_is(const SbString *s, const uint16_t *chars, uint32_t len) {
  return s->len == len && memcmp(s->chars, chars, len * sizeof(uint16_t)) == 0;
}

void sb_list_grow(SbList *list, size_t min_cap) {
  size_t cap = list->cap ? list->cap * 2 : 8;
  if (cap < min_cap) {
    cap = min_cap;
  }
  list->items = realloc(list->items, cap * sizeof(SbValue));
  list->cap = cap;
}

void sb_list_copy(SbList *dst, const SbList *src) {
  dst->len = 0;
  if (src->len > dst->cap) {
    sb_list_grow(dst, src->len);
  }
  if (src->len) {
    memcpy(dst->items, src->items, src->len * sizeof(SbValue));
  }
  dst->len = src->len;
}

// turns any value into a zero based slot, or -1 when it points nowhere
static int64_t list_index(SbValue index, size_t length, bool *all) {
  if (sb_is_str(index)) {
    const SbString *s = sb_as_str(index);
    if (str_is(s, chars_all, 3)) {
      if (all) {
        *all = true;
      }
      return -1;
    }
    if (str_is(s, chars_last, 4)) {
      return (int64_t)length - 1;
    }
    if (str_is(s, chars_random, 6) || str_is(s, chars_any, 3)) {
      if (length == 0) {
        return -1;
      }
      return (int64_t)floor(sb_random_unit() * (double)length);
    }
  }
  double n = floor(sb_to_num(index));
  if (!(n >= 1.0) || n > (double)length) {
    return -1;
  }
  return (int64_t)n - 1;
}

SbValue sb_list_get_slow(const SbList *list, SbValue index) {
  int64_t i = list_index(index, list->len, NULL);
  if (i < 0) {
    return sb_str(&sb_str_empty);
  }
  return list->items[i];
}

void sb_list_replace_slow(SbList *list, SbValue index, SbValue item) {
  int64_t i = list_index(index, list->len, NULL);
  if (i < 0) {
    return;
  }
  list->items[i] = item;
}

static void list_remove(SbList *list, size_t i) {
  memmove(list->items + i, list->items + i + 1, (list->len - i - 1) * sizeof(SbValue));
  list->len--;
}

void sb_list_delete(SbList *list, SbValue index) {
  bool all = false;
  int64_t i = list_index(index, list->len, &all);
  if (all) {
    sb_list_clear(list);
    return;
  }
  if (i < 0) {
    return;
  }
  list_remove(list, (size_t)i);
}

void sb_list_delete_at(SbList *list, double index) {
  uint64_t i = (uint64_t)sb_d2i(index) - 1;
  if (i < list->len) {
    list_remove(list, (size_t)i);
  }
}

void sb_list_insert(SbList *list, SbValue index, SbValue item) {
  int64_t i = list_index(index, list->len + 1, NULL);
  if (i < 0) {
    return;
  }
  if ((size_t)i >= sb_list_limit) {
    return;
  }
  if (list->len == list->cap) {
    sb_list_grow(list, list->len + 1);
  }
  memmove(list->items + i + 1, list->items + i, (list->len - (size_t)i) * sizeof(SbValue));
  list->items[i] = item;
  list->len++;
  // scratch pushes the last item off the end when the list is full
  if (list->len > sb_list_limit) {
    list->len--;
  }
}

static double index_of_any(const SbList *list, SbValue item) {
  size_t len = list->len;
  const SbValue *items = list->items;
  for (size_t i = 0; i < len; i++) {
    if (sb_eq_slow(items[i], item)) {
      return (double)(i + 1);
    }
  }
  return 0.0;
}

static double index_of_text(const SbList *list, SbValue item) {
  size_t len = list->len;
  const SbValue *items = list->items;
  SbString *needle = sb_as_str(item);
  double wanted = sb_str_to_num_or_nan(needle);
  if (wanted == wanted) {
    if (wanted == 0.0) {
      return index_of_any(list, item);
    }
    for (size_t i = 0; i < len; i++) {
      SbValue other = items[i];
      if (other.d == other.d) {
        if (other.d == wanted) {
          return (double)(i + 1);
        }
        continue;
      }
      if (sb_eq_slow(other, item)) {
        return (double)(i + 1);
      }
    }
    return 0.0;
  }
  if (!sb_str_is_plain(needle)) {
    return index_of_any(list, item);
  }
  uint32_t needle_len = needle->len;
  for (size_t i = 0; i < len; i++) {
    SbValue other = items[i];
    if (SB_LIKELY(sb_is_str(other))) {
      const SbString *s = sb_as_str(other);
      if (s == needle || (s->len == needle_len && sb_str_eq_ci_plain(s, needle))) {
        return (double)(i + 1);
      }
      continue;
    }
    if (fabs(other.d) <= 1.7976931348623157e308) {
      continue;
    }
    if (sb_eq_slow(other, item)) {
      return (double)(i + 1);
    }
  }
  return 0.0;
}

double sb_list_index_of(const SbList *list, SbValue item) {
  size_t len = list->len;
  const SbValue *items = list->items;
  if (SB_LIKELY(item.d == item.d)) {
    // number hunting, most lists are plain numbers so try the quick compare first
    for (size_t i = 0; i < len; i++) {
      SbValue other = items[i];
      if (other.d == item.d) {
        return (double)(i + 1);
      }
      if (SB_UNLIKELY(other.d != other.d) && sb_eq_slow(other, item)) {
        return (double)(i + 1);
      }
    }
    return 0.0;
  }
  if (sb_is_str(item)) {
    return index_of_text(list, item);
  }
  return index_of_any(list, item);
}

bool sb_list_contains(const SbList *list, SbValue item) {
  return sb_list_index_of(list, item) != 0.0;
}

// text length of a value without building a string for it
static size_t value_text(SbValue value, const uint16_t **chars, uint16_t *scratch) {
  if (sb_is_str(value)) {
    *chars = sb_as_str(value)->chars;
    return sb_as_str(value)->len;
  }
  if (sb_is_bool(value)) {
    const SbString *s = sb_as_bool(value) ? &sb_str_true : &sb_str_false;
    *chars = s->chars;
    return s->len;
  }
  char buf[40];
  size_t len = sb_format_number(value.d, buf);
  for (size_t i = 0; i < len; i++) {
    scratch[i] = (uint8_t)buf[i];
  }
  *chars = scratch;
  return len;
}

// single letters get glued together, anything longer gets spaces
SbString *sb_list_contents(const SbList *list) {
  size_t len = list->len;
  if (len == 0) {
    return &sb_str_empty;
  }
  uint16_t scratch[40];
  const uint16_t *chars;
  bool all_single = true;
  size_t total = 0;
  for (size_t i = 0; i < len; i++) {
    size_t item_len = value_text(list->items[i], &chars, scratch);
    if (item_len != 1) {
      all_single = false;
    }
    total += item_len;
  }
  if (!all_single) {
    total += len - 1;
  }
  uint16_t *out;
  SbString *result = sb_str_alloc(total, &out);
  size_t n = 0;
  for (size_t i = 0; i < len; i++) {
    if (i > 0 && !all_single) {
      out[n++] = ' ';
    }
    size_t item_len = value_text(list->items[i], &chars, scratch);
    memcpy(out + n, chars, item_len * sizeof(uint16_t));
    n += item_len;
  }
  return result;
}
