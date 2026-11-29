import { execFileSync, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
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

export interface BuildOptions {
  compiler: string | null;
  optimization: string;
  output: string;
  debug: boolean;
  verbose: boolean;
  extraFlags: string[];
}

export class ToolchainError extends Error {}

export class Toolchain {
  private readonly options: BuildOptions;
  private readonly compiler: string;
  private readonly runtimeDir: string;

  constructor(options: BuildOptions) {
    this.options = options;
    this.compiler = Toolchain.findCompiler(options.compiler);
    this.runtimeDir = Toolchain.findRuntime();
  }

  private static works(command: string): boolean {
    const result = spawnSync(command, ['--version'], { stdio: 'ignore' });
    return result.status === 0;
  }

  private static findCompiler(requested: string | null): string {
    const candidates = [
      requested,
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
  private flags(): string[] {
    const flags = [
      '-std=gnu11',
      `-${this.options.optimization}`,
      '-fno-math-errno',
      '-fno-trapping-math',
      '-ffp-contract=off',
      '-fno-strict-aliasing',
      '-fomit-frame-pointer',
      `-I${this.runtimeDir}`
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

  private run(args: string[]): void {
    if (this.options.verbose) {
      console.error(`${this.compiler} ${args.join(' ')}`);
    }
    const result = spawnSync(this.compiler, args, { encoding: 'utf8' });
    if (result.status !== 0) {
      throw new ToolchainError(
        `the C compiler failed:\n${result.stderr || result.stdout}`
      );
    }
  }

  // runtime objects only get rebuilt when the sources or flags change
  private runtimeObjects(): string[] {
    const sources = readdirSync(this.runtimeDir)
      .filter((name) => name.endsWith('.c'))
      .sort();
    const headers = readdirSync(this.runtimeDir)
      .filter((name) => name.endsWith('.h'))
      .sort();
    const hash = createHash('sha256');
    hash.update(
      execFileSync(this.compiler, ['--version'], { encoding: 'utf8' })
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
    for (const name of sources) {
      const object = join(cacheDir, name.replace(/\.c$/, '.o'));
      objects.push(object);
      if (existsSync(object)) {
        continue;
      }
      const partial = `${object}.${process.pid}.tmp`;
      this.run([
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
      '#else',
      '  .section .rodata',
      '  .globl sb_asset_data',
      '  .p2align 4',
      'sb_asset_data:',
      '#endif',
      `  .incbin ${JSON.stringify(blobPath)}`,
      '#if defined(__linux__)',
      '  .section .note.GNU-stack,"",%progbits',
      '#endif',
      ''
    ].join('\n');
  }

  build(source: string, assets: Uint8Array | null): void {
    const workDir = join(tmpdir(), `sb3c-${process.pid}-${Date.now()}`);
    mkdirSync(workDir, { recursive: true });
    try {
      const sourcePath = join(workDir, 'project.c');
      writeFileSync(sourcePath, source);
      const inputs = [sourcePath];
      if (assets && assets.length > 0) {
        const blobPath = join(workDir, 'assets.bin');
        const assetPath = join(workDir, 'assets.S');
        writeFileSync(blobPath, assets);
        writeFileSync(assetPath, Toolchain.assetSource(blobPath));
        inputs.push(assetPath);
      }
      const objects = this.runtimeObjects();
      this.run([
        ...this.flags(),
        '-w',
        ...inputs,
        ...objects,
        '-o',
        this.options.output,
        ...this.libraries()
      ]);
    } finally {
      rmSync(workDir, { recursive: true, force: true });
    }
  }

  private libraries(): string[] {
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
