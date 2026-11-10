const fs = require('node:fs');
const path = require('node:path');

const [vmRoot, projectPath, mode] = process.argv.slice(2);

// suppress scaffolding logs (they literally don't matter).
for (const method of ['log', 'info', 'warn', 'error', 'debug']) {
  console[method] = () => {};
}

const VirtualMachine = require(path.join(vmRoot, 'src', 'virtual-machine'));

const main = async () => {
  const vm = new VirtualMachine();
  if (typeof vm.setCompilerOptions === 'function') {
    vm.setCompilerOptions({ enabled: mode === 'compiled', warpTimer: false });
  }
  await vm.loadProject(fs.readFileSync(projectPath));
  const stage = vm.runtime.getTargetForStage();
  const read = (name) => stage.lookupVariableByNameAndType(name, '').value;

  // the same 30 steps per second budget the scratch website uses
  vm.runtime.currentStepTime = 1000 / 30;
  vm.greenFlag();
  const started = Date.now();
  const limit = Number(process.env.BENCH_TIMEOUT ?? 600) * 1000;
  // step as fast as possible, the same thing our own fast forward mode does
  while (Number(read('done')) !== 1) {
    vm.runtime._step();
    if (Date.now() - started > limit) {
      process.stdout.write('timeout\n');
      process.exit(2);
    }
    await new Promise((resolve) => setImmediate(resolve));
  }
  process.stdout.write(
    `result ${read('result')}\nelapsed ${read('elapsed')}\n`
  );
  process.exit(0);
};

main().catch((error) => {
  process.stderr.write(`${error && error.stack ? error.stack : error}\n`);
  process.exit(1);
});
