import { readFileSync, statSync, readdirSync } from 'node:fs';
import { join } from 'node:path';
import { unzipSync, strFromU8 } from 'fflate';
import type { Sb3Project } from './types';

export interface LoadedProject {
  project: Sb3Project;
  files: Map<string, Uint8Array>;
}

export class ProjectLoadError extends Error {}

export class ProjectLoader {
  // accepts a zipped .sb3, a bare project.json or an unpacked folder
  static load(path: string): LoadedProject {
    const files = new Map<string, Uint8Array>();
    const stat = statSync(path);

    if (stat.isDirectory()) {
      for (const name of readdirSync(path)) {
        files.set(name, readFileSync(join(path, name)));
      }
    } else {
      const data = readFileSync(path);
      if (data[0] === 0x50 && data[1] === 0x4b) {
        const entries = unzipSync(data);
        for (const name of Object.keys(entries)) {
          files.set(name, entries[name]);
        }
      } else {
        files.set('project.json', data);
      }
    }

    const json = files.get('project.json');
    if (!json) {
      throw new ProjectLoadError(
        `${path} has no project.json inside, is it really a Scratch 3 project?`
      );
    }

    let project: Sb3Project;
    try {
      project = JSON.parse(strFromU8(json));
    } catch (error) {
      throw new ProjectLoadError(
        `project.json is not valid JSON: ${(error as Error).message}`
      );
    }

    if (!Array.isArray(project.targets)) {
      throw new ProjectLoadError(
        'this looks like a Scratch 2 project, only .sb3 files are supported'
      );
    }

    return {
      project,
      files
    };
  }
}
