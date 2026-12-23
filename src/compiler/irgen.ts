import { lookupTable } from '../lookup';
import type { Sb3Block, Sb3Input, Sb3Project, Sb3Target } from '../sb3/types';
import { BlockTable } from './blocks';
import {
  Ir,
  type BinaryOp,
  type CompareOp,
  type Expr,
  type HatKind,
  type List,
  type Procedure,
  type ProcVariant,
  type Program,
  type RuntimeSpec,
  type Script,
  type Sprite,
  type Stmt,
  type Variable
} from './ir';
import { Ty } from './types';

interface HatSpec {
  hat: HatKind;
  restart: boolean;
  edge: boolean;
}

const HATS = lookupTable<HatSpec>({
  event_whenflagclicked: { hat: 'flag', restart: true, edge: false },
  event_whenkeypressed: { hat: 'key', restart: false, edge: false },
  event_whenthisspriteclicked: { hat: 'clicked', restart: true, edge: false },
  event_whenstageclicked: { hat: 'clicked', restart: true, edge: false },
  event_whenbackdropswitchesto: { hat: 'backdrop', restart: true, edge: false },
  event_whengreaterthan: { hat: 'greater', restart: false, edge: true },
  event_whenbroadcastreceived: { hat: 'broadcast', restart: true, edge: false },
  control_start_as_clone: { hat: 'clone', restart: false, edge: false },
  event_whentouchingobject: { hat: 'touching', restart: false, edge: true }
});

const KEY_CODES = lookupTable<number>({
  any: 0,
  space: 1,
  'left arrow': 2,
  'up arrow': 3,
  'right arrow': 4,
  'down arrow': 5,
  enter: 6
});

const BINARY_OPS = lookupTable<BinaryOp>({
  operator_add: 'add',
  operator_subtract: 'sub',
  operator_multiply: 'mul',
  operator_divide: 'div',
  operator_mod: 'mod'
});

const COMPARE_OPS = lookupTable<CompareOp>({
  operator_lt: 'lt',
  operator_gt: 'gt',
  operator_equals: 'eq'
});

const MATH_FUNCTIONS = new Set([
  'abs',
  'floor',
  'ceiling',
  'sqrt',
  'sin',
  'cos',
  'tan',
  'asin',
  'acos',
  'atan',
  'ln',
  'log',
  'e ^',
  '10 ^'
]);

export class IrGenerator {
  private readonly json: Sb3Project;
  private readonly program: Program;
  private readonly broadcastKeys = new Map<string, number>();
  private readonly backdropKeys = new Map<string, number>();
  private readonly proceduresByCode = new Map<Sprite, Map<string, Procedure>>();
  private readonly warned = new Set<string>();
  // definition block id to the procedure it defines, for the sprite being compiled
  private readonly definitions = new Map<string, Procedure>();

  // what we are busy compiling right now
  private target!: Sb3Target;
  private sprite!: Sprite;
  private procedure: Procedure | null = null;

  constructor(json: Sb3Project) {
    this.json = json;
    this.program = {
      sprites: [],
      stage: null as unknown as Sprite,
      broadcastNames: [],
      broadcastIds: [],
      backdropIds: [],
      monitors: [],
      extensions: new Set(json.extensions ?? []),
      warnings: [],
      hasEdgeHats: false
    };
  }

  generate(): Program {
    const targets = this.json.targets;
    for (const target of targets) {
      this.program.sprites.push(this.createSprite(target));
    }
    const stage = this.program.sprites.find((sprite) => sprite.isStage);
    if (!stage) {
      throw new Error('this project has no stage');
    }
    this.program.stage = stage;

    this.collectBroadcasts(targets[stage.index]);
    for (const costume of stage.costumes) {
      this.program.backdropIds.push(this.backdropKey(costume.name));
    }
    this.findClonedSprites();

    for (const sprite of this.program.sprites) {
      this.target = targets[sprite.index];
      this.sprite = sprite;
      this.collectProcedures();
    }
    for (const sprite of this.program.sprites) {
      this.target = targets[sprite.index];
      this.sprite = sprite;
      this.compileSprite();
    }
    this.collectMonitors();
    return this.program;
  }

  private createSprite(target: Sb3Target): Sprite {
    const sprite: Sprite = {
      index: this.program.sprites.length,
      name: target.name,
      isStage: target.isStage,
      variables: [],
      lists: [],
      scripts: [],
      procedures: [],
      costumes: [],
      sounds: [],
      cloned: false,
      x: target.x ?? 0,
      y: target.y ?? 0,
      direction: target.direction ?? 90,
      size: target.size ?? 100,
      visible: target.visible ?? true,
      draggable: target.draggable ?? false,
      rotationStyle:
        BlockTable.rotationStyles[target.rotationStyle ?? 'all around'] ?? 0,
      currentCostume: target.currentCostume ?? 0,
      layerOrder: target.layerOrder ?? 0,
      volume: target.volume ?? 100,
      tempo: target.tempo ?? 60,
      videoTransparency: target.videoTransparency ?? 50
    };
    for (const [id, entry] of Object.entries(target.variables ?? {})) {
      this.addVariable(sprite, id, entry[0], entry[1], entry[2] === true);
    }
    for (const [id, entry] of Object.entries(target.lists ?? {})) {
      this.addList(
        sprite,
        id,
        entry[0],
        Array.isArray(entry[1]) ? entry[1] : []
      );
    }
    for (const costume of target.costumes ?? []) {
      sprite.costumes.push({
        name: costume.name,
        md5ext: costume.md5ext ?? `${costume.assetId}.${costume.dataFormat}`,
        dataFormat: costume.dataFormat,
        bitmapResolution: costume.bitmapResolution ?? 1,
        rotationCenterX: costume.rotationCenterX ?? 0,
        rotationCenterY: costume.rotationCenterY ?? 0
      });
    }
    for (const sound of target.sounds ?? []) {
      sprite.sounds.push({
        name: sound.name,
        md5ext: sound.md5ext ?? `${sound.assetId}.${sound.dataFormat}`,
        dataFormat: sound.dataFormat
      });
    }
    return sprite;
  }

  private addVariable(
    sprite: Sprite,
    id: string,
    name: string,
    initial: unknown,
    cloud: boolean
  ): Variable {
    const variable: Variable = {
      kind: 'var',
      sprite,
      index: sprite.variables.length,
      id,
      name,
      initial: IrGenerator.scalar(initial),
      cloud,
      ty: 0,
      exact: 0,
      shown: false
    };
    sprite.variables.push(variable);
    return variable;
  }

  private addList(
    sprite: Sprite,
    id: string,
    name: string,
    initial: unknown[]
  ): List {
    const list: List = {
      kind: 'list',
      sprite,
      index: sprite.lists.length,
      id,
      name,
      initial: initial.map((item) => IrGenerator.scalar(item)),
      ty: 0,
      exact: 0
    };
    sprite.lists.push(list);
    return list;
  }

  // project files sometimes hide nulls and other junk in their data
  private static scalar(value: unknown): string | number | boolean {
    if (typeof value === 'string' || typeof value === 'boolean') {
      return value;
    }
    if (typeof value === 'number') {
      return value;
    }
    return value === null || value === undefined ? 0 : String(value);
  }

  private collectBroadcasts(stage: Sb3Target): void {
    for (const name of Object.values(stage.broadcasts ?? {})) {
      this.program.broadcastNames.push(name);
      this.program.broadcastIds.push(this.broadcastKey(name));
    }
  }

  private broadcastKey(name: string): number {
    const upper = name.toUpperCase();
    let key = this.broadcastKeys.get(upper);
    if (key === undefined) {
      key = this.broadcastKeys.size;
      this.broadcastKeys.set(upper, key);
    }
    return key;
  }

  private backdropKey(name: string): number {
    const upper = name.toUpperCase();
    let key = this.backdropKeys.get(upper);
    if (key === undefined) {
      key = this.backdropKeys.size;
      this.backdropKeys.set(upper, key);
    }
    return key;
  }

  // a sprite only needs per clone storage if somebody actually clones it
  private findClonedSprites(): void {
    for (const sprite of this.program.sprites) {
      const target = this.json.targets[sprite.index];
      for (const block of Object.values(target.blocks ?? {})) {
        if (
          Array.isArray(block) ||
          block.opcode !== 'control_create_clone_of'
        ) {
          continue;
        }
        this.target = target;
        const option = this.constantInput(block, 'CLONE_OPTION');
        if (option === null) {
          for (const other of this.program.sprites) {
            other.cloned = !other.isStage;
          }
          return;
        }
        const name = String(option);
        const cloned =
          name === '_myself_'
            ? sprite
            : this.program.sprites.find(
                (other) => !other.isStage && other.name === name
              );
        if (cloned && !cloned.isStage) {
          cloned.cloned = true;
        }
      }
    }
  }

  private warn(message: string): void {
    if (!this.warned.has(message)) {
      this.warned.add(message);
      this.program.warnings.push(message);
    }
  }

  private block(id: string | null | undefined): Sb3Block | null {
    if (typeof id !== 'string') {
      return null;
    }
    const block = this.target.blocks[id];
    if (!block || Array.isArray(block)) {
      return null;
    }
    return block;
  }

  private field(block: Sb3Block, name: string): string {
    const field = block.fields?.[name];
    if (!field || field[0] === null || field[0] === undefined) {
      return '';
    }
    return String(field[0]);
  }

  private lookupVariable(
    name: string,
    id: string | null | undefined
  ): Variable {
    const stage = this.program.stage;
    const found =
      this.sprite.variables.find((variable) => variable.id === id) ??
      stage.variables.find((variable) => variable.id === id) ??
      this.sprite.variables.find((variable) => variable.name === name) ??
      stage.variables.find((variable) => variable.name === name);
    if (found) {
      return found;
    }
    // scratch quietly makes a fresh local variable when it can't find one
    return this.addVariable(
      this.sprite,
      id ?? `sb3c-var-${name}`,
      name,
      0,
      false
    );
  }

  private lookupList(name: string, id: string | null | undefined): List {
    const stage = this.program.stage;
    const found =
      this.sprite.lists.find((list) => list.id === id) ??
      stage.lists.find((list) => list.id === id) ??
      this.sprite.lists.find((list) => list.name === name) ??
      stage.lists.find((list) => list.name === name);
    if (found) {
      return found;
    }
    return this.addList(this.sprite, id ?? `sb3c-list-${name}`, name, []);
  }

  private fieldVariable(block: Sb3Block, name: string): Variable {
    const field = block.fields?.[name];
    return this.lookupVariable(String(field?.[0] ?? ''), field?.[1]);
  }

  private fieldList(block: Sb3Block, name: string): List {
    const field = block.fields?.[name];
    return this.lookupList(String(field?.[0] ?? ''), field?.[1]);
  }

  private static parseJsonArray(text: unknown): unknown[] {
    if (typeof text !== 'string') {
      return [];
    }
    try {
      const parsed: unknown = JSON.parse(text);
      return Array.isArray(parsed) ? parsed : [];
    } catch {
      return [];
    }
  }

  private collectProcedures(): void {
    const byCode = new Map<string, Procedure>();
    this.proceduresByCode.set(this.sprite, byCode);
    for (const [id, block] of Object.entries(this.target.blocks ?? {})) {
      if (Array.isArray(block) || block.opcode !== 'procedures_definition') {
        continue;
      }
      const prototype = this.block(
        this.inputBlockId(block.inputs?.custom_block)
      );
      const mutation = prototype?.mutation;
      if (!prototype || !mutation || typeof mutation.proccode !== 'string') {
        continue;
      }
      // the first definition wins when a project has twins
      if (byCode.has(mutation.proccode)) {
        continue;
      }
      const procedure: Procedure = {
        sprite: this.sprite,
        code: mutation.proccode,
        warp: mutation.warp === true || mutation.warp === 'true',
        argNames: IrGenerator.parseJsonArray(mutation.argumentnames).map(
          String
        ),
        argIds: IrGenerator.parseJsonArray(mutation.argumentids).map(String),
        argDefaults: IrGenerator.parseJsonArray(mutation.argumentdefaults).map(
          (value) => IrGenerator.scalar(value)
        ),
        body: [],
        defined: true,
        index: this.sprite.procedures.length,
        argTy: [],
        argExact: [],
        returnTy: 0,
        returnExact: 0,
        returns: false,
        variants: null as unknown as [ProcVariant, ProcVariant]
      };
      procedure.variants = [
        IrGenerator.createVariant(procedure, false),
        IrGenerator.createVariant(procedure, true)
      ];
      this.definitions.set(`${this.sprite.index}:${id}`, procedure);
      byCode.set(procedure.code, procedure);
      this.sprite.procedures.push(procedure);
    }
  }

  private static createVariant(proc: Procedure, warp: boolean): ProcVariant {
    return {
      proc,
      warp,
      used: false,
      mayYield: false,
      recursive: false,
      reads: new Set(),
      writes: new Set(),
      callees: new Set(),
      size: 0,
      name: `sb_p${proc.sprite.index}_${proc.index}${warp ? 'w' : ''}`
    };
  }

  private compileSprite(): void {
    for (const [id, block] of Object.entries(this.target.blocks ?? {})) {
      if (Array.isArray(block) || !block.topLevel) {
        continue;
      }
      const spec = HATS[block.opcode];
      if (spec) {
        this.compileScript(block, spec);
        continue;
      }
      if (block.opcode === 'procedures_definition') {
        const procedure = this.definitions.get(`${this.sprite.index}:${id}`);
        if (procedure) {
          this.procedure = procedure;
          procedure.body = this.stack(block.next);
          this.procedure = null;
        }
      }
    }
  }

  private compileScript(block: Sb3Block, spec: HatSpec): void {
    const script: Script = {
      sprite: this.sprite,
      hat: spec.hat,
      match: 0,
      restart: spec.restart,
      edge: spec.edge,
      predicate: null,
      body: [],
      index: this.sprite.scripts.length
    };
    switch (spec.hat) {
      case 'key':
        script.match = IrGenerator.keyCode(this.field(block, 'KEY_OPTION'));
        break;
      case 'backdrop':
        script.match = this.backdropKey(this.field(block, 'BACKDROP'));
        break;
      case 'broadcast':
        script.match = this.broadcastKey(this.field(block, 'BROADCAST_OPTION'));
        break;
      case 'greater': {
        const menu = this.field(block, 'WHENGREATERTHANMENU').toLowerCase();
        const value = this.input(block, 'VALUE');
        if (menu === 'timer' || menu === 'loudness') {
          const reporter =
            BlockTable.reporters[
              menu === 'timer' ? 'sensing_timer' : 'sensing_loudness'
            ];
          script.predicate = {
            kind: 'compare',
            op: 'gt',
            left: { kind: 'runtime', spec: reporter.spec, args: [], ty: 0 },
            right: { kind: 'mathop', fn: 'number', operand: value, ty: 0 },
            ty: 0
          };
        } else {
          script.predicate = Ir.constant(false);
        }
        this.program.hasEdgeHats = true;
        break;
      }
      case 'touching':
        script.predicate = {
          kind: 'runtime',
          spec: BlockTable.reporters.sensing_touchingobject.spec,
          args: [this.input(block, 'TOUCHINGOBJECTMENU')],
          ty: 0
        };
        this.program.hasEdgeHats = true;
        break;
      default:
        break;
    }
    script.body = this.stack(block.next);
    this.sprite.scripts.push(script);
  }

  static keyCode(name: string): number {
    const special = KEY_CODES[name.toLowerCase()];
    if (special !== undefined) {
      return special;
    }
    const upper = name.toUpperCase();
    if (name.length === 1) {
      return (upper.length === 1 ? upper : name).charCodeAt(0);
    }
    return -1;
  }

  private stack(firstId: string | null | undefined): Stmt[] {
    const out: Stmt[] = [];
    const seen = new Set<string>();
    let id = firstId;
    while (typeof id === 'string' && !seen.has(id)) {
      seen.add(id);
      const block = this.block(id);
      if (!block) {
        break;
      }
      this.statement(block, out);
      id = block.next;
    }
    return out;
  }

  private substack(block: Sb3Block, name: string): Stmt[] {
    return this.stack(this.inputBlockId(block.inputs?.[name]));
  }

  private inputBlockId(input: Sb3Input | undefined): string | null {
    if (!input) {
      return null;
    }
    const value = input[1];
    return typeof value === 'string' ? value : null;
  }

  // a plugged in menu or text box is just a constant wearing a costume
  private shadowConstant(block: Sb3Block): string | null {
    if (!block.shadow) {
      return null;
    }
    const fields = Object.values(block.fields ?? {});
    if (fields.length !== 1 || Object.keys(block.inputs ?? {}).length !== 0) {
      return null;
    }
    const value = fields[0][0];
    return value === null || value === undefined ? '' : String(value);
  }

  // gives back the constant sitting in an input, or null when it has to be computed
  private constantInput(block: Sb3Block, name: string): string | null {
    const input = block.inputs?.[name];
    if (!input) {
      return '';
    }
    const value = input[1];
    if (Array.isArray(value)) {
      if (value[0] >= 12) {
        return null;
      }
      return String(value[1] ?? '');
    }
    if (value === null || value === undefined) {
      return '';
    }
    const inner = this.block(value);
    if (!inner) {
      return '';
    }
    return this.shadowConstant(inner);
  }

  private input(block: Sb3Block, name: string): Expr {
    const input = block.inputs?.[name];
    if (!input) {
      return Ir.constant('');
    }
    const value = input[1];
    if (Array.isArray(value)) {
      const kind = value[0];
      if (kind === 12) {
        const variable = this.lookupVariable(
          String(value[1]),
          String(value[2] ?? '')
        );
        return { kind: 'var', variable, ty: 0 };
      }
      if (kind === 13) {
        const list = this.lookupList(String(value[1]), String(value[2] ?? ''));
        return { kind: 'list_contents', list, ty: 0 };
      }
      return Ir.constant(String(value[1] ?? ''));
    }
    const inner = this.block(value);
    if (!inner) {
      return Ir.constant('');
    }
    const constant = this.shadowConstant(inner);
    if (constant !== null) {
      return Ir.constant(constant);
    }
    return this.expression(inner);
  }

  private inputs(block: Sb3Block, names: string[]): Expr[] {
    return names.map((name) => this.input(block, name));
  }

  private static runtimeExpr(spec: RuntimeSpec, args: Expr[]): Expr {
    return { kind: 'runtime', spec, args, ty: 0 };
  }

  private static raw(code: string | number): Expr {
    return Ir.constant(code);
  }

  private expression(block: Sb3Block): Expr {
    const opcode = block.opcode;
    const binary = BINARY_OPS[opcode];
    if (binary) {
      return {
        kind: 'binary',
        op: binary,
        left: this.input(block, 'NUM1'),
        right: this.input(block, 'NUM2'),
        ty: 0
      };
    }
    const compare = COMPARE_OPS[opcode];
    if (compare) {
      return {
        kind: 'compare',
        op: compare,
        left: this.input(block, 'OPERAND1'),
        right: this.input(block, 'OPERAND2'),
        ty: 0
      };
    }
    const reporter = BlockTable.reporters[opcode];
    if (reporter) {
      return IrGenerator.runtimeExpr(
        reporter.spec,
        this.inputs(block, reporter.inputs)
      );
    }

    switch (opcode) {
      case 'operator_random':
        return {
          kind: 'random',
          from: this.input(block, 'FROM'),
          to: this.input(block, 'TO'),
          ty: 0
        };
      case 'operator_and':
        return {
          kind: 'and',
          left: this.input(block, 'OPERAND1'),
          right: this.input(block, 'OPERAND2'),
          ty: 0
        };
      case 'operator_or':
        return {
          kind: 'or',
          left: this.input(block, 'OPERAND1'),
          right: this.input(block, 'OPERAND2'),
          ty: 0
        };
      case 'operator_not':
        return { kind: 'not', operand: this.input(block, 'OPERAND'), ty: 0 };
      case 'operator_join':
        return {
          kind: 'join',
          left: this.input(block, 'STRING1'),
          right: this.input(block, 'STRING2'),
          ty: 0
        };
      case 'operator_letter_of':
        return {
          kind: 'letter_of',
          index: this.input(block, 'LETTER'),
          text: this.input(block, 'STRING'),
          ty: 0
        };
      case 'operator_length':
        return { kind: 'length', text: this.input(block, 'STRING'), ty: 0 };
      case 'operator_contains':
        return {
          kind: 'contains',
          text: this.input(block, 'STRING1'),
          part: this.input(block, 'STRING2'),
          ty: 0
        };
      case 'operator_round':
        return {
          kind: 'mathop',
          fn: 'round',
          operand: this.input(block, 'NUM'),
          ty: 0
        };
      case 'operator_mathop': {
        const fn = this.field(block, 'OPERATOR').toLowerCase();
        if (!MATH_FUNCTIONS.has(fn)) {
          return Ir.constant(0);
        }
        return { kind: 'mathop', fn, operand: this.input(block, 'NUM'), ty: 0 };
      }
      case 'data_variable':
        return {
          kind: 'var',
          variable: this.fieldVariable(block, 'VARIABLE'),
          ty: 0
        };
      case 'data_listcontents':
        return {
          kind: 'list_contents',
          list: this.fieldList(block, 'LIST'),
          ty: 0
        };
      case 'data_itemoflist':
        return {
          kind: 'list_item',
          list: this.fieldList(block, 'LIST'),
          index: this.input(block, 'INDEX'),
          ty: 0
        };
      case 'data_itemnumoflist':
        return {
          kind: 'list_index_of',
          list: this.fieldList(block, 'LIST'),
          item: this.input(block, 'ITEM'),
          ty: 0
        };
      case 'data_lengthoflist':
        return {
          kind: 'list_length',
          list: this.fieldList(block, 'LIST'),
          ty: 0
        };
      case 'data_listcontainsitem':
        return {
          kind: 'list_contains',
          list: this.fieldList(block, 'LIST'),
          item: this.input(block, 'ITEM'),
          ty: 0
        };
      case 'argument_reporter_string_number':
      case 'argument_reporter_boolean':
        return this.argument(this.field(block, 'VALUE'));
      case 'procedures_call':
        return this.callExpression(block);
      case 'looks_costumenumbername':
        if (this.field(block, 'NUMBER_NAME') === 'number') {
          return IrGenerator.runtimeExpr(
            {
              fn: 'sb_costume_number',
              params: 'T',
              result: 'n',
              resultTy: Ty.POS_INT,
              frameStable: true
            },
            []
          );
        }
        return IrGenerator.runtimeExpr(
          {
            fn: 'sb_costume_name',
            params: 'T',
            result: 's',
            frameStable: true
          },
          []
        );
      case 'looks_backdropnumbername':
        if (this.field(block, 'NUMBER_NAME') === 'number') {
          return IrGenerator.runtimeExpr(
            {
              fn: 'sb_backdrop_number',
              params: '',
              result: 'n',
              resultTy: Ty.POS_INT,
              frameStable: true
            },
            []
          );
        }
        return IrGenerator.runtimeExpr(
          {
            fn: 'sb_backdrop_name',
            params: '',
            result: 's',
            frameStable: true
          },
          []
        );
      case 'sensing_current': {
        const unit =
          BlockTable.currentUnits[
            this.field(block, 'CURRENTMENU').toLowerCase()
          ];
        if (!unit) {
          return Ir.constant(0);
        }
        return IrGenerator.runtimeExpr(
          {
            fn: 'sb_current',
            params: 'k',
            result: 'n',
            resultTy: Ty.POS_INT | Ty.ZERO
          },
          [IrGenerator.raw(unit)]
        );
      }
      case 'sensing_of':
        return this.sensingOf(block);
      default:
        this.warn(`unsupported reporter "${opcode}", it will report nothing`);
        return Ir.constant('');
    }
  }

  private argument(name: string): Expr {
    const procedure = this.procedure;
    if (!procedure) {
      return Ir.constant(0);
    }
    const index = procedure.argNames.lastIndexOf(name);
    if (index < 0) {
      return Ir.constant(0);
    }
    return { kind: 'arg', index, ty: 0 };
  }

  private callArguments(block: Sb3Block, procedure: Procedure): Expr[] {
    return procedure.argIds.map((id, index) => {
      // an input with nothing plugged in falls back to the default too
      const input = block.inputs?.[id];
      if (input && input[1] !== null && input[1] !== undefined) {
        return this.input(block, id);
      }
      return Ir.constant(procedure.argDefaults[index] ?? '');
    });
  }

  private findProcedure(block: Sb3Block): Procedure | null {
    const code = block.mutation?.proccode;
    if (typeof code !== 'string') {
      return null;
    }
    return this.proceduresByCode.get(this.sprite)?.get(code) ?? null;
  }

  private callExpression(block: Sb3Block): Expr {
    const procedure = this.findProcedure(block);
    if (!procedure) {
      return Ir.constant('');
    }
    return {
      kind: 'call',
      proc: procedure,
      args: this.callArguments(block, procedure),
      ty: 0
    };
  }

  private sensingOf(block: Sb3Block): Expr {
    const property = this.field(block, 'PROPERTY');
    const object = this.constantInput(block, 'OBJECT');
    const builtin = BlockTable.ofProperties[property];
    const spec: RuntimeSpec = {
      fn: 'sb_sensing_of',
      params: 'vks',
      result: 'v',
      readsVars: true
    };

    if (object !== null) {
      const sprite =
        object === '_stage_'
          ? this.program.stage
          : this.program.sprites.find(
              (candidate) => !candidate.isStage && candidate.name === object
            );
      if (!sprite) {
        return Ir.constant(0);
      }
      const stageOnly =
        property === 'backdrop #' ||
        property === 'background #' ||
        property === 'backdrop name';
      const isBuiltin =
        builtin !== undefined &&
        (sprite.isStage ? stageOnly || property === 'volume' : !stageOnly);
      if (!isBuiltin) {
        const variable = sprite.variables.find(
          (candidate) => candidate.name === property
        );
        if (!variable) {
          return Ir.constant(0);
        }
        // reading the original while we might be a clone needs the careful route
        if (sprite !== this.sprite || !sprite.cloned) {
          return { kind: 'var', variable, ty: 0 };
        }
      }
    }
    return IrGenerator.runtimeExpr(spec, [
      this.input(block, 'OBJECT'),
      IrGenerator.raw(builtin ?? 'SB_OF_VARIABLE'),
      Ir.constant(property)
    ]);
  }

  private static runtimeStmt(spec: RuntimeSpec, args: Expr[]): Stmt {
    return { kind: 'runtime', spec, args };
  }

  private statement(block: Sb3Block, out: Stmt[]): void {
    const opcode = block.opcode;
    const command = BlockTable.commands[opcode];
    if (command) {
      out.push(
        IrGenerator.runtimeStmt(
          command.spec,
          this.inputs(block, command.inputs)
        )
      );
      return;
    }
    if (BlockTable.ignored.has(opcode)) {
      return;
    }

    switch (opcode) {
      case 'control_repeat':
        out.push({
          kind: 'repeat',
          times: this.input(block, 'TIMES'),
          body: this.substack(block, 'SUBSTACK')
        });
        break;
      case 'control_forever':
        out.push({ kind: 'forever', body: this.substack(block, 'SUBSTACK') });
        break;
      case 'control_if':
        out.push({
          kind: 'if',
          condition: this.input(block, 'CONDITION'),
          then: this.substack(block, 'SUBSTACK'),
          otherwise: []
        });
        break;
      case 'control_if_else':
        out.push({
          kind: 'if',
          condition: this.input(block, 'CONDITION'),
          then: this.substack(block, 'SUBSTACK'),
          otherwise: this.substack(block, 'SUBSTACK2')
        });
        break;
      case 'control_repeat_until':
        out.push({
          kind: 'while',
          condition: this.input(block, 'CONDITION'),
          until: true,
          body: this.substack(block, 'SUBSTACK')
        });
        break;
      case 'control_while':
        out.push({
          kind: 'while',
          condition: this.input(block, 'CONDITION'),
          until: false,
          body: this.substack(block, 'SUBSTACK')
        });
        break;
      case 'control_for_each':
        out.push({
          kind: 'for_each',
          variable: this.fieldVariable(block, 'VARIABLE'),
          count: this.input(block, 'VALUE'),
          body: this.substack(block, 'SUBSTACK')
        });
        break;
      case 'control_wait_until':
        out.push({
          kind: 'wait_until',
          condition: this.input(block, 'CONDITION')
        });
        break;
      case 'control_all_at_once':
        out.push(...this.substack(block, 'SUBSTACK'));
        break;
      case 'control_stop':
        this.stop(block, out);
        break;
      case 'control_create_clone_of': {
        const option = this.constantInput(block, 'CLONE_OPTION');
        if (option === '_myself_') {
          out.push(
            IrGenerator.runtimeStmt(
              { fn: 'sb_create_clone_of_self', params: 'T', readsVars: true },
              []
            )
          );
        } else {
          out.push(
            IrGenerator.runtimeStmt(
              { fn: 'sb_create_clone', params: 'Tv', readsVars: true },
              [this.input(block, 'CLONE_OPTION')]
            )
          );
        }
        break;
      }
      case 'event_broadcast':
      case 'event_broadcastandwait':
        this.broadcast(block, opcode === 'event_broadcastandwait', out);
        break;
      case 'data_setvariableto':
        out.push({
          kind: 'set_var',
          variable: this.fieldVariable(block, 'VARIABLE'),
          value: this.input(block, 'VALUE')
        });
        break;
      case 'data_changevariableby':
        out.push({
          kind: 'change_var',
          variable: this.fieldVariable(block, 'VARIABLE'),
          value: this.input(block, 'VALUE')
        });
        break;
      case 'data_showvariable':
      case 'data_hidevariable': {
        const variable = this.fieldVariable(block, 'VARIABLE');
        variable.shown = true;
        out.push(
          this.showMonitor(
            variable.sprite,
            variable.index,
            false,
            opcode === 'data_showvariable'
          )
        );
        break;
      }
      case 'data_showlist':
      case 'data_hidelist': {
        const list = this.fieldList(block, 'LIST');
        out.push(
          this.showMonitor(
            list.sprite,
            list.index,
            true,
            opcode === 'data_showlist'
          )
        );
        break;
      }
      case 'data_addtolist':
        out.push({
          kind: 'list_add',
          list: this.fieldList(block, 'LIST'),
          item: this.input(block, 'ITEM')
        });
        break;
      case 'data_deleteoflist':
        out.push({
          kind: 'list_delete',
          list: this.fieldList(block, 'LIST'),
          index: this.input(block, 'INDEX')
        });
        break;
      case 'data_deletealloflist':
        out.push({
          kind: 'list_delete_all',
          list: this.fieldList(block, 'LIST')
        });
        break;
      case 'data_insertatlist':
        out.push({
          kind: 'list_insert',
          list: this.fieldList(block, 'LIST'),
          index: this.input(block, 'INDEX'),
          item: this.input(block, 'ITEM')
        });
        break;
      case 'data_replaceitemoflist':
        out.push({
          kind: 'list_replace',
          list: this.fieldList(block, 'LIST'),
          index: this.input(block, 'INDEX'),
          item: this.input(block, 'ITEM')
        });
        break;
      case 'looks_changeeffectby':
      case 'looks_seteffectto': {
        const effect =
          BlockTable.effects[this.field(block, 'EFFECT').toLowerCase()];
        if (effect === undefined) {
          break;
        }
        const change = opcode === 'looks_changeeffectby';
        out.push(
          IrGenerator.runtimeStmt(
            {
              fn: change ? 'sb_change_effect' : 'sb_set_effect',
              params: 'Tkn'
            },
            [
              IrGenerator.raw(effect),
              this.input(block, change ? 'CHANGE' : 'VALUE')
            ]
          )
        );
        break;
      }
      case 'looks_gotofrontback': {
        const front = this.field(block, 'FRONT_BACK') === 'front';
        out.push(
          IrGenerator.runtimeStmt(
            { fn: front ? 'sb_go_to_front' : 'sb_go_to_back', params: 'T' },
            []
          )
        );
        break;
      }
      case 'looks_goforwardbackwardlayers': {
        let layers = this.input(block, 'NUM');
        if (this.field(block, 'FORWARD_BACKWARD') !== 'forward') {
          layers = {
            kind: 'binary',
            op: 'sub',
            left: Ir.constant(0),
            right: layers,
            ty: 0
          };
        }
        out.push(
          IrGenerator.runtimeStmt({ fn: 'sb_go_layers', params: 'Tn' }, [
            layers
          ])
        );
        break;
      }
      case 'motion_setrotationstyle': {
        const style = BlockTable.rotationStyles[this.field(block, 'STYLE')];
        if (style !== undefined) {
          out.push(
            IrGenerator.runtimeStmt(
              { fn: 'sb_set_rotation_style', params: 'Tk' },
              [IrGenerator.raw(style)]
            )
          );
        }
        break;
      }
      case 'sound_seteffectto':
      case 'sound_changeeffectby': {
        const effect = this.field(block, 'EFFECT').toLowerCase();
        if (effect !== 'pitch' && effect !== 'pan') {
          break;
        }
        out.push(
          IrGenerator.runtimeStmt(
            {
              fn: 'sb_set_sound_effect',
              params: 'Tkn',
              extra: [
                opcode === 'sound_changeeffectby' ? 'true' : 'false',
                'W'
              ],
              yields: true
            },
            [
              IrGenerator.raw(effect === 'pitch' ? 0 : 1),
              this.input(block, 'VALUE')
            ]
          )
        );
        break;
      }
      case 'sensing_setdragmode': {
        const draggable = this.field(block, 'DRAG_MODE') === 'draggable';
        out.push(
          IrGenerator.runtimeStmt(
            { fn: 'sb_set_drag_mode', params: 'T', extra: [String(draggable)] },
            []
          )
        );
        break;
      }
      case 'procedures_call': {
        const procedure = this.findProcedure(block);
        if (procedure) {
          out.push({
            kind: 'call',
            proc: procedure,
            args: this.callArguments(block, procedure)
          });
        }
        break;
      }
      case 'procedures_return':
        if (this.procedure) {
          this.procedure.returns = true;
          out.push({ kind: 'return', value: this.input(block, 'VALUE') });
        } else {
          out.push({ kind: 'stop_script' });
        }
        break;
      default:
        this.warn(`unsupported block "${opcode}", it will be skipped`);
        break;
    }
  }

  private showMonitor(
    sprite: Sprite,
    index: number,
    isList: boolean,
    visible: boolean
  ): Stmt {
    return IrGenerator.runtimeStmt(
      {
        fn: 'sb_show_variable',
        params: 'T',
        extra: [
          String(sprite.index),
          String(index),
          String(isList),
          String(visible)
        ]
      },
      []
    );
  }

  private stop(block: Sb3Block, out: Stmt[]): void {
    const option = this.field(block, 'STOP_OPTION');
    if (option === 'all') {
      out.push(
        IrGenerator.runtimeStmt(
          { fn: 'sb_stop_all', params: '', exits: true },
          []
        )
      );
    } else if (option === 'this script') {
      out.push({ kind: 'stop_script' });
    } else if (
      option === 'other scripts in sprite' ||
      option === 'other scripts in stage'
    ) {
      out.push(
        IrGenerator.runtimeStmt(
          { fn: 'sb_stop_other_scripts', params: 'T' },
          []
        )
      );
    }
  }

  private broadcast(block: Sb3Block, wait: boolean, out: Stmt[]): void {
    const input = block.inputs?.BROADCAST_INPUT;
    const value = input?.[1];
    let name: string | null = null;
    let id: string | null = null;
    if (Array.isArray(value) && value[0] === 11) {
      name = String(value[1]);
      id = String(value[2] ?? '');
    } else if (typeof value === 'string') {
      const menu = this.block(value);
      if (menu && menu.shadow && menu.fields?.BROADCAST_OPTION) {
        name = String(menu.fields.BROADCAST_OPTION[0] ?? '');
        id = menu.fields.BROADCAST_OPTION[1] ?? null;
      }
    } else if (!Array.isArray(value)) {
      // nothing plugged in means nothing to shout
      return;
    }

    if (name === null) {
      const spec: RuntimeSpec = wait
        ? { fn: 'sb_broadcast_and_wait', params: 'vW', yields: true }
        : { fn: 'sb_broadcast', params: 'v' };
      out.push(
        IrGenerator.runtimeStmt(spec, [this.input(block, 'BROADCAST_INPUT')])
      );
      return;
    }

    // scratch finds the message by id first and by name second
    const stage = this.json.targets[this.program.stage.index];
    const broadcasts = lookupTable(stage.broadcasts ?? {});
    let resolved: string | undefined = id !== null ? broadcasts[id] : undefined;
    if (resolved === undefined) {
      const lower = name.toLowerCase();
      resolved = Object.values(broadcasts).find(
        (candidate) => candidate.toLowerCase() === lower
      );
    }
    if (resolved === undefined) {
      return;
    }
    const key = this.broadcastKey(resolved);
    const spec: RuntimeSpec = wait
      ? { fn: 'sb_broadcast_id_and_wait', params: 'kW', yields: true }
      : { fn: 'sb_broadcast_id', params: 'k' };
    out.push(IrGenerator.runtimeStmt(spec, [IrGenerator.raw(key)]));
  }

  private collectMonitors(): void {
    const modes = lookupTable<number>({
      default: 0,
      large: 1,
      slider: 2,
      list: 3
    });
    for (const monitor of this.json.monitors ?? []) {
      const owner = monitor.spriteName
        ? this.program.sprites.find(
            (sprite) => !sprite.isStage && sprite.name === monitor.spriteName
          )
        : this.program.stage;
      if (!owner) {
        continue;
      }
      let kind: 'variable' | 'list' | 'reporter' = 'reporter';
      let index = 0;
      let label = '';
      if (monitor.opcode === 'data_variable') {
        const variable =
          owner.variables.find((candidate) => candidate.id === monitor.id) ??
          owner.variables.find(
            (candidate) => candidate.name === monitor.params?.VARIABLE
          );
        if (!variable) {
          continue;
        }
        variable.shown = true;
        kind = 'variable';
        index = variable.index;
        label = variable.name;
      } else if (monitor.opcode === 'data_listcontents') {
        const list =
          owner.lists.find((candidate) => candidate.id === monitor.id) ??
          owner.lists.find(
            (candidate) => candidate.name === monitor.params?.LIST
          );
        if (!list) {
          continue;
        }
        kind = 'list';
        index = list.index;
        label = list.name;
      }
      if (!owner.isStage && kind !== 'reporter') {
        label = `${owner.name}: ${label}`;
      }
      this.program.monitors.push({
        kind,
        sprite: owner.index,
        index,
        mode: modes[monitor.mode] ?? 0,
        label,
        param: Object.values(monitor.params ?? {})[0] ?? '',
        opcode: monitor.opcode,
        x: monitor.x ?? 0,
        y: monitor.y ?? 0,
        width: monitor.width ?? 0,
        height: monitor.height ?? 0,
        sliderMin: monitor.sliderMin ?? 0,
        sliderMax: monitor.sliderMax ?? 100,
        visible: monitor.visible === true,
        discrete: monitor.isDiscrete !== false
      });
    }
  }
}
