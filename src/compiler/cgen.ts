import { FunctionEmitter, type ConstantPool } from './emit';
import type { Program, Script, Sprite } from './ir';
import { WATERMARK } from '../watermark';

export interface CodegenOptions {
  framerate: number;
  stageWidth: number;
  stageHeight: number;
  turbo: boolean;
  fencing: boolean;
  miscLimits: boolean;
  warpTimer: boolean;
  maxClones: number;
  listLimit: number;
  title: string;
  username: string;
  web: boolean;
}

// what the asset packer found out about a costume or sound
export interface AssetSlot {
  asset: number;
  kind: number;
  // size and rotation center in stage units
  width: number;
  height: number;
  centerX: number;
  centerY: number;
  // image pixels per stage unit
  resolution: number;
}

export interface AssetTable {
  costume(sprite: number, index: number): AssetSlot;
  sound(sprite: number, index: number): AssetSlot;
  entries: Array<{ offset: number; size: number }>;
}

const HAT_NAMES: Record<Script['hat'], string> = {
  flag: 'SB_HAT_FLAG',
  key: 'SB_HAT_KEY',
  clicked: 'SB_HAT_CLICKED',
  backdrop: 'SB_HAT_BACKDROP',
  greater: 'SB_HAT_GREATER',
  broadcast: 'SB_HAT_BROADCAST',
  clone: 'SB_HAT_CLONE',
  touching: 'SB_HAT_TOUCHING'
};

class StringPool implements ConstantPool {
  private readonly names = new Map<string, string>();
  readonly definitions: string[] = [];

  string(text: string): string {
    if (text === '') {
      return '(&sb_str_empty)';
    }
    let name = this.names.get(text);
    if (!name) {
      name = `sb_k${this.names.size}`;
      this.names.set(text, name);
      const units: number[] = [];
      for (let i = 0; i < text.length; i++) {
        units.push(text.charCodeAt(i));
      }
      const parsed = Number(text);
      const number = FunctionEmitter.literal(parsed);
      this.definitions.push(
        `static const uint16_t ${name}_c[] = {${units.join(',')}};`
      );
      this.definitions.push(
        `static SbString ${name} = {${text.length}, SB_STR_STATIC | SB_STR_NUM_KNOWN, ${number}, ${name}_c};`
      );
    }
    return `(&${name})`;
  }
}

export class CodeGenerator {
  private readonly program: Program;
  private readonly options: CodegenOptions;
  private readonly assets: AssetTable | null;
  private readonly pool = new StringPool();
  // index of the font used for speech bubbles and monitors, or -1 when there is none
  private readonly fontAsset: number;

  constructor(
    program: Program,
    options: CodegenOptions,
    assets: AssetTable | null,
    fontAsset = -1
  ) {
    this.program = program;
    this.options = options;
    this.assets = assets;
    this.fontAsset = fontAsset;
  }

  generate(): string {
    const functions: string[] = [];
    const prototypes: string[] = [];
    const storage: string[] = [];
    const tables: string[] = [];

    for (const sprite of this.program.sprites) {
      storage.push(
        `static SbValue sb_v${sprite.index}[${Math.max(1, sprite.variables.length)}];`
      );
      storage.push(
        `static SbList sb_l${sprite.index}[${Math.max(1, sprite.lists.length)}];`
      );
      for (const proc of sprite.procedures) {
        for (const variant of proc.variants) {
          if (variant.used) {
            prototypes.push(`${FunctionEmitter.procSignature(variant)};`);
            functions.push(
              new FunctionEmitter(
                sprite,
                this.pool,
                this.options.web
              ).emitProcedure(variant)
            );
          }
        }
      }
      for (const script of sprite.scripts) {
        functions.push(
          new FunctionEmitter(sprite, this.pool, this.options.web).emitScript(
            CodeGenerator.scriptName(script),
            script.body
          )
        );
        if (script.predicate) {
          functions.push(
            new FunctionEmitter(
              sprite,
              this.pool,
              this.options.web
            ).emitPredicate(
              CodeGenerator.predicateName(script),
              script.predicate
            )
          );
        }
      }
    }
    for (const sprite of this.program.sprites) {
      tables.push(this.spriteTables(sprite));
    }
    tables.push(this.projectTables());

    return [
      '#include "sb.h"',
      '',
      storage.join('\n'),
      '',
      this.pool.definitions.join('\n'),
      '',
      prototypes.join('\n'),
      '',
      functions.join('\n'),
      tables.join('\n'),
      `__attribute__((used)) const char sb_watermark[] = ${JSON.stringify(WATERMARK)};`,
      '',
      'int main(int argc, char **argv) {',
      '  return sb_main(argc, argv);',
      '}',
      ''
    ].join('\n');
  }

  private static emptySlot(resolution: number): AssetSlot {
    return {
      asset: -1,
      kind: 0,
      width: 0,
      height: 0,
      centerX: 0,
      centerY: 0,
      resolution
    };
  }

  private static scriptName(script: Script): string {
    return `sb_s${script.sprite.index}_${script.index}`;
  }

  private static predicateName(script: Script): string {
    return `sb_e${script.sprite.index}_${script.index}`;
  }

  private constant(value: string | number | boolean): string {
    if (typeof value === 'number') {
      return `{${FunctionEmitter.literal(value)}, NULL}`;
    }
    if (typeof value === 'boolean') {
      return `{0.0, &sb_const_${value}}`;
    }
    return `{0.0, ${this.pool.string(value)}}`;
  }

  private spriteTables(sprite: Sprite): string {
    const id = sprite.index;
    const out: string[] = [];

    const costumes = sprite.costumes.map((costume, index) => {
      const slot =
        this.assets?.costume(id, index) ??
        CodeGenerator.emptySlot(costume.bitmapResolution);
      const fields = [
        this.pool.string(costume.name),
        slot.asset,
        slot.kind,
        FunctionEmitter.literal(slot.centerX),
        FunctionEmitter.literal(slot.centerY),
        FunctionEmitter.literal(slot.resolution),
        FunctionEmitter.literal(slot.width),
        FunctionEmitter.literal(slot.height)
      ];
      return `  {${fields.join(', ')}}`;
    });
    out.push(
      CodeGenerator.array('SbCostumeInfo', `sb_costumes${id}`, costumes)
    );

    const sounds = sprite.sounds.map((sound, index) => {
      const slot = this.assets?.sound(id, index) ?? CodeGenerator.emptySlot(1);
      return `  {${this.pool.string(sound.name)}, ${slot.asset}, ${slot.kind}}`;
    });
    out.push(CodeGenerator.array('SbSoundInfo', `sb_sounds${id}`, sounds));

    const vars = sprite.variables.map((variable) => {
      return `  {${this.pool.string(variable.name)}, ${this.constant(variable.initial)}, ${variable.cloud}}`;
    });
    out.push(CodeGenerator.array('SbVarInfo', `sb_vars${id}`, vars));

    const lists = sprite.lists.map((list) => {
      const name = this.pool.string(list.name);
      if (list.initial.length === 0) {
        return `  {${name}, NULL, NULL, 0}`;
      }
      const data = `sb_items${id}_${list.index}`;
      // lists full of plain numbers get a slimmer table
      if (list.initial.every((item) => typeof item === 'number')) {
        const numbers = list.initial.map((item) =>
          FunctionEmitter.literal(item as number)
        );
        out.push(
          `static const double ${data}[] = {${CodeGenerator.wrap(numbers)}};`
        );
        return `  {${name}, NULL, ${data}, ${list.initial.length}}`;
      }
      const items = list.initial.map((item) => this.constant(item));
      out.push(
        `static const SbConst ${data}[] = {${CodeGenerator.wrap(items)}};`
      );
      return `  {${name}, ${data}, NULL, ${list.initial.length}}`;
    });
    out.push(CodeGenerator.array('SbListInfo', `sb_lists${id}`, lists));

    const scripts = sprite.scripts.map((script) => {
      const fields = [
        `.hat = ${HAT_NAMES[script.hat]}`,
        `.restart = ${script.restart}`,
        `.edge = ${script.edge}`,
        `.match = ${script.match}`,
        `.fn = ${CodeGenerator.scriptName(script)}`,
        `.predicate = ${script.predicate ? CodeGenerator.predicateName(script) : 'NULL'}`
      ];
      return `  {${fields.join(', ')}}`;
    });
    out.push(CodeGenerator.array('SbScriptInfo', `sb_scripts${id}`, scripts));

    out.push(`static const SbSpriteInfo sb_sprite${id} = {`);
    out.push(`  .name = ${this.pool.string(sprite.name)},`);
    out.push(`  .is_stage = ${sprite.isStage},`);
    out.push(`  .index = ${id},`);
    out.push(`  .costume_count = ${sprite.costumes.length},`);
    out.push(`  .costumes = sb_costumes${id},`);
    out.push(`  .sound_count = ${sprite.sounds.length},`);
    out.push(`  .sounds = sb_sounds${id},`);
    out.push(`  .var_count = ${sprite.variables.length},`);
    out.push(`  .vars = sb_vars${id},`);
    out.push(`  .list_count = ${sprite.lists.length},`);
    out.push(`  .lists = sb_lists${id},`);
    out.push(`  .script_count = ${sprite.scripts.length},`);
    out.push(`  .scripts = sb_scripts${id},`);
    out.push(`  .static_vars = sb_v${id},`);
    out.push(`  .static_lists = sb_l${id},`);
    out.push(`  .x = ${FunctionEmitter.literal(sprite.x)},`);
    out.push(`  .y = ${FunctionEmitter.literal(sprite.y)},`);
    out.push(`  .direction = ${FunctionEmitter.literal(sprite.direction)},`);
    out.push(`  .size = ${FunctionEmitter.literal(sprite.size)},`);
    out.push(`  .volume = ${FunctionEmitter.literal(sprite.volume)},`);
    out.push(`  .current_costume = ${sprite.currentCostume},`);
    out.push(`  .rotation_style = ${sprite.rotationStyle},`);
    out.push(`  .layer_order = ${this.layerRank(sprite)},`);
    out.push(`  .visible = ${sprite.visible},`);
    out.push(`  .draggable = ${sprite.draggable},`);
    out.push(`  .tempo = ${FunctionEmitter.literal(sprite.tempo)},`);
    out.push(
      `  .video_transparency = ${FunctionEmitter.literal(sprite.videoTransparency)}`
    );
    out.push('};');
    out.push('');
    return out.join('\n');
  }

  // project files can have gaps or ties in their layer numbers, so we renumber them
  private layerRank(sprite: Sprite): number {
    const ordered = [...this.program.sprites].sort((a, b) => {
      if (a.isStage !== b.isStage) {
        return a.isStage ? -1 : 1;
      }
      return a.layerOrder - b.layerOrder || a.index - b.index;
    });
    return ordered.indexOf(sprite);
  }

  private static array(type: string, name: string, rows: string[]): string {
    if (rows.length === 0) {
      return `static const ${type} ${name}[1];`;
    }
    return `static const ${type} ${name}[] = {\n${rows.join(',\n')}\n};`;
  }

  private static wrap(items: string[]): string {
    const lines: string[] = [];
    for (let i = 0; i < items.length; i += 16) {
      lines.push(`  ${items.slice(i, i + 16).join(', ')}`);
    }
    return `\n${lines.join(',\n')}\n`;
  }

  private projectTables(): string {
    const program = this.program;
    const options = this.options;
    const out: string[] = [];

    const sprites = program.sprites.map(
      (sprite) => `  &sb_sprite${sprite.index}`
    );
    out.push(
      `static const SbSpriteInfo *const sb_sprites[] = {\n${sprites.join(',\n')}\n};`
    );

    const names = program.broadcastNames.map(
      (name) => `  ${this.pool.string(name)}`
    );
    out.push(
      names.length > 0
        ? `static SbString *const sb_broadcast_names[] = {\n${names.join(',\n')}\n};`
        : 'static SbString *const sb_broadcast_names[1];'
    );
    out.push(
      `static const int32_t sb_broadcast_ids[] = {${[...program.broadcastIds, -1].join(', ')}};`
    );
    out.push(
      `static const int32_t sb_backdrop_ids[] = {${[...program.backdropIds, -1].join(', ')}};`
    );

    const kinds = { variable: 0, list: 1, reporter: 2 };
    const monitors = program.monitors.map((monitor) => {
      const fields = [
        `.kind = ${kinds[monitor.kind]}`,
        `.sprite = ${monitor.sprite}`,
        `.index = ${monitor.index}`,
        `.mode = ${monitor.mode}`,
        `.label = ${this.pool.string(monitor.label)}`,
        `.param = ${this.pool.string(monitor.param)}`,
        `.opcode = ${this.pool.string(monitor.opcode)}`,
        `.x = ${FunctionEmitter.literal(monitor.x)}`,
        `.y = ${FunctionEmitter.literal(monitor.y)}`,
        `.width = ${FunctionEmitter.literal(monitor.width)}`,
        `.height = ${FunctionEmitter.literal(monitor.height)}`,
        `.slider_min = ${FunctionEmitter.literal(monitor.sliderMin)}`,
        `.slider_max = ${FunctionEmitter.literal(monitor.sliderMax)}`,
        `.visible = ${monitor.visible}`,
        `.discrete = ${monitor.discrete}`
      ];
      return `  {${fields.join(', ')}}`;
    });
    out.push(CodeGenerator.array('SbMonitorInfo', 'sb_monitors', monitors));

    const entries = (this.assets?.entries ?? []).map(
      (entry) => `  {${entry.offset}, ${entry.size}}`
    );
    out.push(CodeGenerator.array('SbAssetInfo', 'sb_assets', entries));
    if (entries.length > 0) {
      out.push('extern const uint8_t sb_asset_data[];');
    }

    out.push('const SbProjectInfo sb_project = {');
    out.push(`  .sprite_count = ${program.sprites.length},`);
    out.push('  .sprites = sb_sprites,');
    out.push(`  .broadcast_count = ${program.broadcastNames.length},`);
    out.push('  .broadcast_names = sb_broadcast_names,');
    out.push('  .broadcast_ids = sb_broadcast_ids,');
    out.push('  .backdrop_ids = sb_backdrop_ids,');
    out.push(`  .has_edge_hats = ${program.hasEdgeHats},`);
    out.push(`  .monitor_count = ${program.monitors.length},`);
    out.push('  .monitors = sb_monitors,');
    out.push(`  .asset_count = ${entries.length},`);
    out.push('  .assets = sb_assets,');
    out.push(
      `  .asset_data = ${entries.length > 0 ? 'sb_asset_data' : 'NULL'},`
    );
    out.push(`  .font_asset = ${this.fontAsset},`);
    out.push(`  .framerate = ${FunctionEmitter.literal(options.framerate)},`);
    out.push(`  .stage_width = ${options.stageWidth},`);
    out.push(`  .stage_height = ${options.stageHeight},`);
    out.push(`  .turbo = ${options.turbo},`);
    out.push(`  .fencing = ${options.fencing},`);
    out.push(`  .warp_timer = ${options.warpTimer},`);
    out.push(`  .misc_limits = ${options.miscLimits},`);
    out.push(`  .max_clones = ${options.maxClones},`);
    out.push(`  .list_limit = ${options.listLimit},`);
    out.push(`  .title = ${this.pool.string(options.title)},`);
    out.push(`  .username = ${this.pool.string(options.username)}`);
    out.push('};');
    out.push('');
    return out.join('\n');
  }
}
