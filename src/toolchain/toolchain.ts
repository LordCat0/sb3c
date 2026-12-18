import { execFileSync, spawn, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { once } from 'node:events';
import {
  existsSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  renameSync,
  rmSync,
  statSync,
  utimesSync,
  writeFileSync
} from 'node:fs';
import { homedir, tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { Logger } from '../logger';
import type { Progress } from '../progress';

export interface BuildOptions {
  compiler: string | null;
  optimization: string;
  output: string;
  debug: boolean;
  verbose: boolean;
  extraFlags: string[];
}

export interface AssetFile {
  name: string;
  data: Uint8Array;
  // the same file can fill more than one spot
  offsets: number[];
}

export interface AssetBundle {
  data(): Uint8Array;
  files(): AssetFile[];
}

export class ToolchainError extends Error {}

export class Toolchain {
  protected readonly options: BuildOptions;
  protected readonly progress: Progress;
  protected readonly compilerName: string = 'C';
  protected readonly compiler: string;
  protected readonly runtimeDir: string;

  constructor(options: BuildOptions, progress: Progress) {
    this.options = options;
    this.progress = progress;
    this.compiler = this.findCompiler();
    this.runtimeDir = Toolchain.findRuntime();
  }

  // windows only runs batch files through its shell
  protected static needsShell(command: string): boolean {
    return process.platform === 'win32' && /\.(bat|cmd)$/i.test(command);
  }

  private static works(command: string): boolean {
    const result = spawnSync(command, ['--version'], { stdio: 'ignore' });
    return result.status === 0;
  }

  protected findCompiler(): string {
    const candidates = [
      this.options.compiler,
      process.env.SB3C_CC,
      process.env.CC,
      'gcc',
      'clang',
      'cc'
    ];
    for (const candidate of candidates) {
      if (candidate && Toolchain.works(candidate)) {
        return candidate;
      }
    }
    throw new ToolchainError(
      'no C compiler found, install gcc or clang or point --cc at one'
    );
  }

  private static findRuntime(): string {
    const here = dirname(fileURLToPath(import.meta.url));
    for (const candidate of [
      join(here, '..', 'runtime'),
      join(here, '..', '..', 'runtime')
    ]) {
      if (existsSync(join(candidate, 'sb.h'))) {
        return resolve(candidate);
      }
    }
    throw new ToolchainError('the sb3c runtime folder is missing');
  }

  // the flags that keep floating point maths identical to javascript
  protected flags(): string[] {
    const flags = [
      '-std=gnu11',
      `-${this.options.optimization}`,
      '-fno-math-errno',
      '-fno-trapping-math',
      '-ffp-contract=off',
      '-fno-strict-aliasing',
      '-fomit-frame-pointer',
      `-I${this.runtimeDir}`,
      // asserts remember which file they live in, and that path has a username in it so lets not expose it
      // (learned this the hard way)
      `-fmacro-prefix-map=${this.runtimeDir}=runtime`
    ];
    // a compiler that works these out early can land one bit off the real maths library
    for (const name of [
      'exp',
      'log',
      'log10',
      'pow',
      'sin',
      'cos',
      'tan',
      'asin',
      'acos',
      'atan',
      'atan2'
    ]) {
      flags.push(`-fno-builtin-${name}`);
    }
    if (this.options.debug) {
      flags.push('-g');
    }
    flags.push(...this.options.extraFlags);
    return flags;
  }

  protected async run(args: string[]): Promise<void> {
    if (this.options.verbose) {
      Logger.command(`${this.compiler} ${args.join(' ')}`);
    }
    const shell = Toolchain.needsShell(this.compiler);
    const child = spawn(
      shell ? `"${this.compiler}"` : this.compiler,
      shell ? args.map((arg) => `"${arg}"`) : args,
      { shell, stdio: ['ignore', 'pipe', 'pipe'] }
    );
    let stdout = '';
    let stderr = '';
    child.stdout.setEncoding('utf8').on('data', (chunk: string) => {
      stdout += chunk;
    });
    child.stderr.setEncoding('utf8').on('data', (chunk: string) => {
      stderr += chunk;
    });

    const [status, signal] = await once(child, 'close');
    if (status !== 0) {
      const reason = stderr || stdout || `stopped by ${signal ?? status}`;
      throw new ToolchainError(
        `the ${this.compilerName} compiler failed:\n${reason}`
      );
    }
  }

  // runtime objects only get rebuilt when the sources or flags change
  private async runtimeObjects(): Promise<string[]> {
    const sources = readdirSync(this.runtimeDir)
      .filter((name) => name.endsWith('.c'))
      .sort();
    const headers = readdirSync(this.runtimeDir)
      .filter((name) => name.endsWith('.h'))
      .sort();
    const hash = createHash('sha256');
    hash.update(
      execFileSync(this.compiler, ['--version'], {
        encoding: 'utf8',
        shell: Toolchain.needsShell(this.compiler)
      })
    );
    hash.update(this.flags().join(' '));
    for (const name of [...sources, ...headers]) {
      hash.update(name);
      hash.update(readFileSync(join(this.runtimeDir, name)));
    }
    const cacheRoot =
      process.env.SB3C_CACHE ?? join(homedir(), '.cache', 'sb3c');
    const cacheName = hash.digest('hex').slice(0, 20);
    const cacheDir = join(cacheRoot, cacheName);
    if (!existsSync(cacheDir)) {
      mkdirSync(cacheDir, { recursive: true });
      Toolchain.pruneCache(cacheRoot, cacheName);
    }
    // mark the folder as fresh so the cleanup leaves it alone
    const now = new Date();
    utimesSync(cacheDir, now, now);

    const objects: string[] = [];
    for (const [index, name] of sources.entries()) {
      const object = join(cacheDir, name.replace(/\.c$/, '.o'));
      objects.push(object);
      if (existsSync(object)) {
        continue;
      }
      this.progress.advance(
        index,
        sources.length,
        `building runtime, only needed once (${index + 1}/${sources.length})`
      );
      const partial = `${object}.${process.pid}.tmp`;
      await this.run([
        ...this.flags(),
        '-c',
        join(this.runtimeDir, name),
        '-o',
        partial
      ]);
      renameSync(partial, object);
    }
    return objects;
  }

  // sweeps out object folders nobody has touched in a month
  private static pruneCache(cacheRoot: string, keep: string): void {
    const monthAgo = Date.now() - 30 * 24 * 60 * 60 * 1000;
    for (const name of readdirSync(cacheRoot)) {
      const folder = join(cacheRoot, name);
      if (name === keep || !/^[0-9a-f]{20}$/.test(name)) {
        continue;
      }
      if (statSync(folder).mtimeMs < monthAgo) {
        rmSync(folder, { recursive: true, force: true });
      }
    }
  }

  // the asset blob rides along as an assembly file that just includes the raw bytes
  private static assetSource(blobPath: string): string {
    return [
      '#if defined(__APPLE__)',
      '  .section __DATA,__const',
      '  .globl _sb_asset_data',
      '  .p2align 4',
      '_sb_asset_data:',
      '#elif defined(_WIN32)',
      '  .section .rdata,"dr"',
      '  .globl sb_asset_data',
      '  .p2align 4',
      'sb_asset_data:',
      '#elif defined(__wasm__)',
      '  .section .rodata.sb_asset_data,"",@',
      '  .globl sb_asset_data',
      '  .type sb_asset_data,@object',
      '  .p2align 4',
      'sb_asset_data:',
      '#else',
      '  .section .rodata',
      '  .globl sb_asset_data',
      '  .p2align 4',
      'sb_asset_data:',
      '#endif',
      `  .incbin ${JSON.stringify(blobPath)}`,
      '#if defined(__wasm__)',
      '  .size sb_asset_data, . - sb_asset_data',
      '#elif defined(__linux__)',
      '  .section .note.GNU-stack,"",%progbits',
      '#endif',
      ''
    ].join('\n');
  }

  protected assetInput(workDir: string, assets: AssetBundle): string {
    const blobPath = join(workDir, 'assets.bin');
    const assetPath = join(workDir, 'assets.S');
    writeFileSync(blobPath, assets.data());
    writeFileSync(assetPath, Toolchain.assetSource(blobPath));
    return assetPath;
  }

  protected async link(
    inputs: string[],
    _workDir: string,
    _assets: AssetBundle
  ): Promise<void> {
    await this.run([
      ...this.flags(),
      '-w',
      ...inputs,
      '-o',
      this.options.output,
      ...this.libraries()
    ]);
  }

  async build(source: string, assets: AssetBundle): Promise<void> {
    const workDir = join(tmpdir(), `sb3c-${process.pid}-${Date.now()}`);
    mkdirSync(workDir, { recursive: true });
    try {
      const sourcePath = join(workDir, 'project.c');
      writeFileSync(sourcePath, source);
      const inputs = [sourcePath];
      if (assets.data().length > 0) {
        inputs.push(this.assetInput(workDir, assets));
      }

      this.progress.begin('runtime', 'checking runtime');
      const objects = await this.runtimeObjects();
      this.progress.begin('compile', 'compiling project');
      await this.link([...inputs, ...objects], workDir, assets);
    } finally {
      rmSync(workDir, { recursive: true, force: true });
    }
  }

  protected libraries(): string[] {
    if (process.platform === 'win32') {
      return ['-mwindows', '-lgdi32', '-luser32', '-lwinmm', '-lole32'];
    }
    if (process.platform === 'darwin') {
      const frameworks = [
        'Cocoa',
        'QuartzCore',
        'CoreGraphics',
        'CoreFoundation',
        'CoreAudio',
        'AudioToolbox'
      ];
      return [
        '-lm',
        '-lpthread',
        ...frameworks.flatMap((name) => ['-framework', name])
      ];
    }
    return ['-lm', '-lpthread', '-ldl'];
  }
}
