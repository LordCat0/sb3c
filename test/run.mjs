import { spawn, spawnSync } from 'node:child_process';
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
const outDir = join(root, 'test', 'out');

class FixtureRunner {
  constructor(args) {
    this.web = args.includes('--web');
    this.filter = args.find((arg) => !arg.startsWith('--'));
    this.binDir = join(outDir, this.web ? 'web' : 'bin');
    this.results = [];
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

  run(command, args, timeout) {
    return new Promise((done) => {
      const child = spawn(command, args, { stdio: ['ignore', 'pipe', 'pipe'] });
      let stdout = '';
      let stderr = '';
      let finished = false;
      const timer = setTimeout(() => {
        child.kill('SIGKILL');
      }, timeout);
      child.stdout.on('data', (chunk) => {
        stdout += chunk;
        // the fixture is over the moment it says end
        if (/^say: end$/m.test(stdout)) {
          finished = true;
          child.kill('SIGKILL');
        }
      });
      child.stderr.on('data', (chunk) => {
        stderr += chunk;
      });
      child.on('close', (code, signal) => {
        clearTimeout(timer);
        done(
          finished
            ? { code: 0, signal: null, stdout, stderr }
            : { code, signal, stdout, stderr }
        );
      });
    });
  }

  // the fixtures talk through say blocks: plan, pass, fail and end
  judge(output) {
    let plan = null;
    let passes = 0;
    let ended = false;
    const failures = [];
    for (const line of output.split('\n')) {
      const match = /^(?:say|think): (.*)$/.exec(line);
      if (!match) {
        continue;
      }
      const [command, ...rest] = match[1].split(/\s+/);
      const message = rest.join(' ');
      if (command === 'plan') {
        plan = Number(message);
      } else if (command === 'pass') {
        passes++;
      } else if (command === 'fail') {
        failures.push(message);
      } else if (command === 'end') {
        ended = true;
      }
    }
    if (failures.length > 0) {
      return `failed: ${failures.join(', ')}`;
    }
    if (!ended) {
      return 'never reached the end';
    }
    if (plan !== null && plan !== passes) {
      return `planned ${plan} checks but ${passes} passed`;
    }
    return null;
  }

  async runFixture(fixture) {
    const name = basename(fixture, '.sb3');
    const binary = join(this.binDir, name);
    const output = this.web ? `${binary}.wasm` : binary;
    const compiled = await this.run(
      'node',
      [compiler, fixture, '-o', output, '--emit-c', `${binary}.c`],
      120000
    );
    if (compiled.code !== 0) {
      return {
        name,
        problem: `compile error: ${compiled.stderr.trim().split('\n').slice(0, 6).join('\n')}`
      };
    }
    // nobody wants to share their username along with their game
    if (readFileSync(output).includes(homedir())) {
      return { name, problem: `${output} has your home folder in it` };
    }
    const ran = await this.run(
      this.web ? 'node' : binary,
      [
        ...(this.web ? [`${binary}.js`] : []),
        '--headless',
        '--print-say',
        '--fast-forward',
        '--frames',
        '2000',
        '--seed',
        '1'
      ],
      30000
    );
    if (ran.signal) {
      return { name, problem: `killed by ${ran.signal}` };
    }
    if (ran.code !== 0) {
      return {
        name,
        problem: `exit code ${ran.code}: ${ran.stderr.trim().slice(0, 300)}`
      };
    }
    return { name, problem: this.judge(ran.stdout) };
  }

  async main() {
    mkdirSync(this.binDir, { recursive: true });
    if (this.web) {
      // node would mistake the scripts for modules otherwise
      writeFileSync(join(this.binDir, 'package.json'), '{"type":"commonjs"}\n');
      // the workers already keep every core busy
      process.env.BINARYEN_CORES ??= '1';
    }
    const fixtures = this.collect();
    if (fixtures.length === 0) {
      console.error('no fixtures found, the README explains how to fetch them');
      return 1;
    }
    // warm the runtime object cache so the workers don't all build it at once
    const warm = await this.runFixture(fixtures[0]);
    const pending = fixtures.slice(1);
    const results = [warm];
    const workers = Array.from(
      { length: Math.max(1, cpus().length - 1) },
      async () => {
        while (pending.length > 0) {
          results.push(await this.runFixture(pending.shift()));
        }
      }
    );
    await Promise.all(workers);

    results.sort((a, b) => a.name.localeCompare(b.name));
    const failed = results.filter((result) => result.problem);
    for (const result of failed) {
      console.log(
        `FAIL ${result.name}\n     ${result.problem.split('\n').join('\n     ')}`
      );
    }
    console.log(
      `\n${results.length - failed.length} of ${results.length} fixtures passed`
    );
    return failed.length === 0 ? 0 : 1;
  }
}

process.exitCode = await new FixtureRunner(process.argv.slice(2)).main();
