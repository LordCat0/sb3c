import { writeFileSync } from 'node:fs';

const deltas = new Int32Array(0x10000);
const cased = new Uint8Array(0x10000);

for (let unit = 0; unit < 0x10000; unit++) {
  if (unit >= 0xd800 && unit <= 0xdfff) {
    continue;
  }
  const ch = String.fromCharCode(unit);
  const lower = ch.toLowerCase();
  if (lower.length === 1 && lower !== ch) {
    // keep it inside 16 bits, the runtime adds with wraparound anyway
    const delta = lower.charCodeAt(0) - unit;
    deltas[unit] = ((delta + 32768) & 0xffff) - 32768;
  }
  if (lower !== ch || ch.toUpperCase() !== ch) {
    cased[unit] = 1;
  }
}

// squash identical 256 entry blocks so the table stays tiny
const blocks = [];
const blockIndex = [];
const seen = new Map();
for (let hi = 0; hi < 256; hi++) {
  const slice = Array.from(deltas.subarray(hi * 256, hi * 256 + 256));
  const key = slice.join(',');
  let index = seen.get(key);
  if (index === undefined) {
    index = blocks.length;
    blocks.push(slice);
    seen.set(key, index);
  }
  blockIndex.push(index);
}

const casedBits = [];
for (let i = 0; i < 0x10000; i += 32) {
  let word = 0;
  for (let bit = 0; bit < 32; bit++) {
    if (cased[i + bit]) {
      word |= 1 << bit;
    }
  }
  casedBits.push(word >>> 0);
}

// astral letters that change case, stored as simple ranges
const astral = [];
for (let cp = 0x10000; cp < 0x20000; cp++) {
  const ch = String.fromCodePoint(cp);
  const lower = ch.toLowerCase();
  if (lower !== ch && lower.length === 2) {
    const delta = lower.codePointAt(0) - cp;
    const last = astral[astral.length - 1];
    if (last && last.end === cp - 1 && last.delta === delta) {
      last.end = cp;
    } else {
      astral.push({ start: cp, end: cp, delta });
    }
  }
}

let out = '';
out += `static const uint8_t sb_lower_block_index[256] = {${blockIndex.join(',')}};\n`;
out += `static const int16_t sb_lower_blocks[${blocks.length}][256] = {\n`;
for (const block of blocks) {
  out += `  {${block.join(',')}},\n`;
}
out += '};\n';
out += `static const uint32_t sb_cased_bits[2048] = {${casedBits.join(',')}};\n`;
out += `static const struct { uint32_t start; uint32_t end; int32_t delta; } sb_astral_lower[${astral.length}] = {\n`;
for (const range of astral) {
  out += `  {${range.start}, ${range.end}, ${range.delta}},\n`;
}
out += '};\n';
out += `#define SB_ASTRAL_LOWER_COUNT ${astral.length}\n`;

writeFileSync(new URL('../runtime/unicode_data.h', import.meta.url), out);
console.log(`blocks: ${blocks.length}, astral ranges: ${astral.length}`);
