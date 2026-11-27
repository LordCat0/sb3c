import { spawnSync } from 'node:child_process';
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { BENCHMARKS } from './projects.mjs';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const outDir = join(root, 'bench', 'out');
const vendor = join(root, 'bench', 'vendor');

class Engine {
  constructor(name, label, maxRounds) {
    this.name = name;
    this.label = label;
    // every engine gets the same job, the slow ones just get fewer tries at it
    this.maxRounds = maxRounds;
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
  constructor(name, label, maxRounds, vmDir, mode) {
    super(name, label, maxRounds);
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
      new Sb3cEngine('sb3c', 'sb3c', 99),
      new VmEngine(
        'turbowarp',
        'TurboWarp (compiler)',
        99,
        'tw-vm',
        'compiled'
      ),
      new VmEngine(
        'scratch',
        'Scratch (scratch-vm)',
        1,
        'scratch-vm',
        'interpreted'
      ),
      new ScratchEverywhereEngine(
        'scratch-everywhere',
        'Scratch Everywhere (JIT)',
        99
      )
    ].filter((engine) => !wanted || wanted.split(',').includes(engine.name));
  }

  main() {
    mkdirSync(outDir, { recursive: true });
    const reportPath = join(outDir, 'results.json');
    // engines that sit this run out keep the numbers from their last one
    const earlier = existsSync(reportPath)
      ? JSON.parse(readFileSync(reportPath, 'utf8'))
      : [];
    const report = [];
    for (const benchmark of BENCHMARKS) {
      if (this.only.length > 0 && !this.only.includes(benchmark.name)) {
        continue;
      }
      const size = benchmark.size;
      const project = join(outDir, `${benchmark.name}-${size}.sb3`);
      writeFileSync(project, benchmark.build(size));
      const previous = earlier.find(
        (entry) => entry.name === benchmark.name && entry.size === size
      );
      const row = {
        name: benchmark.name,
        title: benchmark.title,
        detail: benchmark.detail,
        size,
        engines: { ...(previous ? previous.engines : {}) }
      };
      for (const engine of this.engines) {
        // the best of a few rounds, so one hiccup does not spoil a result
        let best = null;
        for (
          let round = 0;
          round < Math.min(this.rounds, engine.maxRounds);
          round++
        ) {
          const result = engine.run(project, `${benchmark.name}-${size}`);
          if (result.error) {
            best = result;
            break;
          }
          if (!best || result.seconds < best.seconds) {
            best = result;
          }
        }
        row.engines[engine.name] = best;
        const shown = best.error
          ? `error: ${best.error}`
          : `${best.seconds.toFixed(4)} s (n=${size}, result ${best.answer})`;
        console.log(
          `${benchmark.name.padEnd(12)} ${engine.label.padEnd(24)} ${shown}`
        );
      }
      report.push(row);
    }
    writeFileSync(reportPath, JSON.stringify(report, null, 2));
    return 0;
  }
}

process.exitCode = new BenchmarkRunner(process.argv.slice(2)).main();
