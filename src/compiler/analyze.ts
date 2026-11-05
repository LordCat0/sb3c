import {
  Ir,
  type Expr,
  type Procedure,
  type ProcVariant,
  type Program,
  type Stmt,
  type Storage,
  type Variable
} from './ir';
import { Ty, Types } from './types';

// anything a value can sit in while it travels through the project
interface Holder {
  wholeSensitive: boolean;
  fractionSensitive: boolean;
  sources: Set<Holder>;
  constants: Array<Expr & { kind: 'const' }>;
}

type Body = { proc: Procedure | null; stmts: Stmt[]; predicate: Expr | null };

export class Analyzer {
  private readonly program: Program;
  private readonly bodies: Body[] = [];
  private readonly holders = new Map<object, Holder>();
  private readonly argHolders = new Map<Procedure, Holder[]>();
  private numericNames = false;
  private changed = false;

  constructor(program: Program) {
    this.program = program;
  }

  run(): void {
    this.markVariants();
    this.collectBodies();
    this.foldConstants();
    this.settleExactness();
    this.inferTypes();
    this.summarize();
  }

  static variantFor(proc: Procedure, warp: boolean): ProcVariant {
    return proc.variants[warp || proc.warp ? 1 : 0];
  }

  static eachStmt(stmts: Stmt[], visit: (stmt: Stmt) => void): void {
    for (const stmt of stmts) {
      visit(stmt);
      for (const body of Ir.stmtBodies(stmt)) {
        Analyzer.eachStmt(body, visit);
      }
    }
  }

  static eachExpr(expr: Expr, visit: (expr: Expr) => void): void {
    visit(expr);
    for (const child of Ir.exprChildren(expr)) {
      Analyzer.eachExpr(child, visit);
    }
  }

  static eachExprIn(stmts: Stmt[], visit: (expr: Expr) => void): void {
    Analyzer.eachStmt(stmts, (stmt) => {
      for (const expr of Ir.stmtExprs(stmt)) {
        Analyzer.eachExpr(expr, visit);
      }
    });
  }

  private markVariants(): void {
    const pending: ProcVariant[] = [];
    const visit = (
      stmts: Stmt[],
      warp: boolean,
      owner: ProcVariant | null
    ): void => {
      const mark = (proc: Procedure): void => {
        const variant = Analyzer.variantFor(proc, warp);
        if (owner) {
          owner.callees.add(variant);
        }
        if (!variant.used) {
          variant.used = true;
          pending.push(variant);
        }
      };
      Analyzer.eachStmt(stmts, (stmt) => {
        if (stmt.kind === 'call') {
          mark(stmt.proc);
        }
        for (const expr of Ir.stmtExprs(stmt)) {
          Analyzer.eachExpr(expr, (inner) => {
            if (inner.kind === 'call') {
              mark(inner.proc);
            }
          });
        }
      });
    };
    for (const sprite of this.program.sprites) {
      for (const script of sprite.scripts) {
        visit(script.body, false, null);
      }
    }
    while (pending.length > 0) {
      const variant = pending.pop() as ProcVariant;
      visit(variant.proc.body, variant.warp, variant);
    }
  }

  private collectBodies(): void {
    for (const sprite of this.program.sprites) {
      for (const script of sprite.scripts) {
        this.bodies.push({
          proc: null,
          stmts: script.body,
          predicate: script.predicate
        });
      }
      for (const proc of sprite.procedures) {
        if (proc.variants[0].used || proc.variants[1].used) {
          this.bodies.push({ proc, stmts: proc.body, predicate: null });
        }
      }
    }
  }

  // constants: text typed into number slots becomes a real number right away

  // the scratch number cast, where anything odd lands on zero
  private static cast(expr: Expr): void {
    if (expr.kind !== 'const') {
      return;
    }
    const value = Number(expr.value);
    expr.value = Number.isNaN(value) ? 0 : value;
  }

  // only for text that reads the same as its number, so nothing can tell the difference
  private static castCanonical(expr: Expr): void {
    if (
      expr.kind === 'const' &&
      typeof expr.value === 'string' &&
      Analyzer.canonical(expr.value)
    ) {
      expr.value = Number(expr.value);
    }
  }

  private static castRuntimeArgs(params: string, args: Expr[]): void {
    let index = 0;
    for (const letter of params) {
      if (letter === 'T' || letter === 'W') {
        continue;
      }
      const arg = args[index++];
      if (letter === 'n') {
        Analyzer.cast(arg);
      }
    }
  }

  private foldConstants(): void {
    const visitExpr = (expr: Expr): void => {
      switch (expr.kind) {
        case 'binary':
          Analyzer.cast(expr.left);
          Analyzer.cast(expr.right);
          break;
        case 'mathop':
          Analyzer.cast(expr.operand);
          break;
        case 'letter_of':
          Analyzer.cast(expr.index);
          break;
        case 'compare':
          Analyzer.castCanonical(expr.left);
          Analyzer.castCanonical(expr.right);
          break;
        case 'list_item':
          Analyzer.castCanonical(expr.index);
          break;
        case 'runtime':
          Analyzer.castRuntimeArgs(expr.spec.params, expr.args);
          break;
        default:
          break;
      }
    };
    for (const body of this.bodies) {
      Analyzer.eachStmt(body.stmts, (stmt) => {
        switch (stmt.kind) {
          case 'change_var':
            Analyzer.cast(stmt.value);
            break;
          case 'repeat':
            Analyzer.cast(stmt.times);
            break;
          case 'for_each':
            Analyzer.castCanonical(stmt.count);
            break;
          case 'list_delete':
          case 'list_insert':
          case 'list_replace':
            Analyzer.castCanonical(stmt.index);
            break;
          case 'runtime':
            Analyzer.castRuntimeArgs(stmt.spec.params, stmt.args);
            break;
          default:
            break;
        }
        for (const expr of Ir.stmtExprs(stmt)) {
          Analyzer.eachExpr(expr, visitExpr);
        }
      });
      if (body.predicate) {
        Analyzer.eachExpr(body.predicate, visitExpr);
      }
    }
  }

  // exactness: can "5" quietly become 5 without anybody noticing
  private holder(key: object): Holder {
    let holder = this.holders.get(key);
    if (!holder) {
      holder = {
        wholeSensitive: false,
        fractionSensitive: false,
        sources: new Set(),
        constants: []
      };
      this.holders.set(key, holder);
    }
    return holder;
  }

  private argHolder(proc: Procedure, index: number): Holder {
    let holders = this.argHolders.get(proc);
    if (!holders) {
      holders = [];
      this.argHolders.set(proc, holders);
    }
    while (holders.length <= index) {
      holders.push(this.holder({}));
    }
    return holders[index];
  }

  // text that reads exactly the same once it becomes a number
  static canonical(text: string): boolean {
    if (text === '' || /[eE]/.test(text)) {
      return false;
    }
    const value = Number(text);
    return Number.isFinite(value) && String(value) === text;
  }

  // every place the value of an expression may have come from untouched
  private flowSources(expr: Expr, proc: Procedure | null, into: Holder): void {
    switch (expr.kind) {
      case 'const':
        if (typeof expr.value === 'string') {
          into.constants.push(expr);
        }
        break;
      case 'var':
        into.sources.add(this.holder(expr.variable));
        break;
      case 'list_item':
        into.sources.add(this.holder(expr.list));
        break;
      case 'arg':
        if (proc) {
          into.sources.add(this.argHolder(proc, expr.index));
        }
        break;
      case 'call':
        into.sources.add(this.holder(expr.proc));
        break;
      case 'runtime':
        if (expr.spec.fn === 'sb_sensing_of') {
          const name = expr.args[2];
          for (const sprite of this.program.sprites) {
            for (const variable of sprite.variables) {
              if (name.kind === 'const' && variable.name === name.value) {
                into.sources.add(this.holder(variable));
              }
            }
          }
        }
        break;
      default:
        break;
    }
  }

  private sink(
    expr: Expr,
    proc: Procedure | null,
    whole: boolean,
    fraction: boolean
  ): void {
    const probe = this.holder({});
    probe.wholeSensitive = whole;
    probe.fractionSensitive = fraction;
    this.flowSources(expr, proc, probe);
    // constants sitting right in the sink stay exactly as written
    probe.constants.length = 0;
  }

  private recordFlows(body: Body): void {
    const proc = body.proc;
    const visitExpr = (expr: Expr): void => {
      if (expr.kind === 'call') {
        expr.args.forEach((arg, index) => {
          this.flowSources(arg, proc, this.argHolder(expr.proc, index));
        });
      }
      if (expr.kind === 'runtime') {
        this.recordSinks(expr.spec.params, expr.args, proc);
      }
    };
    Analyzer.eachStmt(body.stmts, (stmt) => {
      switch (stmt.kind) {
        case 'set_var':
          this.flowSources(stmt.value, proc, this.holder(stmt.variable));
          break;
        case 'list_add':
        case 'list_insert':
        case 'list_replace':
          this.flowSources(stmt.item, proc, this.holder(stmt.list));
          break;
        case 'return':
          if (proc) {
            this.flowSources(stmt.value, proc, this.holder(proc));
          }
          break;
        case 'call':
          stmt.args.forEach((arg, index) => {
            this.flowSources(arg, proc, this.argHolder(stmt.proc, index));
          });
          break;
        case 'runtime':
          this.recordSinks(stmt.spec.params, stmt.args, proc);
          break;
        default:
          break;
      }
      for (const expr of Ir.stmtExprs(stmt)) {
        Analyzer.eachExpr(expr, visitExpr);
      }
    });
    if (body.predicate) {
      Analyzer.eachExpr(body.predicate, visitExpr);
    }
  }

  private recordSinks(
    params: string,
    args: Expr[],
    proc: Procedure | null
  ): void {
    let index = 0;
    for (const letter of params) {
      if (letter === 'T' || letter === 'W') {
        continue;
      }
      const arg = args[index++];
      if (letter === 'x') {
        this.sink(arg, proc, true, true);
      } else if (letter === 'c') {
        this.sink(arg, proc, this.numericNames, this.numericNames);
      } else if (letter === 'y') {
        this.sink(arg, proc, false, true);
      }
    }
  }

  private settleExactness(): void {
    for (const sprite of this.program.sprites) {
      for (const asset of [...sprite.costumes, ...sprite.sounds]) {
        if (!Number.isNaN(Number(asset.name)) && asset.name.trim() !== '') {
          this.numericNames = true;
        }
      }
    }
    for (const body of this.bodies) {
      this.recordFlows(body);
    }
    for (const sprite of this.program.sprites) {
      for (const variable of sprite.variables) {
        // monitors print text as is but round off numbers
        if (variable.shown) {
          this.holder(variable).fractionSensitive = true;
        }
        if (variable.cloud) {
          this.holder(variable).wholeSensitive = true;
        }
      }
    }

    // sensitivity travels backwards, from where a value lands to where it began
    let moved = true;
    while (moved) {
      moved = false;
      for (const holder of this.holders.values()) {
        for (const source of holder.sources) {
          if (holder.wholeSensitive && !source.wholeSensitive) {
            source.wholeSensitive = true;
            moved = true;
          }
          if (holder.fractionSensitive && !source.fractionSensitive) {
            source.fractionSensitive = true;
            moved = true;
          }
        }
      }
    }

    const allowed = (holder: Holder, text: string): boolean => {
      if (!Analyzer.canonical(text) || holder.wholeSensitive) {
        return false;
      }
      return !(holder.fractionSensitive && text.includes('.'));
    };
    for (const holder of this.holders.values()) {
      for (const constant of holder.constants) {
        if (
          typeof constant.value === 'string' &&
          allowed(holder, constant.value)
        ) {
          constant.value = Number(constant.value);
        }
      }
    }
    for (const sprite of this.program.sprites) {
      for (const variable of sprite.variables) {
        const holder = this.holder(variable);
        if (
          typeof variable.initial === 'string' &&
          allowed(holder, variable.initial)
        ) {
          variable.initial = Number(variable.initial);
        }
      }
      for (const list of sprite.lists) {
        const holder = this.holder(list);
        list.initial = list.initial.map((item) => {
          return typeof item === 'string' && allowed(holder, item)
            ? Number(item)
            : item;
        });
      }
    }
  }

  private static constNumber(expr: Expr): number | null {
    if (expr.kind !== 'const') {
      return null;
    }
    const value = Number(expr.value);
    if (typeof expr.value === 'string' && expr.value.trim() === '') {
      return 0;
    }
    return Number.isNaN(value) ? 0 : value;
  }

  private static sameSource(left: Expr, right: Expr): boolean {
    if (left.kind === 'var' && right.kind === 'var') {
      return left.variable === right.variable;
    }
    return (
      left.kind === 'arg' && right.kind === 'arg' && left.index === right.index
    );
  }

  private static isSmall(expr: Expr): boolean {
    const value = Analyzer.constNumber(expr);
    return value !== null && Math.abs(value) < 1e290;
  }

  private widen(target: { ty: number }, ty: number): void {
    if ((target.ty | ty) !== target.ty) {
      target.ty |= ty;
      this.changed = true;
    }
  }

  private typeOf(expr: Expr, proc: Procedure | null): number {
    for (const child of Ir.exprChildren(expr)) {
      this.typeOf(child, proc);
    }
    expr.ty = this.computeType(expr, proc);
    return expr.ty;
  }

  private computeType(expr: Expr, proc: Procedure | null): number {
    switch (expr.kind) {
      case 'const':
        return Types.ofConst(expr.value);
      case 'var':
        return expr.variable.ty;
      case 'arg':
        return proc ? (proc.argTy[expr.index] ?? 0) : Ty.ZERO;
      case 'list_item':
        // reading past the end hands back empty text
        return expr.list.ty | Ty.STR_NAN;
      case 'list_length':
      case 'list_index_of':
      case 'length':
        return Ty.POS_INT | Ty.ZERO;
      case 'list_contains':
      case 'compare':
      case 'and':
      case 'or':
      case 'not':
      case 'contains':
        return Ty.BOOL;
      case 'list_contents':
      case 'join':
      case 'letter_of':
        return Ty.STR;
      case 'binary': {
        const left = Types.toNumber(expr.left.ty);
        const right = Types.toNumber(expr.right.ty);
        const leftValue = Analyzer.constNumber(expr.left);
        const rightValue = Analyzer.constNumber(expr.right);
        switch (expr.op) {
          case 'add':
            return Types.add(
              left,
              right,
              Analyzer.isSmall(expr.left),
              Analyzer.isSmall(expr.right)
            );
          case 'sub':
            return Types.sub(
              left,
              right,
              Analyzer.isSmall(expr.left),
              Analyzer.isSmall(expr.right)
            );
          case 'mul':
            if (Analyzer.sameSource(expr.left, expr.right)) {
              return Types.square(left);
            }
            return Types.mul(
              left,
              right,
              leftValue !== null && Math.abs(leftValue) <= 1,
              rightValue !== null && Math.abs(rightValue) <= 1
            );
          case 'div':
            return Types.div(
              left,
              right,
              rightValue !== null && Math.abs(rightValue) >= 1
            );
          default:
            return Types.mod(left, right);
        }
      }
      case 'mathop': {
        const operand = Types.toNumber(expr.operand.ty);
        return expr.fn === 'number' ? operand : Types.mathop(expr.fn, operand);
      }
      case 'random': {
        const from = Analyzer.constNumber(expr.from);
        const to = Analyzer.constNumber(expr.to);
        if (
          from !== null &&
          to !== null &&
          Number.isInteger(from) &&
          Number.isInteger(to)
        ) {
          const low = Math.min(from, to);
          const high = Math.max(from, to);
          return (
            (high > 0 ? Ty.POS_INT : 0) |
            (low < 0 ? Ty.NEG_INT : 0) |
            (low <= 0 && high >= 0 ? Ty.ZERO : 0)
          );
        }
        const both = Types.toNumber(expr.from.ty) | Types.toNumber(expr.to.ty);
        return both & Ty.INF ? Ty.NUM : Ty.REAL;
      }
      case 'call':
        return expr.proc.returns ? expr.proc.returnTy : Ty.STR_NAN;
      case 'runtime':
        switch (expr.spec.result) {
          case 'n':
            return expr.spec.resultTy ?? Ty.NUM;
          case 's':
            return Ty.STR;
          case 'b':
            return Ty.BOOL;
          default:
            return Ty.ANY;
        }
      default:
        return Ty.ANY;
    }
  }

  static alwaysReturns(body: Stmt[]): boolean {
    const last = body[body.length - 1];
    if (!last) {
      return false;
    }
    if (last.kind === 'return') {
      return true;
    }
    if (last.kind === 'if') {
      return (
        Analyzer.alwaysReturns(last.then) &&
        Analyzer.alwaysReturns(last.otherwise)
      );
    }
    return last.kind === 'forever';
  }

  private typeStmts(stmts: Stmt[], proc: Procedure | null): void {
    for (const stmt of stmts) {
      for (const expr of Ir.stmtExprs(stmt)) {
        this.typeOf(expr, proc);
      }
      switch (stmt.kind) {
        case 'set_var':
          this.widen(stmt.variable, stmt.value.ty);
          break;
        case 'change_var': {
          const current = Types.toNumber(stmt.variable.ty);
          const delta = Types.toNumber(stmt.value.ty);
          this.widen(
            stmt.variable,
            Types.add(current, delta, false, Analyzer.isSmall(stmt.value))
          );
          break;
        }
        case 'for_each':
          this.widen(stmt.variable, Ty.POS_INT);
          break;
        case 'list_add':
        case 'list_insert':
        case 'list_replace':
          this.widen(stmt.list, stmt.item.ty);
          break;
        case 'return':
          if (proc) {
            const before = proc.returnTy;
            proc.returnTy |= stmt.value.ty;
            this.changed = this.changed || before !== proc.returnTy;
          }
          break;
        default:
          break;
      }
      const calls: Array<{ proc: Procedure; args: Expr[] }> =
        stmt.kind === 'call' ? [stmt] : [];
      for (const expr of Ir.stmtExprs(stmt)) {
        Analyzer.eachExpr(expr, (inner) => {
          if (inner.kind === 'call') {
            calls.push(inner);
          }
        });
      }
      for (const site of calls) {
        site.args.forEach((arg, index) => {
          const before = site.proc.argTy[index] ?? 0;
          site.proc.argTy[index] = before | arg.ty;
          this.changed = this.changed || before !== site.proc.argTy[index];
        });
      }
      for (const body of Ir.stmtBodies(stmt)) {
        this.typeStmts(body, proc);
      }
    }
  }

  private inferTypes(): void {
    const sliders = new Set<Variable>();
    for (const monitor of this.program.monitors) {
      if (monitor.kind === 'variable' && monitor.mode === 2) {
        sliders.add(
          this.program.sprites[monitor.sprite].variables[monitor.index]
        );
      }
    }
    for (const sprite of this.program.sprites) {
      for (const variable of sprite.variables) {
        variable.ty = Types.ofConst(variable.initial);
        // sliders and cloud servers scribble numbers in from outside
        if (sliders.has(variable)) {
          variable.ty |= Ty.REAL;
        }
        if (variable.cloud) {
          variable.ty = Ty.ANY;
        }
      }
      for (const list of sprite.lists) {
        list.ty = 0;
        for (const item of list.initial) {
          list.ty |= Types.ofConst(item);
        }
      }
      for (const proc of sprite.procedures) {
        proc.argTy = proc.argNames.map(() => 0);
        // falling off the end or stopping early reports empty text
        let stops = false;
        Analyzer.eachStmt(proc.body, (stmt) => {
          stops = stops || stmt.kind === 'stop_script';
        });
        proc.returnTy =
          Analyzer.alwaysReturns(proc.body) && !stops ? 0 : Ty.STR_NAN;
      }
    }

    do {
      this.changed = false;
      for (const body of this.bodies) {
        this.typeStmts(body.stmts, body.proc);
        if (body.predicate) {
          this.typeOf(body.predicate, body.proc);
        }
      }
    } while (this.changed);
  }

  // summaries: who touches what, and who might hand over the cpu
  static exprStorage(expr: Expr): Storage | null {
    switch (expr.kind) {
      case 'var':
        return expr.variable;
      case 'list_item':
      case 'list_length':
      case 'list_contains':
      case 'list_index_of':
      case 'list_contents':
        return expr.list;
      default:
        return null;
    }
  }

  static stmtWrites(stmt: Stmt): Storage | null {
    switch (stmt.kind) {
      case 'set_var':
      case 'change_var':
      case 'for_each':
        return stmt.variable;
      case 'list_add':
      case 'list_delete':
      case 'list_delete_all':
      case 'list_insert':
      case 'list_replace':
        return stmt.list;
      default:
        return null;
    }
  }

  private summarize(): void {
    const variants: ProcVariant[] = [];
    for (const sprite of this.program.sprites) {
      for (const proc of sprite.procedures) {
        for (const variant of proc.variants) {
          if (variant.used) {
            variants.push(variant);
          }
        }
      }
    }

    for (const variant of variants) {
      let size = 0;
      Analyzer.eachStmt(variant.proc.body, (stmt) => {
        size++;
        const written = Analyzer.stmtWrites(stmt);
        if (written) {
          variant.writes.add(written);
          if (stmt.kind === 'change_var') {
            variant.reads.add(written);
          }
        }
        if (Ir.isLoop(stmt) || stmt.kind === 'wait_until') {
          variant.mayYield = true;
        }
        if (stmt.kind === 'runtime' && stmt.spec.yields) {
          variant.mayYield = true;
        }
        for (const expr of Ir.stmtExprs(stmt)) {
          Analyzer.eachExpr(expr, (inner) => {
            size++;
            const read = Analyzer.exprStorage(inner);
            if (read) {
              variant.reads.add(read);
            }
          });
        }
      });
      variant.size = size;
    }

    // spread everything through the call graph until it settles
    let moved = true;
    while (moved) {
      moved = false;
      for (const variant of variants) {
        for (const callee of variant.callees) {
          if (callee.mayYield && !variant.mayYield) {
            variant.mayYield = true;
            moved = true;
          }
          for (const storage of callee.reads) {
            if (!variant.reads.has(storage)) {
              variant.reads.add(storage);
              moved = true;
            }
          }
          for (const storage of callee.writes) {
            if (!variant.writes.has(storage)) {
              variant.writes.add(storage);
              moved = true;
            }
          }
        }
      }
    }

    for (const variant of variants) {
      variant.recursive = Analyzer.reaches(variant, variant);
      if (variant.recursive && !variant.warp) {
        // plain recursion takes a breather on every call
        variant.mayYield = true;
      }
    }
    moved = true;
    while (moved) {
      moved = false;
      for (const variant of variants) {
        for (const callee of variant.callees) {
          if (callee.mayYield && !variant.mayYield) {
            variant.mayYield = true;
            moved = true;
          }
        }
      }
    }
  }

  private static reaches(from: ProcVariant, goal: ProcVariant): boolean {
    const seen = new Set<ProcVariant>();
    const pending = [...from.callees];
    while (pending.length > 0) {
      const variant = pending.pop() as ProcVariant;
      if (variant === goal) {
        return true;
      }
      if (!seen.has(variant)) {
        seen.add(variant);
        pending.push(...variant.callees);
      }
    }
    return false;
  }
}
