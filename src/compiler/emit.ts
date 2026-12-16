import { Analyzer } from './analyze';
import {
  Ir,
  type Expr,
  type List,
  type Procedure,
  type ProcVariant,
  type RuntimeSpec,
  type Sprite,
  type Stmt,
  type Storage,
  type Variable
} from './ir';
import { Ty, Types } from './types';

// how a piece of C represents its value
type Rep = 'num' | 'str' | 'bool' | 'val';

interface Code {
  code: string;
  rep: Rep;
  // the number can be NaN and has to be scrubbed before maths
  nan: boolean;
}

// one procedure activation, either the function itself or something pasted inline
interface Frame {
  id: number;
  proc: Procedure | null;
  warp: boolean;
  args: Code[];
  // where stop and return jump to when we are pasted inline
  exitLabel: string | null;
  exitUsed: boolean;
  result: string | null;
  resultIsNum: boolean;
  depth: number;
}

interface CachedVariable {
  local: string;
  isNum: boolean;
  written: boolean;
}

// the end of a loop lap, kept in pieces so a web build can move the loop elsewhere
interface LapEnd {
  first: number;
  last: number;
  busy: string;
  pause: string[];
  carryOn: string[];
}

// hands out names for text constants shared by the whole program
export interface ConstantPool {
  string(text: string): string;
}

const C_TYPES: Record<Rep, string> = {
  num: 'double',
  str: 'SbString *',
  bool: 'bool',
  val: 'SbValue'
};

const INLINE_SIZE = 80;
const INLINE_DEPTH = 3;
const CACHE_LIMIT = 24;
// scratch only looks this far up the stack when it checks for recursion
const RECURSION_WINDOW = 5;

export class FunctionEmitter {
  private readonly sprite: Sprite;
  private readonly pool: ConstantPool;
  private readonly lines: string[] = [];
  private readonly cache = new Map<Variable, CachedVariable>();
  private readonly callFlags = new WeakMap<Expr, boolean>();
  // locals known to hold a NaN free number right now, and the name to read them by
  private clean = new Map<string, string>();
  private indent = 1;
  private temps = 0;
  private frameIds = 0;
  private frame: Frame;
  private controlDepth = 0;
  private entersWarp = false;
  private countsLaps = false;
  // web builds lift their innermost loops into functions of their own
  private readonly liftLoops: boolean;
  private readonly lifted: string[] = [];
  private readonly locals = new Map<string, string>();
  private readonly lapEnds: LapEnd[] = [];
  private pauses = 0;
  private name = '';

  constructor(sprite: Sprite, pool: ConstantPool, liftLoops = false) {
    this.sprite = sprite;
    this.pool = pool;
    this.liftLoops = liftLoops;
    this.frame = this.newFrame(null, false, [], 0);
  }

  static procReturnType(proc: Procedure): string {
    if (!proc.returns) {
      return 'void';
    }
    return Types.isNum(proc.returnTy) ? 'double' : 'SbValue';
  }

  static procSignature(variant: ProcVariant): string {
    const proc = variant.proc;
    const params = ['SbTarget *self'];
    proc.argNames.forEach((_, index) => {
      params.push(
        `${Types.isNum(proc.argTy[index]) ? 'double' : 'SbValue'} a0_${index}`
      );
    });
    return `static ${FunctionEmitter.procReturnType(proc)} ${variant.name}(${params.join(', ')})`;
  }

  emitScript(name: string, body: Stmt[]): string {
    this.name = name;
    this.planCache(body, false);
    this.reloadAll();
    this.block(body);
    this.flushAll();
    return this.finish(`static void ${name}(SbTarget *self)`);
  }

  emitProcedure(variant: ProcVariant): string {
    const proc = variant.proc;
    this.name = variant.name;
    const args = proc.argNames.map((_, index): Code => {
      this.locals.set(
        `a0_${index}`,
        Types.isNum(proc.argTy[index]) ? 'double' : 'SbValue'
      );
      return {
        code: `a0_${index}`,
        rep: Types.isNum(proc.argTy[index]) ? 'num' : 'val',
        nan: (proc.argTy[index] & Ty.NAN) !== 0
      };
    });
    this.frame = this.newFrame(proc, variant.warp, args, 0);
    this.planCache(proc.body, variant.warp);
    this.reloadAll();
    this.block(proc.body);
    this.flushAll();
    if (proc.returns) {
      this.line(
        Types.isNum(proc.returnTy)
          ? 'return 0.0;'
          : 'return sb_str(&sb_str_empty);'
      );
    }
    return this.finish(FunctionEmitter.procSignature(variant));
  }

  emitPredicate(name: string, predicate: Expr): string {
    const code = this.bool(predicate);
    this.line(`return ${code};`);
    return `static bool ${name}(SbTarget *self) {\n  (void)self;\n${this.lines.join('\n')}\n}\n`;
  }

  private newFrame(
    proc: Procedure | null,
    warp: boolean,
    args: Code[],
    depth: number
  ): Frame {
    return {
      id: this.frameIds++,
      proc,
      warp,
      args,
      exitLabel: null,
      exitUsed: false,
      result: null,
      resultIsNum: false,
      depth
    };
  }

  private finish(signature: string): string {
    if (this.countsLaps) {
      this.lines.unshift('  SB_LAPS(laps);');
    }
    return `${this.lifted.join('')}${signature} {\n${this.lines.join('\n')}\n}\n`;
  }

  private declare(type: string, name: string, value?: string): void {
    this.locals.set(name, type);
    const start = value === undefined ? '' : ` = ${value}`;
    this.line(`${type}${type.endsWith('*') ? '' : ' '}${name}${start};`);
  }

  private line(text: string): void {
    this.lines.push(`${'  '.repeat(this.indent)}${text}`);
  }

  private open(text: string): void {
    this.line(text);
    this.indent++;
  }

  private close(text = '}'): void {
    this.indent--;
    this.line(text);
  }

  private temp(rep: Rep, code: string): string {
    const name = `t${this.temps++}`;
    this.declare(C_TYPES[rep], name, code);
    return name;
  }

  static literal(value: number): string {
    if (Number.isNaN(value)) {
      return 'NAN';
    }
    if (value === Infinity) {
      return 'INFINITY';
    }
    if (value === -Infinity) {
      return '(-INFINITY)';
    }
    if (Object.is(value, -0)) {
      return '(-0.0)';
    }
    const text = String(value);
    const code = /[.e]/.test(text) ? text : `${text}.0`;
    return value < 0 ? `(${code})` : code;
  }

  // the scratch number cast, done ahead of time
  static constNumber(value: string | number | boolean): number {
    if (typeof value === 'number') {
      return Number.isNaN(value) ? 0 : value;
    }
    if (typeof value === 'boolean') {
      return value ? 1 : 0;
    }
    const parsed = Number(value);
    return Number.isNaN(parsed) ? 0 : parsed;
  }

  static constBoolean(value: string | number | boolean): boolean {
    if (typeof value === 'boolean') {
      return value;
    }
    if (typeof value === 'string') {
      return !(
        value === '' ||
        value === '0' ||
        value.toLowerCase() === 'false'
      );
    }
    return Boolean(value);
  }

  private hasCall(expr: Expr): boolean {
    let known = this.callFlags.get(expr);
    if (known === undefined) {
      known =
        expr.kind === 'call' ||
        Ir.exprChildren(expr).some((child) => this.hasCall(child));
      this.callFlags.set(expr, known);
    }
    return known;
  }

  private static shouldInline(variant: ProcVariant, depth: number): boolean {
    return (
      !variant.recursive && variant.size <= INLINE_SIZE && depth < INLINE_DEPTH
    );
  }

  // variable caching: hot variables live in C locals while a script runs
  private planCache(body: Stmt[], warp: boolean): void {
    const weights = new Map<Variable, number>();
    const written = new Set<Variable>();
    let sawLoop = false;

    const touch = (
      storage: Storage | null,
      weight: number,
      write: boolean
    ): void => {
      if (!storage || storage.kind !== 'var') {
        return;
      }
      if (storage.sprite !== this.sprite && !storage.sprite.isStage) {
        return;
      }
      if (weight > 1) {
        weights.set(storage, (weights.get(storage) ?? 0) + weight);
      }
      if (write) {
        written.add(storage);
      }
    };
    const walkCall = (
      proc: Procedure,
      inWarp: boolean,
      weight: number,
      depth: number
    ): void => {
      const variant = Analyzer.variantFor(proc, inWarp);
      if (variant.warp && !inWarp) {
        this.entersWarp = true;
      }
      if (FunctionEmitter.shouldInline(variant, depth)) {
        walk(proc.body, variant.warp, weight, depth + 1);
      }
    };
    const walkExpr = (
      expr: Expr,
      inWarp: boolean,
      weight: number,
      depth: number
    ): void => {
      Analyzer.eachExpr(expr, (inner) => {
        touch(Analyzer.exprStorage(inner), weight, false);
        if (inner.kind === 'call') {
          walkCall(inner.proc, inWarp, weight, depth);
        }
      });
    };
    const walk = (
      stmts: Stmt[],
      inWarp: boolean,
      weight: number,
      depth: number
    ): void => {
      for (const stmt of stmts) {
        const loop = Ir.isLoop(stmt);
        const inner = loop ? Math.min(weight * 10, 1e6) : weight;
        sawLoop = sawLoop || loop;
        touch(
          Analyzer.stmtWrites(stmt),
          stmt.kind === 'for_each' ? inner : weight,
          true
        );
        for (const expr of Ir.stmtExprs(stmt)) {
          walkExpr(expr, inWarp, loop ? inner : weight, depth);
        }
        if (stmt.kind === 'call') {
          walkCall(stmt.proc, inWarp, weight, depth);
        }
        for (const child of Ir.stmtBodies(stmt)) {
          walk(child, inWarp, inner, depth);
        }
      }
    };
    walk(body, warp, 1, 0);
    if (!sawLoop) {
      return;
    }

    const chosen = [...weights.entries()]
      .sort((a, b) => b[1] - a[1])
      .slice(0, CACHE_LIMIT);
    for (const [variable] of chosen) {
      const isNum = Types.isNum(variable.ty);
      const local = `v${this.cache.size}`;
      this.cache.set(variable, {
        local,
        isNum,
        written: written.has(variable)
      });
      this.declare(isNum ? 'double' : 'SbValue', local);
    }
  }

  private storage(variable: Variable): string {
    if (variable.sprite === this.sprite && this.sprite.cloned) {
      return `self->vars[${variable.index}]`;
    }
    return `sb_v${variable.sprite.index}[${variable.index}]`;
  }

  private listRef(list: List): string {
    if (list.sprite === this.sprite && this.sprite.cloned) {
      return `(&self->lists[${list.index}])`;
    }
    return `(&sb_l${list.sprite.index}[${list.index}])`;
  }

  private flushOne(variable: Variable, cached: CachedVariable): void {
    this.line(
      `${this.storage(variable)}${cached.isNum ? '.d' : ''} = ${cached.local};`
    );
  }

  private reloadOne(variable: Variable, cached: CachedVariable): void {
    this.clean.delete(cached.local);
    this.line(
      `${cached.local} = ${this.storage(variable)}${cached.isNum ? '.d' : ''};`
    );
  }

  private flushAll(): void {
    for (const [variable, cached] of this.cache) {
      if (cached.written) {
        this.flushOne(variable, cached);
      }
    }
  }

  private reloadAll(): void {
    for (const [variable, cached] of this.cache) {
      this.reloadOne(variable, cached);
    }
  }

  private flushFor(callee: ProcVariant): void {
    if (callee.mayYield) {
      this.flushAll();
      return;
    }
    for (const [variable, cached] of this.cache) {
      if (
        cached.written &&
        (callee.reads.has(variable) || callee.writes.has(variable))
      ) {
        this.flushOne(variable, cached);
      }
    }
  }

  private reloadFor(callee: ProcVariant): void {
    if (callee.mayYield) {
      this.reloadAll();
      return;
    }
    for (const [variable, cached] of this.cache) {
      if (callee.writes.has(variable)) {
        this.reloadOne(variable, cached);
      }
    }
  }

  // the end of a loop lap, where scratch lets everybody else have a go
  private loopYield(): void {
    this.countsLaps = true;
    const warp = this.frame.warp;
    const busy = warp ? 'sb_warp_busy(laps)' : 'sb_loop_busy(laps)';
    const first = this.lines.length;
    this.open(`if (${busy}) {`);
    this.flushAll();
    this.line(warp ? 'sb_warp_stuck();' : 'sb_yield();');
    this.reloadAll();
    const pause = this.lines.slice(first + 1);
    const carryOn = !warp && this.entersWarp ? ['sb_quick_yield();'] : [];
    if (carryOn.length > 0) {
      this.close('} else {');
      this.indent++;
      carryOn.forEach((text) => this.line(text));
    }
    this.close();
    this.lapEnds.push({ first, last: this.lines.length, busy, pause, carryOn });
  }

  // browsers can only pause code that was rewritten for it, which makes loops crawl.
  // so the innermost ones move into a function that never pauses, it just returns
  // when somebody else needs a turn and gets called again to carry on
  private loop(emit: () => void): void {
    const start = this.lines.length;
    const outer = [...this.locals.keys()];
    const lapEnds = this.lapEnds.length;
    const pauses = this.pauses;
    emit();
    const innermost =
      this.lapEnds.length === lapEnds + 1 && this.pauses === pauses;
    if (this.liftLoops && innermost) {
      this.liftLoop(start, outer, this.lapEnds[lapEnds]);
    }
  }

  private liftLoop(start: number, outer: string[], lapEnd: LapEnd): void {
    const spare = '  '.repeat(this.indent - 1).length;
    const tidy = (text: string): string => text.slice(spare);
    const before = this.lines.slice(start, lapEnd.first).map(tidy);
    const after = this.lines.slice(lapEnd.last).map(tidy);
    const code = [...before, ...after].join('\n');
    const leaves = [...code.matchAll(/\bgoto (\w+);/g)].some(
      ([, label]) => !code.includes(`${label}: ;`)
    );
    if (leaves || /\breturn\b/.test(code)) {
      return;
    }

    const names = new Set(code.match(/(?<![\w.])[a-z]\d+(_\d+)?\b/g));
    const used = outer.filter((name) => names.has(name));
    const written = used.filter((name) =>
      new RegExp(`(?<![\\w.])${name}(--| [-+]?= )`).test(code)
    );
    const field = (name: string): string => {
      const type = this.locals.get(name) as string;
      return `${type}${type.endsWith('*') ? '' : ' '}${name}`;
    };
    const lifted = `${this.name}_l${this.lifted.length}`;
    const params = ['SbTarget *self', ...used.map(field)];
    const fields = written.map((name) => `  ${field(name)};`);
    this.lifted.push(
      [
        `struct ${lifted} {`,
        ...fields,
        '};',
        '',
        `SB_LIFTED static bool ${lifted}(${params.join(', ')}, struct ${lifted} *out) {`,
        '  SB_LAPS(laps);',
        '  bool busy = false;',
        ...before,
        `    if (${lapEnd.busy}) {`,
        '      busy = true;',
        '      break;',
        '    }',
        ...lapEnd.carryOn.map((text) => `    ${text}`),
        ...after,
        ...written.map((name) => `  out->${name} = ${name};`),
        '  return busy;',
        '}',
        '',
        ''
      ].join('\n')
    );

    const takeBack = (): void => {
      written.forEach((name) => this.line(`${name} = out.${name};`));
    };
    this.lines.length = start;
    this.open('{');
    this.line(`struct ${lifted} out;`);
    this.open(`while (${lifted}(${['self', ...used, '&out'].join(', ')})) {`);
    takeBack();
    this.lines.push(...lapEnd.pause);
    this.close();
    takeBack();
    this.close();
  }

  private block(stmts: Stmt[]): void {
    for (const stmt of stmts) {
      this.statement(stmt);
    }
  }

  private nested(stmts: Stmt[]): void {
    this.controlDepth++;
    this.block(stmts);
    this.controlDepth--;
  }

  // runs an emitter for a C block and sorts out which NaN facts are still true after it
  private scoped(loop: boolean, emit: () => void): void {
    const outer = this.clean;
    // a loop body can be entered from its own tail, so it starts out knowing nothing
    this.clean = loop ? new Map() : new Map(outer);
    emit();
    const inner = this.clean;
    this.clean = new Map();
    if (!loop) {
      for (const [local, name] of outer) {
        if (inner.get(local) === name) {
          this.clean.set(local, name);
        }
      }
    }
  }

  private statement(stmt: Stmt): void {
    switch (stmt.kind) {
      case 'set_var':
        this.setVariable(stmt.variable, stmt.value);
        break;
      case 'change_var':
        this.changeVariable(stmt.variable, stmt.value);
        break;
      case 'list_add':
        this.line(
          `sb_list_push(${this.listRef(stmt.list)}, ${this.val(stmt.item)});`
        );
        break;
      case 'list_delete':
        this.listDelete(stmt.list, stmt.index);
        break;
      case 'list_delete_all':
        this.line(`sb_list_clear(${this.listRef(stmt.list)});`);
        break;
      case 'list_insert': {
        const [index, item] = this.operands(
          [stmt.index, stmt.item],
          ['val', 'val']
        );
        this.line(
          `sb_list_insert(${this.listRef(stmt.list)}, ${index}, ${item});`
        );
        break;
      }
      case 'list_replace':
        if (Types.isNum(stmt.index.ty)) {
          const [index, item] = this.operands(
            [stmt.index, stmt.item],
            ['num', 'val']
          );
          this.line(
            `sb_list_replace(${this.listRef(stmt.list)}, ${index}, ${item});`
          );
        } else {
          const [index, item] = this.operands(
            [stmt.index, stmt.item],
            ['val', 'val']
          );
          this.line(
            `sb_list_replace_any(${this.listRef(stmt.list)}, ${index}, ${item});`
          );
        }
        break;
      case 'if':
        this.open(`if (${this.bool(stmt.condition)}) {`);
        this.scoped(false, () => this.nested(stmt.then));
        if (stmt.otherwise.length > 0) {
          this.close('} else {');
          this.indent++;
          this.scoped(false, () => this.nested(stmt.otherwise));
        }
        this.close();
        break;
      case 'repeat':
        this.repeat(stmt.times, stmt.body);
        break;
      case 'forever':
        this.scoped(true, () =>
          this.loop(() => {
            this.open('for (;;) {');
            this.nested(stmt.body);
            this.loopYield();
            this.close();
          })
        );
        break;
      case 'while':
        this.scoped(true, () =>
          this.loop(() => this.whileLoop(stmt.condition, stmt.until, stmt.body))
        );
        break;
      case 'for_each':
        this.scoped(true, () =>
          this.forEach(stmt.variable, stmt.count, stmt.body)
        );
        break;
      case 'wait_until':
        this.scoped(true, () => this.waitUntil(stmt.condition));
        break;
      case 'stop_script':
        this.leave(null);
        break;
      case 'return':
        this.leave(stmt.value);
        break;
      case 'call':
        this.call(stmt.proc, stmt.args, false);
        break;
      case 'runtime':
        this.runtimeStatement(stmt.spec, stmt.args);
        break;
      default:
        break;
    }
  }

  private setVariable(variable: Variable, value: Expr): void {
    const cached = this.cache.get(variable);
    const isNum = Types.isNum(variable.ty);
    const target = cached
      ? cached.local
      : `${this.storage(variable)}${isNum ? '.d' : ''}`;
    if (isNum) {
      this.line(`${target} = ${this.raw(value)};`);
    } else {
      this.line(`${target} = ${this.val(value)};`);
    }
    this.wrote(variable, (value.ty & Ty.NAN) === 0);
  }

  // a cached variable just changed, so whatever we knew about it is stale
  private wrote(variable: Variable, isClean: boolean): void {
    const cached = this.cache.get(variable);
    if (!cached || !cached.isNum) {
      return;
    }
    if (isClean) {
      this.clean.set(cached.local, cached.local);
    } else {
      this.clean.delete(cached.local);
    }
  }

  private changeVariable(variable: Variable, value: Expr): void {
    const cached = this.cache.get(variable);
    const delta = this.num(value);
    if (Types.isNum(variable.ty)) {
      const target = cached ? cached.local : `${this.storage(variable)}.d`;
      const known = cached ? this.clean.get(cached.local) : undefined;
      if (known !== undefined) {
        this.line(`${target} = ${known} + ${delta};`);
      } else if (variable.ty & Ty.NAN) {
        this.line(`${target} = sb_nan0(${target}) + ${delta};`);
      } else {
        this.line(`${target} += ${delta};`);
      }
      // only opposite infinities can turn a sum into NaN
      const sum = Types.add(
        Types.toNumber(variable.ty),
        Types.toNumber(value.ty),
        false,
        false
      );
      this.wrote(variable, (sum & Ty.NAN) === 0);
      return;
    }
    const target = cached ? cached.local : this.storage(variable);
    this.line(`${target} = sb_num(sb_to_num(${target}) + ${delta});`);
  }

  private listDelete(list: List, index: Expr): void {
    const ref = this.listRef(list);
    const last =
      (index.kind === 'const' && index.value === 'last') ||
      (index.kind === 'list_length' && index.list === list);
    if (index.kind === 'const' && index.value === 'all') {
      this.line(`sb_list_clear(${ref});`);
    } else if (last) {
      // deleting the last item is how scratch projects pop a stack
      this.line(`sb_list_pop(${ref});`);
    } else if (Types.isNum(index.ty)) {
      this.line(`sb_list_delete_at(${ref}, ${this.raw(index)});`);
    } else {
      this.line(`sb_list_delete(${ref}, ${this.val(index)});`);
    }
  }

  private repeat(times: Expr, body: Stmt[]): void {
    const counter = `i${this.temps++}`;
    let count: string;
    if (times.kind === 'const') {
      const rounded = Math.round(FunctionEmitter.constNumber(times.value));
      count = rounded >= 9e18 ? 'INT64_MAX' : `${Math.max(0, rounded)}`;
    } else {
      count = `sb_repeat_count(${this.num(times)})`;
    }
    if (this.liftLoops) {
      this.declare('int64_t', counter, count);
    }
    this.scoped(true, () =>
      this.loop(() => {
        if (this.liftLoops) {
          this.open(`while (${counter} > 0) {`);
          this.line(`${counter}--;`);
        } else {
          this.open(
            `for (int64_t ${counter} = ${count}; ${counter} > 0; ${counter}--) {`
          );
        }
        this.nested(body);
        this.loopYield();
        this.close();
      })
    );
  }

  private whileLoop(condition: Expr, until: boolean, body: Stmt[]): void {
    const mark = this.lines.length;
    this.open('for (;;) {');
    const code = this.bool(condition);
    if (this.lines.length === mark + 1) {
      // no helper lines were needed, so a plain while reads nicer
      this.lines.pop();
      this.indent--;
      this.open(`while (${until ? `!${code}` : code}) {`);
    } else {
      this.open(`if (${until ? code : `!${code}`}) {`);
      this.line('break;');
      this.close();
    }
    this.nested(body);
    this.loopYield();
    this.close();
  }

  private forEach(variable: Variable, count: Expr, body: Stmt[]): void {
    const index = `i${this.temps++}`;
    this.open('{');
    this.declare('double', index, '0.0');
    this.loop(() => {
      this.open('for (;;) {');
      // scratch asks for the count again on every lap, and NaN ends the loop
      const limit = this.numberOrNan(count);
      this.open(`if (!(${index} < ${limit})) {`);
      this.line('break;');
      this.close();
      this.line(`${index} += 1.0;`);
      const cached = this.cache.get(variable);
      if (Types.isNum(variable.ty)) {
        this.line(
          `${cached ? cached.local : `${this.storage(variable)}.d`} = ${index};`
        );
      } else {
        this.line(
          `${cached ? cached.local : this.storage(variable)} = sb_num(${index});`
        );
      }
      this.wrote(variable, true);
      this.nested(body);
      this.loopYield();
      this.close();
    });
    this.close();
  }

  private waitUntil(condition: Expr): void {
    this.loop(() => {
      this.open('for (;;) {');
      const code = this.bool(condition);
      this.open(`if (${code}) {`);
      this.line('break;');
      this.close();
      if (this.frame.warp) {
        this.flushAll();
        this.line('sb_warp_wait();');
        this.pauses++;
        this.reloadAll();
      } else {
        this.loopYield();
      }
      this.close();
    });
  }

  // stop this script, or return from a procedure
  private leave(value: Expr | null): void {
    const frame = this.frame;
    if (frame.exitLabel !== null) {
      if (frame.result !== null) {
        if (value) {
          this.line(
            `${frame.result} = ${frame.resultIsNum ? this.raw(value) : this.val(value)};`
          );
        } else if (!frame.resultIsNum) {
          this.line(`${frame.result} = sb_str(&sb_str_empty);`);
        }
      } else if (value && this.hasCall(value)) {
        this.val(value);
      }
      frame.exitUsed = true;
      this.line(`goto ${frame.exitLabel};`);
      return;
    }

    const proc = frame.proc;
    if (!proc || !proc.returns) {
      if (value && this.hasCall(value)) {
        this.val(value);
      }
      this.flushAll();
      this.line('return;');
      return;
    }
    const isNum = Types.isNum(proc.returnTy);
    let result: string;
    if (value) {
      result = this.temp(
        isNum ? 'num' : 'val',
        isNum ? this.raw(value) : this.val(value)
      );
    } else {
      result = isNum ? '0.0' : 'sb_str(&sb_str_empty)';
    }
    this.flushAll();
    this.line(`return ${result};`);
  }

  private call(proc: Procedure, args: Expr[], wantResult: boolean): Code {
    const frame = this.frame;
    const variant = Analyzer.variantFor(proc, frame.warp);
    const empty: Code = { code: '(&sb_str_empty)', rep: 'str', nan: false };

    // arguments are worked out first, in order, just like scratch does
    const reps = args.map((_, index): Rep =>
      Types.isNum(proc.argTy[index]) ? 'num' : 'val'
    );
    const values = args.map((arg, index): Code => {
      const rep = reps[index];
      const code = rep === 'num' ? this.raw(arg) : this.val(arg);
      const simple = arg.kind === 'const';
      return {
        code: simple ? code : this.temp(rep, code),
        rep,
        nan: (proc.argTy[index] & Ty.NAN) !== 0
      };
    });

    if (variant.warp && !frame.warp) {
      this.line('sb_warp_begin();');
    }
    const resultIsNum = Types.isNum(proc.returnTy);
    const resultRep: Rep = resultIsNum ? 'num' : 'val';
    const resultCode = (name: string): Code => {
      return {
        code: name,
        rep: resultRep,
        nan: (proc.returnTy & Ty.NAN) !== 0
      };
    };

    if (FunctionEmitter.shouldInline(variant, frame.depth)) {
      const inner = this.newFrame(proc, variant.warp, values, frame.depth + 1);
      inner.exitLabel = `x${inner.id}`;
      if (wantResult && proc.returns) {
        inner.result = `r${inner.id}`;
        inner.resultIsNum = resultIsNum;
        this.declare(
          resultIsNum ? 'double' : 'SbValue',
          inner.result,
          resultIsNum ? '0.0' : 'sb_str(&sb_str_empty)'
        );
      }
      const savedDepth = this.controlDepth;
      this.scoped(false, () => {
        this.open('{');
        this.frame = inner;
        this.controlDepth = 0;
        this.block(proc.body);
        this.frame = frame;
        this.controlDepth = savedDepth;
        if (inner.exitUsed) {
          this.line(`${inner.exitLabel}: ;`);
        }
        this.close();
      });
      if (!wantResult || !proc.returns) {
        return empty;
      }
      return resultCode(inner.result as string);
    }

    if (
      !variant.warp &&
      frame.proc === proc &&
      this.controlDepth <= RECURSION_WINDOW
    ) {
      this.loopYield();
    }
    this.flushFor(variant);
    const invoke = `${variant.name}(${['self', ...values.map((value) => value.code)].join(', ')})`;
    let result = empty;
    if (wantResult && proc.returns) {
      result = resultCode(this.temp(resultRep, invoke));
    } else {
      this.line(`${invoke};`);
    }
    this.reloadFor(variant);
    return result;
  }

  private runtimeArgs(spec: RuntimeSpec, args: Expr[]): string {
    const modes: Rep[] = [];
    const inputs: Expr[] = [];
    let next = 0;
    for (const letter of spec.params) {
      if (letter === 'T' || letter === 'W') {
        continue;
      }
      const arg = args[next++];
      if (letter === 'k') {
        continue;
      }
      inputs.push(arg);
      modes.push(
        letter === 'n'
          ? 'num'
          : letter === 's'
            ? 'str'
            : letter === 'b'
              ? 'bool'
              : 'val'
      );
    }
    const codes = this.operands(inputs, modes);

    const out: string[] = [];
    next = 0;
    let coded = 0;
    for (const letter of spec.params) {
      if (letter === 'T') {
        out.push('self');
      } else if (letter === 'W') {
        out.push(this.frame.warp ? 'true' : 'false');
      } else if (letter === 'k') {
        const constant = args[next++];
        out.push(constant.kind === 'const' ? String(constant.value) : '0');
      } else {
        next++;
        out.push(codes[coded++]);
      }
    }
    out.push(
      ...(spec.extra ?? []).map((extra) =>
        extra === 'W' ? String(this.frame.warp) : extra
      )
    );
    return out.join(', ');
  }

  private runtimeStatement(spec: RuntimeSpec, args: Expr[]): void {
    const call = `${spec.fn}(${this.runtimeArgs(spec, args)});`;
    if (spec.yields || spec.readsVars || spec.exits) {
      this.flushAll();
    }
    if (spec.yields || spec.exits) {
      this.pauses++;
    }
    this.line(call);
    if (spec.yields) {
      this.reloadAll();
    }
  }

  // evaluates several inputs left to right, parking early ones when a later one runs a procedure
  private operands(exprs: Expr[], modes: Rep[]): string[] {
    return exprs.map((expr, index) => {
      const code = this.as(expr, modes[index]);
      const laterCall = exprs
        .slice(index + 1)
        .some((later) => this.hasCall(later));
      if (laterCall && expr.kind !== 'const') {
        return this.temp(modes[index], code);
      }
      return code;
    });
  }

  private as(expr: Expr, mode: Rep): string {
    switch (mode) {
      case 'num':
        return this.num(expr);
      case 'str':
        return this.str(expr);
      case 'bool':
        return this.bool(expr);
      default:
        return this.val(expr);
    }
  }

  // scratch number cast, NaN becomes zero
  private num(expr: Expr): string {
    if (expr.kind === 'const') {
      return FunctionEmitter.literal(FunctionEmitter.constNumber(expr.value));
    }
    if (expr.kind === 'list_item' && Types.isNum(expr.index.ty)) {
      // a list of nothing but numbers can skip the text checks
      const ref = this.listRef(expr.list);
      if (!Types.isNum(expr.list.ty)) {
        return `sb_list_get_num(${ref}, ${this.raw(expr.index)})`;
      }
      const item = `sb_list_get_raw(${ref}, ${this.raw(expr.index)})`;
      return expr.list.ty & Ty.NAN ? `sb_nan0(${item})` : item;
    }
    const code = this.expression(expr);
    switch (code.rep) {
      case 'num':
        if (!code.nan) {
          return code.code;
        }
        if (expr.kind === 'var' && this.cache.has(expr.variable)) {
          // scrub the NaN out once and remember the clean copy for later reads
          const name = this.temp('num', `sb_nan0(${code.code})`);
          this.clean.set(code.code, name);
          return name;
        }
        return `sb_nan0(${code.code})`;
      case 'bool':
        return `(double)${code.code}`;
      case 'str':
        return `sb_str_to_num(${code.code})`;
      default:
        return `sb_to_num(${code.code})`;
    }
  }

  // the number exactly as it is, NaN included, only for things already known to be numbers
  private raw(expr: Expr): string {
    if (expr.kind === 'const' && typeof expr.value === 'number') {
      return FunctionEmitter.literal(expr.value);
    }
    const code = this.expression(expr);
    if (code.rep === 'num') {
      return code.code;
    }
    return this.num(expr);
  }

  // javascript Number(), where stuff turns into NaN instead of zero
  private numberOrNan(expr: Expr): string {
    if (expr.kind === 'const') {
      return FunctionEmitter.literal(Number(expr.value));
    }
    const code = this.expression(expr);
    switch (code.rep) {
      case 'num':
        return code.code;
      case 'bool':
        return `(double)${code.code}`;
      case 'str':
        return `sb_str_to_num_or_nan(${code.code})`;
      default:
        return `sb_to_num_or_nan(${code.code})`;
    }
  }

  private str(expr: Expr): string {
    if (expr.kind === 'const') {
      return this.pool.string(String(expr.value));
    }
    const code = this.expression(expr);
    switch (code.rep) {
      case 'num':
        return `sb_num_to_str(${code.code})`;
      case 'bool':
        return `(${code.code} ? &sb_str_true : &sb_str_false)`;
      case 'str':
        return code.code;
      default:
        return `sb_to_str(${code.code})`;
    }
  }

  private bool(expr: Expr): string {
    if (expr.kind === 'const') {
      return FunctionEmitter.constBoolean(expr.value) ? 'true' : 'false';
    }
    const code = this.expression(expr);
    switch (code.rep) {
      case 'num':
        return code.nan ? `sb_truthy(${code.code})` : `(${code.code} != 0.0)`;
      case 'bool':
        return code.code;
      case 'str':
        return `sb_str_to_bool(${code.code})`;
      default:
        return `sb_to_bool(${code.code})`;
    }
  }

  private val(expr: Expr): string {
    if (expr.kind === 'const') {
      if (typeof expr.value === 'number') {
        return `sb_num(${FunctionEmitter.literal(expr.value)})`;
      }
      if (typeof expr.value === 'boolean') {
        return `sb_bool(${expr.value})`;
      }
      return `sb_str(${this.pool.string(expr.value)})`;
    }
    const code = this.expression(expr);
    switch (code.rep) {
      case 'num':
        return `sb_num(${code.code})`;
      case 'bool':
        return `sb_bool(${code.code})`;
      case 'str':
        return `sb_str(${code.code})`;
      default:
        return code.code;
    }
  }

  private static number(code: string, ty: number): Code {
    return { code, rep: 'num', nan: (ty & Ty.NAN) !== 0 };
  }

  private expression(expr: Expr): Code {
    switch (expr.kind) {
      case 'const':
        if (typeof expr.value === 'number') {
          return FunctionEmitter.number(
            FunctionEmitter.literal(expr.value),
            expr.ty
          );
        }
        if (typeof expr.value === 'boolean') {
          return { code: String(expr.value), rep: 'bool', nan: false };
        }
        return { code: this.pool.string(expr.value), rep: 'str', nan: false };
      case 'var': {
        const variable = expr.variable;
        const cached = this.cache.get(variable);
        if (Types.isNum(variable.ty)) {
          const known = cached ? this.clean.get(cached.local) : undefined;
          if (known !== undefined) {
            return { code: known, rep: 'num', nan: false };
          }
          return FunctionEmitter.number(
            cached ? cached.local : `${this.storage(variable)}.d`,
            variable.ty
          );
        }
        return {
          code: cached ? cached.local : this.storage(variable),
          rep: 'val',
          nan: false
        };
      }
      case 'arg':
        return (
          this.frame.args[expr.index] ?? FunctionEmitter.number('0.0', Ty.ZERO)
        );
      case 'list_item':
        if (
          expr.index.kind === 'list_length' &&
          expr.index.list === expr.list
        ) {
          return {
            code: `sb_list_last(${this.listRef(expr.list)})`,
            rep: 'val',
            nan: false
          };
        }
        if (Types.isNum(expr.index.ty)) {
          return {
            code: `sb_list_get(${this.listRef(expr.list)}, ${this.raw(expr.index)})`,
            rep: 'val',
            nan: false
          };
        }
        return {
          code: `sb_list_get_any(${this.listRef(expr.list)}, ${this.val(expr.index)})`,
          rep: 'val',
          nan: false
        };
      case 'list_length':
        return FunctionEmitter.number(
          `(double)${this.listRef(expr.list)}->len`,
          expr.ty
        );
      case 'list_contains':
        return {
          code: `sb_list_contains(${this.listRef(expr.list)}, ${this.val(expr.item)})`,
          rep: 'bool',
          nan: false
        };
      case 'list_index_of':
        return FunctionEmitter.number(
          `sb_list_index_of(${this.listRef(expr.list)}, ${this.val(expr.item)})`,
          expr.ty
        );
      case 'list_contents':
        return {
          code: `sb_list_contents(${this.listRef(expr.list)})`,
          rep: 'str',
          nan: false
        };
      case 'binary': {
        const [left, right] = this.operands(
          [expr.left, expr.right],
          ['num', 'num']
        );
        const operators = { add: '+', sub: '-', mul: '*', div: '/' };
        if (expr.op === 'mod') {
          return FunctionEmitter.number(`sb_mod(${left}, ${right})`, expr.ty);
        }
        return FunctionEmitter.number(
          `(${left} ${operators[expr.op]} ${right})`,
          expr.ty
        );
      }
      case 'compare':
        return {
          code: this.compare(expr.op, expr.left, expr.right),
          rep: 'bool',
          nan: false
        };
      case 'and':
      case 'or': {
        const [left, right] = this.operands(
          [expr.left, expr.right],
          ['bool', 'bool']
        );
        return {
          code: `(${left} ${expr.kind === 'and' ? '&&' : '||'} ${right})`,
          rep: 'bool',
          nan: false
        };
      }
      case 'not':
        return { code: `!${this.bool(expr.operand)}`, rep: 'bool', nan: false };
      case 'join': {
        const [left, right] = this.operands(
          [expr.left, expr.right],
          ['str', 'str']
        );
        return {
          code: `sb_str_join(${left}, ${right})`,
          rep: 'str',
          nan: false
        };
      }
      case 'letter_of': {
        if (Types.isNum(expr.text.ty) && expr.text.kind !== 'const') {
          let position = this.num(expr.index);
          if (this.hasCall(expr.text) && expr.index.kind !== 'const') {
            position = this.temp('num', position);
          }
          return {
            code: `sb_num_letter(${this.raw(expr.text)}, ${position})`,
            rep: 'str',
            nan: false
          };
        }
        const [index, text] = this.operands(
          [expr.index, expr.text],
          ['num', 'str']
        );
        return {
          code: `sb_str_letter(${text}, ${index})`,
          rep: 'str',
          nan: false
        };
      }
      case 'length':
        return FunctionEmitter.number(
          `(double)${this.str(expr.text)}->len`,
          expr.ty
        );
      case 'contains': {
        const [text, part] = this.operands(
          [expr.text, expr.part],
          ['str', 'str']
        );
        return {
          code: `sb_str_contains_ci(${text}, ${part})`,
          rep: 'bool',
          nan: false
        };
      }
      case 'mathop':
        return FunctionEmitter.number(
          this.mathop(expr.fn, this.num(expr.operand)),
          expr.ty
        );
      case 'random':
        return FunctionEmitter.number(this.random(expr.from, expr.to), expr.ty);
      case 'call':
        return this.call(expr.proc, expr.args, true);
      case 'runtime': {
        const spec = expr.spec;
        if (spec.readsVars) {
          this.flushAll();
        }
        const code = `${spec.fn}(${this.runtimeArgs(spec, expr.args)})`;
        switch (spec.result) {
          case 'n':
            return FunctionEmitter.number(code, expr.ty);
          case 's':
            return { code, rep: 'str', nan: false };
          case 'b':
            return { code, rep: 'bool', nan: false };
          default:
            return { code, rep: 'val', nan: false };
        }
      }
      default:
        return { code: 'sb_num(0.0)', rep: 'val', nan: false };
    }
  }

  private compare(op: 'lt' | 'gt' | 'eq', left: Expr, right: Expr): string {
    const operators = { lt: '<', gt: '>', eq: '==' };
    // two honest numbers compare the boring way
    if (Types.isCleanNum(left.ty) && Types.isCleanNum(right.ty)) {
      const [a, b] = this.operands([left, right], ['num', 'num']);
      return `(${a} ${operators[op]} ${b})`;
    }
    // text that can never be a number drags the whole thing into a text compare
    const leftText = left.ty !== 0 && (left.ty & ~Ty.STR_NAN) === 0;
    const rightText = right.ty !== 0 && (right.ty & ~Ty.STR_NAN) === 0;
    if (leftText || rightText) {
      if (op === 'eq' && rightText && FunctionEmitter.isPlainText(right)) {
        const [a, b] = this.operands([left, right], ['val', 'str']);
        return `sb_eq_plain(${a}, ${b})`;
      }
      if (op === 'eq' && leftText && FunctionEmitter.isPlainText(left)) {
        const [a, b] = this.operands([left, right], ['str', 'val']);
        return `sb_eq_plain(${b}, ${a})`;
      }
      const [a, b] = this.operands([left, right], ['str', 'str']);
      if (op === 'eq') {
        return `sb_str_eq_ci(${a}, ${b})`;
      }
      return `(sb_str_cmp_ci(${a}, ${b}) ${operators[op]} 0)`;
    }
    const [a, b] = this.operands([left, right], ['val', 'val']);
    return `sb_${op}(${a}, ${b})`;
  }

  // literal text made of letters that lowercase one at a time
  private static isPlainText(expr: Expr): boolean {
    return (
      expr.kind === 'const' &&
      typeof expr.value === 'string' &&
      !/[\u0130\u03a3\u0307\ud800-\udfff]/.test(expr.value)
    );
  }

  private mathop(fn: string, operand: string): string {
    switch (fn) {
      case 'number':
        return operand;
      case 'round':
        return `sb_round(${operand})`;
      case 'abs':
        return `fabs(${operand})`;
      case 'floor':
        return `floor(${operand})`;
      case 'ceiling':
        return `ceil(${operand})`;
      case 'sqrt':
        return `sqrt(${operand})`;
      case 'sin':
        return `sb_sin(${operand})`;
      case 'cos':
        return `sb_cos(${operand})`;
      case 'tan':
        return `sb_tan(${operand})`;
      case 'asin':
        return `((asin(${operand}) * 180.0) / 3.141592653589793)`;
      case 'acos':
        return `((acos(${operand}) * 180.0) / 3.141592653589793)`;
      case 'atan':
        return `((atan(${operand}) * 180.0) / 3.141592653589793)`;
      case 'ln':
        return `log(${operand})`;
      case 'log':
        return `(log(${operand}) / 2.302585092994046)`;
      case 'e ^':
        return `exp(${operand})`;
      case '10 ^':
        return `pow(10.0, ${operand})`;
      default:
        return '0.0';
    }
  }

  private random(from: Expr, to: Expr): string {
    const wholeness = (expr: Expr): boolean | null => {
      if (expr.kind !== 'const') {
        return null;
      }
      if (typeof expr.value === 'string') {
        return !expr.value.includes('.');
      }
      if (typeof expr.value === 'boolean') {
        return true;
      }
      return (
        Number.isNaN(expr.value) ||
        (Number.isInteger(expr.value) && Math.abs(expr.value) < 1e21)
      );
    };
    const fromWhole = wholeness(from);
    const toWhole = wholeness(to);
    if (fromWhole !== null && toWhole !== null) {
      return `sb_random_num(${this.num(from)}, ${this.num(to)}, ${fromWhole && toWhole})`;
    }
    const numeric = (expr: Expr): boolean =>
      expr.kind === 'const'
        ? wholeness(expr) !== null && typeof expr.value !== 'string'
        : Types.isNum(expr.ty);
    if (numeric(from) && numeric(to)) {
      const [a, b] = this.operands([from, to], ['num', 'num']);
      return `sb_random_dd(${a}, ${b})`;
    }
    const [a, b] = this.operands([from, to], ['val', 'val']);
    return `sb_random(${a}, ${b})`;
  }
}
