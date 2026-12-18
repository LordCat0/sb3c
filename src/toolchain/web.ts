import { spawnSync } from 'node:child_process';
import { copyFileSync, readFileSync, writeFileSync } from 'node:fs';
import { basename, extname, join } from 'node:path';
import { strToU8, zipSync, type Zippable } from 'fflate';
import type { Progress } from '../progress';
import { WATERMARK } from '../watermark';
import {
  Toolchain,
  ToolchainError,
  type AssetBundle,
  type BuildOptions
} from './toolchain';

export type WebFormat = 'wasm' | 'html' | 'zip';

export class WebToolchain extends Toolchain {
  protected override readonly compilerName: string = 'Emscripten';
  private readonly format: WebFormat;
  private readonly title: string;

  constructor(
    options: BuildOptions,
    progress: Progress,
    format: WebFormat,
    title: string
  ) {
    super(options, progress);
    this.format = format;
    this.title = title;
  }

  // null means the output is an executable
  static formatOf(output: string): WebFormat | null {
    const extension = extname(output).slice(1).toLowerCase();
    if (extension === 'wasm' || extension === 'html' || extension === 'zip') {
      return extension;
    }
    return null;
  }

  private static isEmscripten(command: string): boolean {
    const result = spawnSync(command, ['--version'], {
      encoding: 'utf8',
      shell: Toolchain.needsShell(command)
    });
    return result.status === 0 && /emscripten/i.test(result.stdout);
  }

  protected override findCompiler(): string {
    const requested = this.options.compiler;
    if (requested) {
      if (WebToolchain.isEmscripten(requested)) {
        return requested;
      }
      throw new ToolchainError(
        `${requested} is not Emscripten, web builds need --cc to point at emcc`
      );
    }
    const candidates = [process.env.EMCC, 'emcc'];
    if (process.platform === 'win32') {
      candidates.push('emcc.bat');
    }
    for (const candidate of candidates) {
      if (candidate && WebToolchain.isEmscripten(candidate)) {
        return candidate;
      }
    }
    throw new ToolchainError(
      'no Emscripten compiler found, install Emscripten or point --cc at emcc'
    );
  }

  protected override flags(): string[] {
    return [
      ...super.flags(),
      '-msimd128',
      '-mnontrapping-fptoint'
    ];
  }

  protected override libraries(): string[] {
    const flags = [
      '-lm',
      // scripts pause halfway through, which wasm has no way of doing
      '-sASYNCIFY',
      // starting a script is the only pointer call that can end up pausing
      '-sASYNCIFY_IGNORE_INDIRECT',
      '-sASYNCIFY_ADD=sb_thread_main',
      '-sALLOW_MEMORY_GROWTH',
      '-sMAXIMUM_MEMORY=4GB',
      // emcc only makes room for big projects when the heap size is defined
      '-sINITIAL_HEAP=16MB',
      '-sSTACK_SIZE=1MB'
    ];
    if (this.format === 'html') {
      flags.push('-sSINGLE_FILE');
    }
    return flags;
  }

  // zip builds leave a hole in memory that the page fills in from the assets folder
  protected override assetInput(workDir: string, assets: AssetBundle): string {
    if (this.format !== 'zip') {
      return super.assetInput(workDir, assets);
    }
    const path = join(workDir, 'assets.c');
    const size = assets.data().length;
    writeFileSync(path, `_Alignas(16) unsigned char sb_asset_data[${size}];\n`);
    return path;
  }

  protected override async link(
    inputs: string[],
    workDir: string,
    assets: AssetBundle
  ): Promise<void> {
    const name =
      this.format === 'wasm'
        ? basename(this.options.output, extname(this.options.output))
        : 'project';
    const script = join(workDir, `${name}.js`);
    const scripts = [join(this.runtimeDir, 'web', 'host.js')];
    if (this.format === 'zip') {
      const list = join(workDir, 'asset-list.js');
      writeFileSync(list, WebToolchain.assetList(assets));
      scripts.unshift(list);
    }

    await this.run([
      ...this.flags(),
      '-w',
      ...inputs,
      ...scripts.flatMap((path) => ['--pre-js', path]),
      '--js-library',
      join(this.runtimeDir, 'web', 'asyncify.js'),
      '-o',
      script,
      ...this.libraries()
    ]);

    const binary = join(workDir, `${name}.wasm`);
    if (this.format === 'wasm') {
      copyFileSync(binary, this.options.output);
      copyFileSync(script, WebToolchain.scriptPath(this.options.output));
    } else if (this.format === 'html') {
      writeFileSync(this.options.output, this.standalonePage(script));
    } else {
      writeFileSync(this.options.output, this.archive(script, binary, assets));
    }
  }

  // wasm can't reach the page on its own, so its script sits right next to it
  private static scriptPath(output: string): string {
    return `${output.slice(0, -extname(output).length)}.js`;
  }

  private static assetList(assets: AssetBundle): string {
    const list = assets.files().map((file) => ({
      file: `assets/${file.name}`,
      size: file.data.length,
      offsets: file.offsets
    }));
    return `Module['sbAssets'] = ${JSON.stringify(list)};\n`;
  }

  private webFile(name: string): string {
    return readFileSync(join(this.runtimeDir, 'web', name), 'utf8');
  }

  private page(style: string, script: string): string {
    const title = this.title
      .replaceAll('&', '&amp;')
      .replaceAll('<', '&lt;')
      .replaceAll('>', '&gt;');
    const parts: Record<string, string> = {
      title,
      watermark: WATERMARK,
      style,
      script
    };
    return this.webFile('page.html').replace(
      /\{\{(\w+)\}\}/g,
      (_, name) => parts[name]
    );
  }

  private standalonePage(script: string): string {
    // a stray tag inside the code would confuse the page
    const code = readFileSync(script, 'utf8')
      .replace(/<\/script/gi, '<\\/script')
      .replaceAll('<!--', '\\x3c!--');
    return this.page(
      `<style>\n${this.webFile('style.css')}</style>`,
      `<script>\n${code}\n</script>`
    );
  }

  private archive(
    script: string,
    binary: string,
    assets: AssetBundle
  ): Uint8Array {
    const page = this.page(
      '<link rel="stylesheet" href="style.css">',
      '<script src="project.js"></script>'
    );
    const files: Zippable = {
      'index.html': strToU8(page),
      'style.css': strToU8(this.webFile('style.css')),
      'project.js': readFileSync(script),
      'project.wasm': readFileSync(binary)
    };
    for (const file of assets.files()) {
      files[`assets/${file.name}`] = file.data;
    }
    return zipSync(files);
  }
}
