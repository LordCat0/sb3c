import type { AssetSlot, AssetTable } from '../compiler/cgen';
import type { Program } from '../compiler/ir';
import type { AssetBundle, AssetFile } from '../toolchain/toolchain';
import { ImageProbe } from './image';
import { SvgRasterizer } from './svg';

const EMPTY_SLOT: AssetSlot = {
  asset: -1,
  kind: 0,
  width: 0,
  height: 0,
  resolution: 1,
  centerX: 0,
  centerY: 0
};

export const ASSET_KIND = {
  none: 0,
  bitmap: 1,
  vector: 2,
  sound: 3
} as const;

export class AssetPacker implements AssetTable, AssetBundle {
  readonly entries: Array<{ offset: number; size: number }> = [];
  readonly warnings: string[] = [];
  private readonly program: Program;
  private readonly sources: Map<string, Uint8Array>;
  private readonly chunks: Uint8Array[] = [];
  private readonly named = new Map<string, AssetFile>();
  private readonly costumes = new Map<string, AssetSlot>();
  private readonly sounds = new Map<string, AssetSlot>();
  private readonly cache = new Map<string, AssetSlot>();
  private readonly rasterizer = new SvgRasterizer();
  private size = 0;

  constructor(program: Program, files: Map<string, Uint8Array>) {
    this.program = program;
    this.sources = files;
  }

  pack(onProgress: (done: number, total: number) => void): void {
    const total = this.program.sprites.reduce(
      (sum, sprite) => sum + sprite.costumes.length + sprite.sounds.length,
      0
    );
    let done = 0;
    for (const sprite of this.program.sprites) {
      sprite.costumes.forEach((costume, index) => {
        const key = `${costume.md5ext}:${costume.bitmapResolution}`;
        let slot = this.cache.get(key);
        if (!slot) {
          slot = this.packCostume(
            costume.md5ext,
            costume.dataFormat,
            costume.bitmapResolution
          );
          this.cache.set(key, slot);
        }
        // the rotation center is per costume, even when two costumes share an image
        const centered = { ...slot };
        if (slot.kind === ASSET_KIND.vector) {
          centered.centerX = costume.rotationCenterX - slot.centerX;
          centered.centerY = costume.rotationCenterY - slot.centerY;
        } else {
          centered.centerX = costume.rotationCenterX / slot.resolution;
          centered.centerY = costume.rotationCenterY / slot.resolution;
        }
        this.costumes.set(`${sprite.index}:${index}`, centered);
        onProgress(++done, total);
      });
      sprite.sounds.forEach((sound, index) => {
        const key = `sound:${sound.md5ext}`;
        let slot = this.cache.get(key);
        if (!slot) {
          const data = this.sources.get(sound.md5ext);
          if (data) {
            slot = {
              ...EMPTY_SLOT,
              asset: this.add(sound.md5ext, data),
              kind: ASSET_KIND.sound
            };
          } else {
            this.warnings.push(
              `sound file ${sound.md5ext} is missing, it will be silent`
            );
            slot = EMPTY_SLOT;
          }
          this.cache.set(key, slot);
        }
        this.sounds.set(`${sprite.index}:${index}`, slot);
        onProgress(++done, total);
      });
    }
  }

  private add(name: string, data: Uint8Array): number {

    let safeName = name.replace(/[^\w.-]/g, '_').replace(/^\.+/, '_');
    let file = this.named.get(safeName);
    while (file && Buffer.compare(file.data, data) !== 0) {
      safeName = `_${safeName}`;
      file = this.named.get(safeName);
    }
    if (file) {
      file.offsets.push(this.size);
    } else {
      this.named.set(safeName, { name: safeName, data, offsets: [this.size] });
    }
    this.entries.push({ offset: this.size, size: data.length });
    this.chunks.push(data);
    this.size += data.length;
    return this.entries.length - 1;
  }

  private packCostume(
    md5ext: string,
    format: string,
    bitmapResolution: number
  ): AssetSlot {
    const data = this.sources.get(md5ext);
    if (!data) {
      this.warnings.push(
        `costume file ${md5ext} is missing, it will be invisible`
      );
      return EMPTY_SLOT;
    }
    if (format === 'svg' || md5ext.endsWith('.svg')) {
      const source = new TextDecoder().decode(data);
      const rendered = this.rasterizer.render(source);
      if (!rendered) {
        // an empty drawing is fine, anything else deserves a heads up
        if (!SvgRasterizer.isBlank(source)) {
          this.warnings.push(`could not draw vector costume ${md5ext}`);
        }
        return EMPTY_SLOT;
      }
      return {
        asset: this.add(`${md5ext.replace(/\.svg$/i, '')}.png`, rendered.png),
        kind: ASSET_KIND.vector,
        width: rendered.width,
        height: rendered.height,
        resolution: rendered.scale,
        // stashed here for a moment, pack() turns these into the real center
        centerX: rendered.offsetX,
        centerY: rendered.offsetY
      };
    }
    const size = ImageProbe.size(data);
    if (!size) {
      this.warnings.push(`costume file ${md5ext} is not an image we can read`);
      return EMPTY_SLOT;
    }
    const resolution = bitmapResolution > 0 ? bitmapResolution : 1;
    return {
      asset: this.add(md5ext, data),
      kind: ASSET_KIND.bitmap,
      width: size.width / resolution,
      height: size.height / resolution,
      resolution,
      centerX: 0,
      centerY: 0
    };
  }

  costume(sprite: number, index: number): AssetSlot {
    return this.costumes.get(`${sprite}:${index}`) ?? EMPTY_SLOT;
  }

  sound(sprite: number, index: number): AssetSlot {
    return this.sounds.get(`${sprite}:${index}`) ?? EMPTY_SLOT;
  }

  // adds a file that is not a costume or sound, like the font for speech bubbles
  extra(name: string, data: Uint8Array): number {
    return this.add(name, data);
  }

  files(): AssetFile[] {
    return [...this.named.values()];
  }

  data(): Uint8Array {
    const out = new Uint8Array(this.size);
    let offset = 0;
    for (const chunk of this.chunks) {
      out.set(chunk, offset);
      offset += chunk.length;
    }
    return out;
  }
}
