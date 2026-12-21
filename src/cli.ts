import { basename, extname } from 'node:path';
import { readFileSync, writeFileSync } from 'node:fs';
import meow from 'meow';
import { AssetPacker } from './assets/assets';
import { SvgRasterizer } from './assets/svg';
import { Analyzer } from './compiler/analyze';
import { CodeGenerator, type CodegenOptions } from './compiler/cgen';
import { IrGenerator } from './compiler/irgen';
import { Logger } from './logger';
import { Progress } from './progress';
import { ProjectLoader } from './sb3/load';
import { Toolchain, type BuildOptions } from './toolchain/toolchain';
import { WebToolchain } from './toolchain/web';

const HELP = `
usage: sb3c <project.sb3> [options]

options:
  -o, --output=<file>   where to put the result, the extension picks what you get:
                          .exe or none  an executable
                          .html         one web page with everything inside
                          .zip          a web page with its assets in a folder (recommended)
                          .wasm         a wasm file and the script that runs it
                          .c            just the generated C, nothing gets compiled
                        the last three need Emscripten
  -O, --optimize=<level>
                        optimization level: 0, 1, 2, 3, s or g (default 2)
  --emit-c=<file>       also save the generated C
  --cc=<compiler>       C compiler to use (default: gcc, clang or cc,
                        or emcc for web builds)
  --cflag=<flag>        extra flag for the C compiler, can be repeated
  --fps=<n>             frames per second (default 30)
  --turbo               start in turbo mode
  --no-fencing          let sprites leave the stage
  --no-limits           lift the clone, list and size limits
  --max-clones=<n>      clone limit (default 300)
  --stage=<w>x<h>       stage size (default 480x360)
  --username=<name>     value of the username block
  -g                    keep debug info
  -v, --verbose         print the compiler commands
  -h, --help            show this message
  --version             show the version
`;

class Cli {
  private readonly progress = new Progress();

  async run(): Promise<number> {
    const { input, flags, showHelp } = meow(HELP, {
      importMeta: import.meta,
      description:
        'Compiles Scratch projects into standalone executables or web pages',
      allowUnknownFlags: false,
      flags: {
        output: { type: 'string', shortFlag: 'o' },
        optimize: {
          type: 'string',
          shortFlag: 'O',
          choices: ['0', '1', '2', '3', 's', 'g'],
          default: '2'
        },
        emitC: { type: 'string' },
        cc: { type: 'string' },
        cflag: { type: 'string', isMultiple: true, default: [] },
        fps: { type: 'number', default: 30 },
        turbo: { type: 'boolean', default: false },
        fencing: { type: 'boolean', default: true },
        limits: { type: 'boolean', default: true },
        maxClones: { type: 'number' },
        stage: { type: 'string', default: '480x360' },
        username: { type: 'string', default: '' },
        g: { type: 'boolean', default: false },
        verbose: { type: 'boolean', shortFlag: 'v', default: false },
        help: { type: 'boolean', shortFlag: 'h', default: false }
      }
    });
    const file = input.at(-1);
    if (flags.help || !file) {
      return showHelp(flags.help ? 0 : 1);
    }

    const name = basename(file, extname(file));
    const [stageWidth, stageHeight] = flags.stage.split('x').map(Number);
    const build: BuildOptions = {
      compiler: flags.cc ?? null,
      optimization: `O${flags.optimize}`,
      output:
        flags.output || (process.platform === 'win32' ? `${name}.exe` : name),
      debug: flags.g,
      verbose: flags.verbose,
      extraFlags: flags.cflag
    };
    const codegen: CodegenOptions = {
      framerate: flags.fps,
      stageWidth,
      stageHeight,
      turbo: flags.turbo,
      fencing: flags.fencing,
      miscLimits: flags.limits,
      warpTimer: true,
      maxClones: flags.maxClones ?? (flags.limits ? 300 : 2147483647),
      listLimit: flags.limits ? 200000 : 0,
      title: name,
      username: flags.username,
      web: WebToolchain.formatOf(build.output) !== null
    };

    try {
      await this.compile(file, build, codegen, flags.emitC);
    } finally {
      this.progress.stop();
    }
    this.progress.finish(build.output);
    return 0;
  }

  private async compile(
    file: string,
    build: BuildOptions,
    codegen: CodegenOptions,
    emitC?: string
  ): Promise<void> {
    this.progress.begin('load', 'opening project');
    const loaded = ProjectLoader.load(file);
    this.progress.begin('analyze', 'reading blocks');
    const program = new IrGenerator(loaded.project).generate();
    new Analyzer(program).run();
    for (const warning of program.warnings) {
      Logger.warning(warning);
    }
    this.progress.begin('assets', 'packing costumes and sounds');
    const assets = new AssetPacker(program, loaded.files);
    assets.pack((done, total) => {
      this.progress.advance(
        done,
        total,
        `packing costumes and sounds (${done}/${total})`
      );
    });
    // speech bubbles and monitors need a font to write with
    const fontPath = SvgRasterizer.fontPath('NotoSans-Medium.ttf');
    const fontAsset = fontPath
      ? assets.extra('NotoSans-Medium.ttf', readFileSync(fontPath))
      : -1;
    for (const warning of assets.warnings) {
      Logger.warning(warning);
    }
    this.progress.begin('generate', 'writing C code');
    const source = new CodeGenerator(
      program,
      codegen,
      assets,
      fontAsset
    ).generate();
    if (emitC) {
      writeFileSync(emitC, source);
    }
    if (extname(build.output) === '.c') {
      writeFileSync(build.output, source);
      return;
    }
    const format = WebToolchain.formatOf(build.output);
    const toolchain = format
      ? new WebToolchain(build, this.progress, format, codegen.title)
      : new Toolchain(build, this.progress);
    await toolchain.build(source, assets);
  }
}

try {
  process.exitCode = await new Cli().run();
} catch (error) {
  Logger.error(error instanceof Error ? error.message : String(error));
  process.exitCode = 1;
}
