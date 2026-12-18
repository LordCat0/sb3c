import { build } from 'esbuild';
import { chmodSync } from 'node:fs';

await build({
  entryPoints: ['src/cli.ts'],
  outfile: 'dist/sb3c.js',
  bundle: true,
  platform: 'node',
  format: 'esm',
  target: 'node22',
  packages: 'external',
  banner: {
    js: '#!/usr/bin/env node'
  },
  logLevel: 'warning'
});

chmodSync('dist/sb3c.js', 0o755);
