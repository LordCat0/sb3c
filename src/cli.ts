import { basename, extname } from 'node:path';
import { readFileSync, writeFileSync } from 'node:fs';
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

const HELP = `usage: sb3c <project.sb3> [options]

compiles a scratch project into a standalone executable or a web page

options:
  -o, --output <file>   where to put the result, the extension picks what you get:
                          .exe or none  an executable
                          .html         one web page with everything inside
                          .zip          a web page with its assets in a folder (recommended)
                          .wasm         a wasm file and the script that runs it
                        the last three need Emscripten
  -O<level>             optimization level handed to the C compiler (default O2)
  --emit-c <file>       also save the generated C
  --cc <compiler>       C compiler to use (default: gcc, clang or cc,
                        or emcc for web builds)
  --cflag <flag>        extra flag for the C compiler, can be repeated
  --fps <n>             frames per second (default 30)
  --turbo               start in turbo mode
  --no-fencing          let sprites leave the stage
  --no-limits           lift the clone, list and size limits
  --max-clones <n>      clone limit (default 300)
  --stage <w>x<h>       stage size (default 480x360)
  --username <name>     value of the username block
  -g                    keep debug info
  -v, --verbose         print the compiler commands
  -h, --help            show this message
`;

class Cli {
  private input: string | null = null;
  private emitC: string | null = null;
  private readonly progress = new Progress();
  private readonly build: BuildOptions = {
    compiler: null,
    optimization: 'O2',
    output: '',
    debug: false,
    verbose: false,
    extraFlags: []
  };
  private readonly codegen: CodegenOptions = {
    framerate: 30,
    stageWidth: 480,
    stageHeight: 360,
    turbo: false,
    fencing: true,
    miscLimits: true,
    warpTimer: true,
    maxClones: 300,
    listLimit: 200000,
    title: '',
    username: '',
    web: false
  };

  private parse(args: string[]): boolean {
    for (let i = 0; i < args.length; i++) {
      const arg = args[i];
      const value = (): string => {
        const next = args[++i];
        if (next === undefined) {
          throw new Error(`${arg} needs a value`);
        }
        return next;
      };
      if (arg === '-h' || arg === '--help') {
        return false;
      } else if (arg === '-o' || arg === '--output') {
        this.build.output = value();
      } else if (/^-O[0-3sg]$/.test(arg)) {
        this.build.optimization = arg.slice(1);
      } else if (arg === '--emit-c') {
        this.emitC = value();
      } else if (arg === '--cc') {
        this.build.compiler = value();
      } else if (arg === '--cflag') {
        this.build.extraFlags.push(value());
      } else if (arg === '--fps') {
        this.codegen.framerate = Number(value());
      } else if (arg === '--turbo') {
        this.codegen.turbo = true;
      } else if (arg === '--no-fencing') {
        this.codegen.fencing = false;
      } else if (arg === '--no-limits') {
        this.codegen.miscLimits = false;
        this.codegen.maxClones = 2147483647;
        this.codegen.listLimit = 0;
      } else if (arg === '--max-clones') {
        this.codegen.maxClones = Number(value());
      } else if (arg === '--stage') {
        const [width, height] = value().split('x').map(Number);
        this.codegen.stageWidth = width;
        this.codegen.stageHeight = height;
      } else if (arg === '--username') {
        this.codegen.username = value();
      } else if (arg === '-g') {
        this.build.debug = true;
      } else if (arg === '-v' || arg === '--verbose') {
        this.build.verbose = true;
      } else if (arg.startsWith('-')) {
        throw new Error(`unknown option ${arg}`);
      } else {
        this.input = arg;
      }
    }
    return this.input !== null;
  }

  async run(args: string[]): Promise<number> {
    if (!this.parse(args)) {
      process.stdout.write(HELP);
      return args.length === 0 ? 1 : 0;
    }
    try {
      await this.compile(this.input as string);
    } finally {
      this.progress.stop();
    }
    this.progress.finish(this.build.output);
    return 0;
  }

  private async compile(input: string): Promise<void> {
    const name = basename(input, extname(input));
    if (!this.build.output) {
      this.build.output = process.platform === 'win32' ? `${name}.exe` : name;
    }
    if (!this.codegen.title) {
      this.codegen.title = name;
    }

    const format = WebToolchain.formatOf(this.build.output);
    this.codegen.web = format !== null;

    this.progress.begin('load', 'opening project');
    const loaded = ProjectLoader.load(input);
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
      this.codegen,
      assets,
      fontAsset
    ).generate();
    if (this.emitC) {
      writeFileSync(this.emitC, source);
    }
    const toolchain = format
      ? new WebToolchain(this.build, this.progress, format, this.codegen.title)
      : new Toolchain(this.build, this.progress);
    await toolchain.build(source, assets);
  }
}

try {
  process.exitCode = await new Cli().run(process.argv.slice(2));
} catch (error) {
  Logger.error(error instanceof Error ? error.message : String(error));
  process.exitCode = 1;
}
