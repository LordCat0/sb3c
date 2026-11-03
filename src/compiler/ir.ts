export interface Variable {
  kind: 'var';
  // sprite that owns it, the stage owns every global
  sprite: Sprite;
  index: number;
  id: string;
  name: string;
  initial: string | number | boolean;
  cloud: boolean;
  // filled in by analysis
  ty: number;
  exact: number;
  shown: boolean;
}

export interface List {
  kind: 'list';
  sprite: Sprite;
  index: number;
  id: string;
  name: string;
  initial: Array<string | number | boolean>;
  ty: number;
  exact: number;
}

export type Storage = Variable | List;

export type Expr =
  | { kind: 'const'; value: string | number | boolean; ty: number }
  | { kind: 'var'; variable: Variable; ty: number }
  | { kind: 'arg'; index: number; ty: number }
  | { kind: 'list_item'; list: List; index: Expr; ty: number }
  | { kind: 'list_length'; list: List; ty: number }
  | { kind: 'list_contains'; list: List; item: Expr; ty: number }
  | { kind: 'list_index_of'; list: List; item: Expr; ty: number }
  | { kind: 'list_contents'; list: List; ty: number }
  | { kind: 'binary'; op: BinaryOp; left: Expr; right: Expr; ty: number }
  | { kind: 'compare'; op: CompareOp; left: Expr; right: Expr; ty: number }
  | { kind: 'and'; left: Expr; right: Expr; ty: number }
  | { kind: 'or'; left: Expr; right: Expr; ty: number }
  | { kind: 'not'; operand: Expr; ty: number }
  | { kind: 'join'; left: Expr; right: Expr; ty: number }
  | { kind: 'letter_of'; index: Expr; text: Expr; ty: number }
  | { kind: 'length'; text: Expr; ty: number }
  | { kind: 'contains'; text: Expr; part: Expr; ty: number }
  | { kind: 'mathop'; fn: string; operand: Expr; ty: number }
  | { kind: 'random'; from: Expr; to: Expr; ty: number }
  | { kind: 'call'; proc: Procedure; args: Expr[]; ty: number }
  | { kind: 'runtime'; spec: RuntimeSpec; args: Expr[]; ty: number };

export type BinaryOp = 'add' | 'sub' | 'mul' | 'div' | 'mod';
export type CompareOp = 'lt' | 'gt' | 'eq';

export type Stmt =
  | { kind: 'set_var'; variable: Variable; value: Expr }
  | { kind: 'change_var'; variable: Variable; value: Expr }
  | { kind: 'list_add'; list: List; item: Expr }
  | { kind: 'list_delete'; list: List; index: Expr }
  | { kind: 'list_delete_all'; list: List }
  | { kind: 'list_insert'; list: List; index: Expr; item: Expr }
  | { kind: 'list_replace'; list: List; index: Expr; item: Expr }
  | { kind: 'if'; condition: Expr; then: Stmt[]; otherwise: Stmt[] }
  | { kind: 'repeat'; times: Expr; body: Stmt[] }
  | { kind: 'forever'; body: Stmt[] }
  | { kind: 'while'; condition: Expr; until: boolean; body: Stmt[] }
  | { kind: 'for_each'; variable: Variable; count: Expr; body: Stmt[] }
  | { kind: 'wait_until'; condition: Expr }
  | { kind: 'stop_script' }
  | { kind: 'return'; value: Expr }
  | { kind: 'call'; proc: Procedure; args: Expr[] }
  | { kind: 'runtime'; spec: RuntimeSpec; args: Expr[] };

// how a block maps onto a function in the C runtime
export interface RuntimeSpec {
  fn: string;
  // one letter per argument: n number, s string, b boolean, v any value, k raw C constant
  // x, y and c are values where text and numbers act differently (keys, speech, names)
  // T passes the current sprite, W passes whether we are in warp mode
  params: string;
  // extra literal arguments glued on after the block inputs
  extra?: string[];
  // result kind for reporters: n number, s string, b boolean, v value
  result?: 'n' | 's' | 'b' | 'v';
  resultTy?: number;
  // the block might hand control to other scripts
  yields?: boolean;
  // the block never comes back, like stop all
  exits?: boolean;
  // the block may read variables behind our back
  readsVars?: boolean;
  // the value only changes between frames
  frameStable?: boolean;
}

export interface Procedure {
  sprite: Sprite;
  code: string;
  warp: boolean;
  argNames: string[];
  argIds: string[];
  argDefaults: Array<string | number | boolean>;
  body: Stmt[];
  defined: boolean;
  index: number;
  // analysis results
  argTy: number[];
  argExact: number[];
  returnTy: number;
  returnExact: number;
  returns: boolean;
  // one entry per flavour, plain then warp
  variants: [ProcVariant, ProcVariant];
}

export interface ProcVariant {
  proc: Procedure;
  warp: boolean;
  used: boolean;
  mayYield: boolean;
  recursive: boolean;
  reads: Set<Storage>;
  writes: Set<Storage>;
  callees: Set<ProcVariant>;
  size: number;
  name: string;
}

export type HatKind =
  | 'flag'
  | 'key'
  | 'clicked'
  | 'backdrop'
  | 'greater'
  | 'broadcast'
  | 'clone'
  | 'touching';

export interface Script {
  sprite: Sprite;
  hat: HatKind;
  // key code, broadcast id or backdrop id
  match: number;
  restart: boolean;
  edge: boolean;
  predicate: Expr | null;
  body: Stmt[];
  index: number;
}

export interface Costume {
  name: string;
  md5ext: string;
  dataFormat: string;
  bitmapResolution: number;
  rotationCenterX: number;
  rotationCenterY: number;
}

export interface Sound {
  name: string;
  md5ext: string;
  dataFormat: string;
}

export interface Sprite {
  index: number;
  name: string;
  isStage: boolean;
  variables: Variable[];
  lists: List[];
  scripts: Script[];
  procedures: Procedure[];
  costumes: Costume[];
  sounds: Sound[];
  // true when a clone of this sprite can ever exist
  cloned: boolean;
  x: number;
  y: number;
  direction: number;
  size: number;
  visible: boolean;
  draggable: boolean;
  rotationStyle: number;
  currentCostume: number;
  layerOrder: number;
  volume: number;
  tempo: number;
  videoTransparency: number;
}

export interface Monitor {
  kind: 'variable' | 'list' | 'reporter';
  sprite: number;
  index: number;
  mode: number;
  label: string;
  param: string;
  opcode: string;
  x: number;
  y: number;
  width: number;
  height: number;
  sliderMin: number;
  sliderMax: number;
  visible: boolean;
  discrete: boolean;
}

export interface Program {
  sprites: Sprite[];
  stage: Sprite;
  // broadcast variables, each maps to the id of its uppercased name
  broadcastNames: string[];
  broadcastIds: number[];
  // backdrop index to hat id
  backdropIds: number[];
  monitors: Monitor[];
  extensions: Set<string>;
  warnings: string[];
  hasEdgeHats: boolean;
}

export class Ir {
  static constant(value: string | number | boolean): Expr {
    return {
      kind: 'const',
      value,
      ty: 0
    };
  }

  // walks every expression directly inside a statement, not into nested statements
  static stmtExprs(stmt: Stmt): Expr[] {
    switch (stmt.kind) {
      case 'set_var':
      case 'change_var':
        return [stmt.value];
      case 'list_add':
        return [stmt.item];
      case 'list_delete':
        return [stmt.index];
      case 'list_insert':
      case 'list_replace':
        return [stmt.index, stmt.item];
      case 'if':
      case 'while':
      case 'wait_until':
        return [stmt.condition];
      case 'repeat':
        return [stmt.times];
      case 'for_each':
        return [stmt.count];
      case 'return':
        return [stmt.value];
      case 'call':
      case 'runtime':
        return stmt.args;
      default:
        return [];
    }
  }

  static stmtBodies(stmt: Stmt): Stmt[][] {
    switch (stmt.kind) {
      case 'if':
        return [stmt.then, stmt.otherwise];
      case 'repeat':
      case 'forever':
      case 'while':
      case 'for_each':
        return [stmt.body];
      default:
        return [];
    }
  }

  static exprChildren(expr: Expr): Expr[] {
    switch (expr.kind) {
      case 'list_item':
        return [expr.index];
      case 'list_contains':
      case 'list_index_of':
        return [expr.item];
      case 'binary':
      case 'compare':
      case 'and':
      case 'or':
      case 'join':
        return [expr.left, expr.right];
      case 'not':
        return [expr.operand];
      case 'letter_of':
        return [expr.index, expr.text];
      case 'length':
        return [expr.text];
      case 'contains':
        return [expr.text, expr.part];
      case 'mathop':
        return [expr.operand];
      case 'random':
        return [expr.from, expr.to];
      case 'call':
      case 'runtime':
        return expr.args;
      default:
        return [];
    }
  }

  static isLoop(stmt: Stmt): boolean {
    return (
      stmt.kind === 'repeat' ||
      stmt.kind === 'forever' ||
      stmt.kind === 'while' ||
      stmt.kind === 'for_each'
    );
  }
}
