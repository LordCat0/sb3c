import { spawn } from 'node:child_process';
import {
  existsSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  writeFileSync
} from 'node:fs';
import { cpus, homedir } from 'node:os';
import { basename, dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const compiler = join(root, 'dist', 'sb3c.js');
const outDir = join(root, 'test', 'out', 'c');
const snapshotDir = join(root, 'test', 'snapshots');

class SnapshotRunner {
  constructor(args) {
    this.update = args.includes('--update');
    this.filter = args.find((arg) => !arg.startsWith('--'));
  }

  // fixtures come from turbowarp's test suite plus anything dropped into test/fixtures
  collect() {
    const dirs = [
      join(root, 'bench', 'vendor', 'tw-vm', 'test', 'fixtures', 'execute'),
      join(root, 'test', 'out', 'converted'),
      join(root, 'test', 'fixtures')
    ];
    const fixtures = [];
    for (const dir of dirs) {
      if (!existsSync(dir)) {
        continue;
      }
      for (const name of readdirSync(dir).sort()) {
        if (
          name.endsWith('.sb3') &&
          (!this.filter || name.includes(this.filter))
        ) {
          fixtures.push(join(dir, name));
        }
      }
    }
    return fixtures;
  }

  run(command, args) {
    return new Promise((done) => {
      const child = spawn(command, args, { stdio: ['ignore', 'pipe', 'pipe'] });
      let stderr = '';
      child.stderr.on('data', (chunk) => {
        stderr += chunk;
      });
      child.on('close', (code) => {
        done({ code, stderr });
      });
    });
  }

  maskWatermark(source) {
    return source.replace(
      /(sb_watermark\[\] = "made with )[^"]+"/,
      '$1sb3c <version>"'
    );
  }

  // point at the first line that changed so nobody has to diff by hand
  describeDiff(expected, actual) {
    const want = expected.split('\n');
    const got = actual.split('\n');
    const length = Math.max(want.length, got.length);
    for (let line = 0; line < length; line++) {
      if (want[line] !== got[line]) {
        return [
          `C output changed at line ${line + 1}`,
          `- ${want[line] ?? '(nothing)'}`,
          `+ ${got[line] ?? '(nothing)'}`
        ].join('\n');
      }
    }
    return 'C output changed';
  }

  async runFixture(fixture) {
    const name = basename(fixture, '.sb3');
    const output = join(outDir, `${name}.c`);
    const snapshot = join(snapshotDir, `${name}.c`);
    const compiled = await this.run('node', [compiler, fixture, '-o', output]);
    if (compiled.code !== 0) {
      return {
        name,
        problem: `compile error: ${compiled.stderr.trim().split('\n').slice(0, 6).join('\n')}`
      };
    }
    const source = this.maskWatermark(readFileSync(output, 'utf8'));
    // nobody wants to share their username along with their game
    if (source.includes(homedir())) {
      return { name, problem: `${output} has your home folder in it` };
    }
    if (this.update) {
      writeFileSync(snapshot, source);
      return { name, problem: null };
    }
    if (!existsSync(snapshot)) {
      return {
        name,
        problem: 'no snapshot yet, run npm test -- --update to make one'
      };
    }
    const expected = readFileSync(snapshot, 'utf8');
    if (expected !== source) {
      return { name, problem: this.describeDiff(expected, source) };
    }
    return { name, problem: null };
  }

  async main() {
    mkdirSync(outDir, { recursive: true });
    mkdirSync(snapshotDir, { recursive: true });
    const fixtures = this.collect();
    if (fixtures.length === 0) {
      console.error('no fixtures found, the README explains how to fetch them');
      return 1;
    }
    const pending = [...fixtures];
    const results = [];
    const workers = Array.from({ length: cpus().length }, async () => {
      while (pending.length > 0) {
        results.push(await this.runFixture(pending.shift()));
      }
    });
    await Promise.all(workers);

    results.sort((a, b) => a.name.localeCompare(b.name));
    const failed = results.filter((result) => result.problem);
    for (const result of failed) {
      console.log(
        `FAIL ${result.name}\n     ${result.problem.split('\n').join('\n     ')}`
      );
    }
    const verb = this.update ? 'snapshots updated' : 'fixtures matched';
    console.log(
      `\n${results.length - failed.length} of ${results.length} ${verb}`
    );
    return failed.length === 0 ? 0 : 1;
  }
}

process.exitCode = await new SnapshotRunner(process.argv.slice(2)).main();
