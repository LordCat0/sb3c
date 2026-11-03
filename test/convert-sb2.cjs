const fs = require('node:fs');
const path = require('node:path');

const root = path.resolve(__dirname, '..');
const vmRoot = path.join(root, 'bench', 'vendor', 'tw-vm');
const fixtures = path.join(vmRoot, 'test', 'fixtures', 'execute');
const outDir = path.join(root, 'test', 'out', 'converted');

const VirtualMachine = require(path.join(vmRoot, 'src', 'virtual-machine'));
const makeTestStorage = require(
  path.join(vmRoot, 'test', 'fixtures', 'make-test-storage')
);

const convert = async (name) => {
  const vm = new VirtualMachine();
  vm.attachStorage(makeTestStorage());
  await vm.loadProject(fs.readFileSync(path.join(fixtures, name)));
  // without a renderer the layer order gets lost, so we write the run order back in
  const project = JSON.parse(vm.toJSON());
  const order = vm.runtime.executableTargets.map((target) => target.getName());
  for (const target of project.targets) {
    target.layerOrder = Math.max(0, order.indexOf(target.name));
  }
  fs.writeFileSync(
    path.join(outDir, name.replace(/\.sb2$/, '.sb3')),
    JSON.stringify(project)
  );
  vm.quit();
};

const main = async () => {
  fs.mkdirSync(outDir, { recursive: true });
  // suppress scaffolding logs (they literally don't matter).
  console.warn = () => {};
  console.info = () => {};
  let converted = 0;
  for (const name of fs.readdirSync(fixtures).sort()) {
    if (!name.endsWith('.sb2')) {
      continue;
    }
    try {
      await convert(name);
      converted++;
    } catch (error) {
      console.error(`could not convert ${name}: ${error}`);
    }
  }
  console.log(`converted ${converted} projects`);
};

main().then(() => process.exit(0));
