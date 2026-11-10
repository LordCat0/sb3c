import { spawnSync } from 'node:child_process';
import { existsSync, mkdirSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { BENCHMARKS, sizeFor } from './projects.mjs';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const outDir = join(root, 'bench', 'out');
const vendor = join(root, 'bench', 'vendor');

class Engine {
  constructor(name, label, shrink) {
    this.name = name;
    this.label = label;
    // slow engines get a smaller job and their time is scaled back up
    this.shrink = shrink;
  }

  parse(result) {
    const text = `${result.stdout ?? ''}`;
    const elapsed = /^(?:say: )?elapsed (.+)$/m.exec(text);
    const answer = /^(?:say: )?result (.+)$/m.exec(text);
    if (result.status !== 0 || !elapsed) {
      return {
        error: (result.stderr || text || `exit ${result.status}`)
          .toString()
          .trim()
          .split('\n')[0]
      };
    }
    return { seconds: Number(elapsed[1]), answer: answer ? answer[1] : '' };
  }
}

class Sb3cEngine extends Engine {
  run(project, name) {
    const binary = join(outDir, `${name}.bin`);
    const compiled = spawnSync(
      'node',
      [
        join(root, 'dist', 'sb3c.js'),
        project,
        '-o',
        binary,
        '--emit-c',
        `${binary}.c`
      ],
      { encoding: 'utf8' }
    );
    if (compiled.status !== 0) {
      return { error: compiled.stderr.trim().split('\n')[0] };
    }
    return this.parse(
      spawnSync(
        binary,
        ['--headless', '--print-say', '--exit-when-done', '--no-frame-limit'],
        { encoding: 'utf8', timeout: 900000 }
      )
    );
  }
}

class VmEngine extends Engine {
  constructor(name, label, shrink, vmDir, mode) {
    super(name, label, shrink);
    this.vmDir = vmDir;
    this.mode = mode;
  }

  run(project) {
    const runner = join(root, 'bench', 'lib', 'vm-runner.cjs');
    return this.parse(
      spawnSync(
        'node',
        [runner, join(vendor, this.vmDir), project, this.mode],
        { encoding: 'utf8', timeout: 900000 }
      )
    );
  }
}

class ScratchEverywhereEngine extends Engine {
  run(project) {
    const script = join(vendor, 'se-build', 'run.sh');
    if (!existsSync(script)) {
      return { error: 'not built' };
    }
    return this.parse(
      spawnSync(script, [project], { encoding: 'utf8', timeout: 900000 })
    );
  }
}

class BenchmarkRunner {
  constructor(args) {
    this.only = args.filter((arg) => !arg.startsWith('--'));
    this.rounds = Number(
      (args.find((arg) => arg.startsWith('--rounds=')) ?? '--rounds=3').split(
        '='
      )[1]
    );
    const wanted = (
      args.find((arg) => arg.startsWith('--engines=')) ?? ''
    ).split('=')[1];
    this.engines = [
      new Sb3cEngine('sb3c', 'sb3c', 1),
      new VmEngine('turbowarp', 'TurboWarp (compiler)', 1, 'tw-vm', 'compiled'),
      new VmEngine(
        'scratch',
        'Scratch (scratch-vm)',
        20,
        'scratch-vm',
        'interpreted'
      ),
      new ScratchEverywhereEngine(
        'scratch-everywhere',
        'Scratch Everywhere',
        20
      )
    ].filter((engine) => !wanted || wanted.split(',').includes(engine.name));
  }

  main() {
    mkdirSync(outDir, { recursive: true });
    const report = [];
    for (const benchmark of BENCHMARKS) {
      if (this.only.length > 0 && !this.only.includes(benchmark.name)) {
        continue;
      }
      const row = {
        name: benchmark.name,
        title: benchmark.title,
        detail: benchmark.detail,
        engines: {}
      };
      for (const engine of this.engines) {
        const size = sizeFor(benchmark, engine.shrink);
        const project = join(outDir, `${benchmark.name}-${size}.sb3`);
        writeFileSync(project, benchmark.build(size));
        // work per size unit is not always linear, so the scale comes from our own timings
        let best = null;
        for (let round = 0; round < this.rounds; round++) {
          const result = engine.run(project, `${benchmark.name}-${size}`);
          if (result.error) {
            best = result;
            break;
          }
          if (!best || result.seconds < best.seconds) {
            best = result;
          }
        }
        row.engines[engine.name] = { ...best, size };
        const shown = best.error
          ? `error: ${best.error}`
          : `${best.seconds.toFixed(4)} s (n=${size}, result ${best.answer})`;
        console.log(
          `${benchmark.name.padEnd(12)} ${engine.label.padEnd(24)} ${shown}`
        );
      }
      report.push(row);
    }
    writeFileSync(
      join(outDir, 'results.json'),
      JSON.stringify(report, null, 2)
    );
    return 0;
  }
}

process.exitCode = new BenchmarkRunner(process.argv.slice(2)).main();
