import { createRequire } from 'node:module';
import { existsSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { lookupTable } from '../lookup';

export interface RenderedSvg {
  png: Uint8Array;
  // size and view box corner in stage units
  width: number;
  height: number;
  offsetX: number;
  offsetY: number;
  scale: number;
}

interface ResvgModule {
  Resvg: new (
    svg: string,
    options: unknown
  ) => {
    render(): { asPng(): Uint8Array; width: number; height: number };
    getBBox():
      { x: number; y: number; width: number; height: number } | undefined;
    width: number;
    height: number;
  };
}

// the names scratch uses for fonts and the real families inside the font files
const FONT_FAMILIES = lookupTable<string>({
  'Sans Serif': 'Noto Sans',
  Serif: 'Source Serif Pro',
  Handwriting: 'Handlee',
  Marker: 'Knewave',
  Curly: 'Griffy',
  Pixel: 'Grand9K Pixel',
  Scratch: 'Scratch',
  Helvetica: 'Noto Sans',
  Donegal: 'Source Serif Pro',
  Gloria: 'Handlee',
  Mystery: 'Griffy'
});

const FONT_FILES = [
  'NotoSans-Medium.ttf',
  'SourceSerifPro-Regular.otf',
  'handlee-regular.ttf',
  'Knewave.ttf',
  'Griffy-Regular.ttf',
  'Grand9K-Pixel.ttf',
  'Scratch.ttf'
];

export class SvgRasterizer {
  private module: ResvgModule | null = null;
  private fontFiles: string[] = [];
  private loaded = false;

  private load(): ResvgModule | null {
    if (this.loaded) {
      return this.module;
    }
    this.loaded = true;
    const require = createRequire(import.meta.url);
    try {
      this.module = require('@resvg/resvg-js') as ResvgModule;
      const fontDir = join(
        dirname(require.resolve('scratch-render-fonts/package.json')),
        'src'
      );
      this.fontFiles = FONT_FILES.map((name) => join(fontDir, name)).filter(
        (path) => existsSync(path)
      );
    } catch {
      this.module = null;
    }
    return this.module;
  }

  static fontPath(name: string): string | null {
    const require = createRequire(import.meta.url);
    try {
      const path = join(
        dirname(require.resolve('scratch-render-fonts/package.json')),
        'src',
        name
      );
      return existsSync(path) ? path : null;
    } catch {
      return null;
    }
  }

  private static attribute(tag: string, name: string): string | null {
    const match = new RegExp(`\\s${name}\\s*=\\s*("([^"]*)"|'([^']*)')`).exec(
      tag
    );
    return match ? (match[2] ?? match[3] ?? '') : null;
  }

  private static setAttribute(
    tag: string,
    name: string,
    value: string
  ): string {
    const pattern = new RegExp(`\\s${name}\\s*=\\s*("[^"]*"|'[^']*')`);
    if (pattern.test(tag)) {
      return tag.replace(pattern, ` ${name}="${value}"`);
    }
    return tag.replace(/^<svg/, `<svg ${name}="${value}"`);
  }

  private static dropRepeatedIds(source: string): string {
    const seen = new Set<string>();
    return source.replace(
      /(<[^<>]*?)\sid\s*=\s*("([^"]*)"|'([^']*)')/g,
      (
        whole,
        before: string,
        _quoted: string,
        double?: string,
        single?: string
      ) => {
        const id = double ?? single ?? '';
        if (!seen.has(id)) {
          seen.add(id);
          return whole;
        }
        return before;
      }
    );
  }

  static isBlank(source: string): boolean {
    return !/<(path|rect|circle|ellipse|line|polyline|polygon|text|image|use)[\s/>]/.test(
      source
    );
  }

  // picks a bigger bitmap for small costumes, since those are the ones that get blown up
  private static pickScale(width: number, height: number): number {
    const largest = Math.max(width, height);
    if (largest <= 120) {
      return 4;
    }
    if (largest <= 240) {
      return 3;
    }
    return 2;
  }

  // reads the view box, or measures the drawing when the file forgot to bring one
  private viewBox(
    resvg: ResvgModule,
    source: string,
    root: string
  ): number[] | null {
    const declared = (SvgRasterizer.attribute(root, 'viewBox') ?? '')
      .trim()
      .split(/[\s,]+/)
      .map(Number);
    if (
      declared.length === 4 &&
      declared.every((value) => Number.isFinite(value)) &&
      declared[2] > 0 &&
      declared[3] > 0
    ) {
      return declared;
    }
    try {
      const box = new resvg.Resvg(source, {
        font: { loadSystemFonts: false }
      }).getBBox();
      if (box && box.width > 0 && box.height > 0) {
        return [box.x, box.y, box.width, box.height];
      }
    } catch {
      // a drawing we cannot measure just keeps its own width and height
    }
    return null;
  }

  render(source: string): RenderedSvg | null {
    const resvg = this.load();
    source = SvgRasterizer.dropRepeatedIds(source);
    const rootMatch = /<svg[\s>][^>]*>|<svg>/.exec(source);
    if (!resvg || !rootMatch) {
      return null;
    }
    let root = rootMatch[0];
    let offsetX = 0;
    let offsetY = 0;
    let width = parseFloat(SvgRasterizer.attribute(root, 'width') ?? '');
    let height = parseFloat(SvgRasterizer.attribute(root, 'height') ?? '');
    const viewBox = this.viewBox(resvg, source, root);
    if (viewBox) {
      // scratch sizes a costume by its view box, whatever width and height claim
      [offsetX, offsetY, width, height] = viewBox;
      root = SvgRasterizer.setAttribute(root, 'viewBox', viewBox.join(' '));
      root = SvgRasterizer.setAttribute(root, 'width', String(width));
      root = SvgRasterizer.setAttribute(root, 'height', String(height));
    }
    if (!(width > 0) || !(height > 0)) {
      return null;
    }

    let text = source.replace(rootMatch[0], root);
    text = text.replace(
      /font-family\s*=\s*"([^"]*)"/g,
      (whole, family: string) => {
        const mapped = FONT_FAMILIES[family.trim()];
        return mapped ? `font-family="${mapped}"` : whole;
      }
    );

    const scale = SvgRasterizer.pickScale(width, height);
    try {
      const image = new resvg.Resvg(text, {
        fitTo: { mode: 'zoom', value: scale },
        font: {
          fontFiles: this.fontFiles,
          loadSystemFonts: false,
          defaultFontFamily: 'Noto Sans'
        },
        shapeRendering: 2,
        textRendering: 2
      }).render();
      return {
        png: image.asPng(),
        width,
        height,
        offsetX,
        offsetY,
        scale: image.width / width
      };
    } catch {
      return null;
    }
  }
}
