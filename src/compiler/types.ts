export const Ty = {
  POS_INT: 1,
  POS_FRAC: 2,
  NEG_INT: 4,
  NEG_FRAC: 8,
  ZERO: 16,
  NEG_ZERO: 32,
  POS_INF: 64,
  NEG_INF: 128,
  NAN: 256,
  BOOL: 512,
  STR_NUM: 1024,
  STR_NAN: 2048,

  NONE: 0,
  POS: 1 | 2 | 64,
  NEG: 4 | 8 | 128,
  POS_REAL: 1 | 2,
  NEG_REAL: 4 | 8,
  ANY_ZERO: 16 | 32,
  INF: 64 | 128,
  FRAC: 2 | 8,
  INT: 1 | 4 | 16 | 32,
  REAL: 1 | 2 | 4 | 8 | 16 | 32,
  NUM_NO_NAN: 255,
  NUM: 511,
  STR: 1024 | 2048,
  ANY: 4095
} as const;

export class Types {
  static isNum(ty: number): boolean {
    return ty !== 0 && (ty & ~Ty.NUM) === 0;
  }

  // a number that can never be NaN, the best kind
  static isCleanNum(ty: number): boolean {
    return ty !== 0 && (ty & ~Ty.NUM_NO_NAN) === 0;
  }

  static isStr(ty: number): boolean {
    return ty !== 0 && (ty & ~Ty.STR) === 0;
  }

  static isBool(ty: number): boolean {
    return ty === Ty.BOOL;
  }

  static isInt(ty: number): boolean {
    return ty !== 0 && (ty & ~Ty.INT) === 0;
  }

  static ofNumber(value: number): number {
    if (Number.isNaN(value)) {
      return Ty.NAN;
    }
    if (value === Infinity) {
      return Ty.POS_INF;
    }
    if (value === -Infinity) {
      return Ty.NEG_INF;
    }
    if (value === 0) {
      return Object.is(value, -0) ? Ty.NEG_ZERO : Ty.ZERO;
    }
    if (Number.isInteger(value)) {
      return value > 0 ? Ty.POS_INT : Ty.NEG_INT;
    }
    return value > 0 ? Ty.POS_FRAC : Ty.NEG_FRAC;
  }

  static ofString(value: string): number {
    if (Number.isNaN(Number(value))) {
      return Ty.STR_NAN;
    }
    // blank text never counts as a number, unless a tab sneaks in (a scratch website quirk)
    if (value.trim() === '' && !value.includes('\t')) {
      return Ty.STR_NAN;
    }
    return Ty.STR_NUM;
  }

  static ofConst(value: string | number | boolean): number {
    if (typeof value === 'number') {
      return Types.ofNumber(value);
    }
    if (typeof value === 'boolean') {
      return Ty.BOOL;
    }
    return Types.ofString(value);
  }

  // the type you get after scratch casts something to a number
  static toNumber(ty: number): number {
    let out = ty & Ty.NUM_NO_NAN;
    if (ty & Ty.NAN) {
      out |= Ty.ZERO;
    }
    if (ty & Ty.BOOL) {
      out |= Ty.ZERO | Ty.POS_INT;
    }
    if (ty & Ty.STR_NUM) {
      out |= Ty.NUM_NO_NAN;
    }
    if (ty & Ty.STR_NAN) {
      out |= Ty.ZERO;
    }
    return out;
  }

  static negate(ty: number): number {
    let out = ty & Ty.NAN;
    if (ty & Ty.POS_INT) {
      out |= Ty.NEG_INT;
    }
    if (ty & Ty.POS_FRAC) {
      out |= Ty.NEG_FRAC;
    }
    if (ty & Ty.NEG_INT) {
      out |= Ty.POS_INT;
    }
    if (ty & Ty.NEG_FRAC) {
      out |= Ty.POS_FRAC;
    }
    if (ty & Ty.ZERO) {
      out |= Ty.NEG_ZERO;
    }
    if (ty & Ty.NEG_ZERO) {
      out |= Ty.ZERO;
    }
    if (ty & Ty.POS_INF) {
      out |= Ty.NEG_INF;
    }
    if (ty & Ty.NEG_INF) {
      out |= Ty.POS_INF;
    }
    return out;
  }

  // small means a literal too tiny to ever push a sum over the edge into infinity
  static add(
    left: number,
    right: number,
    leftSmall: boolean,
    rightSmall: boolean
  ): number {
    let out = 0;
    if (
      (left & Ty.POS_INF && right & Ty.NEG_INF) ||
      (left & Ty.NEG_INF && right & Ty.POS_INF)
    ) {
      out |= Ty.NAN;
    }
    const frac = ((left | right) & Ty.FRAC) !== 0;
    const overflow = !leftSmall && !rightSmall;
    if ((left | right) & Ty.POS) {
      out |= Ty.POS_INT;
      if (frac) {
        out |= Ty.POS_FRAC;
      }
      if (
        (left | right) & Ty.POS_INF ||
        (overflow && left & Ty.POS_REAL && right & Ty.POS_REAL)
      ) {
        out |= Ty.POS_INF;
      }
    }
    if ((left | right) & Ty.NEG) {
      out |= Ty.NEG_INT;
      if (frac) {
        out |= Ty.NEG_FRAC;
      }
      if (
        (left | right) & Ty.NEG_INF ||
        (overflow && left & Ty.NEG_REAL && right & Ty.NEG_REAL)
      ) {
        out |= Ty.NEG_INF;
      }
    }
    const bothZero = left & Ty.ANY_ZERO && right & Ty.ANY_ZERO;
    const cancels =
      (left & Ty.POS && right & Ty.NEG) || (left & Ty.NEG && right & Ty.POS);
    if (bothZero || cancels) {
      out |= Ty.ZERO;
    }
    if (left & Ty.NEG_ZERO && right & Ty.NEG_ZERO) {
      out |= Ty.NEG_ZERO;
    }
    // adding zero to something leaves that something alone
    if (left & Ty.ANY_ZERO) {
      out |= right & (Ty.POS | Ty.NEG);
    }
    if (right & Ty.ANY_ZERO) {
      out |= left & (Ty.POS | Ty.NEG);
    }
    return out;
  }

  static sub(
    left: number,
    right: number,
    leftSmall: boolean,
    rightSmall: boolean
  ): number {
    return Types.add(left, Types.negate(right), leftSmall, rightSmall);
  }

  // shrinks means a literal between -1 and 1, multiplying by it can never overflow
  static mul(
    left: number,
    right: number,
    leftShrinks: boolean,
    rightShrinks: boolean
  ): number {
    let out = 0;
    if (
      (left & Ty.INF && right & Ty.ANY_ZERO) ||
      (left & Ty.ANY_ZERO && right & Ty.INF)
    ) {
      out |= Ty.NAN;
    }
    const frac = ((left | right) & Ty.FRAC) !== 0;
    const anyInf = ((left | right) & Ty.INF) !== 0;
    const overflow = anyInf || (!leftShrinks && !rightShrinks);
    const pos =
      (left & Ty.POS && right & Ty.POS) || (left & Ty.NEG && right & Ty.NEG);
    const neg =
      (left & Ty.POS && right & Ty.NEG) || (left & Ty.NEG && right & Ty.POS);
    if (pos) {
      out |= Ty.POS_INT;
      if (frac) {
        // two tiny fractions can underflow all the way to zero
        out |= Ty.POS_FRAC | Ty.ZERO;
      }
      if (overflow) {
        out |= Ty.POS_INF;
      }
    }
    if (neg) {
      out |= Ty.NEG_INT;
      if (frac) {
        out |= Ty.NEG_FRAC | Ty.NEG_ZERO;
      }
      if (overflow) {
        out |= Ty.NEG_INF;
      }
    }
    if ((left | right) & Ty.ANY_ZERO) {
      out |= Ty.ZERO;
      if ((left | right) & (Ty.NEG | Ty.NEG_ZERO)) {
        out |= Ty.NEG_ZERO;
      }
    }
    return out;
  }

  // a number times itself can never be negative or NaN
  static square(ty: number): number {
    let out = 0;
    if (ty & (Ty.POS_INT | Ty.NEG_INT)) {
      out |= Ty.POS_INT | Ty.POS_INF;
    }
    if (ty & Ty.FRAC) {
      out |= Ty.POS_FRAC | Ty.POS_INT | Ty.ZERO | Ty.POS_INF;
    }
    if (ty & Ty.ANY_ZERO) {
      out |= Ty.ZERO;
    }
    if (ty & Ty.INF) {
      out |= Ty.POS_INF;
    }
    return out;
  }

  // safeDivisor means a literal divisor with a magnitude of at least 1
  static div(left: number, right: number, safeDivisor: boolean): number {
    let out = 0;
    if (
      (left & Ty.ANY_ZERO && right & Ty.ANY_ZERO) ||
      (left & Ty.INF && right & Ty.INF)
    ) {
      out |= Ty.NAN;
    }
    const leftPos = (left & (Ty.POS | Ty.ZERO)) !== 0;
    const leftNeg = (left & (Ty.NEG | Ty.NEG_ZERO)) !== 0;
    const rightPos = (right & (Ty.POS | Ty.ZERO)) !== 0;
    const rightNeg = (right & (Ty.NEG | Ty.NEG_ZERO)) !== 0;
    const pos = (leftPos && rightPos) || (leftNeg && rightNeg);
    const neg = (leftPos && rightNeg) || (leftNeg && rightPos);
    const mayBlowUp = !safeDivisor || (left & Ty.INF) !== 0;
    if (pos) {
      out |= Ty.ZERO;
      if (left & (Ty.POS | Ty.NEG)) {
        out |= Ty.POS_INT | Ty.POS_FRAC;
        if (mayBlowUp) {
          out |= Ty.POS_INF;
        }
      }
    }
    if (neg) {
      out |= Ty.NEG_ZERO;
      if (left & (Ty.POS | Ty.NEG)) {
        out |= Ty.NEG_INT | Ty.NEG_FRAC;
        if (mayBlowUp) {
          out |= Ty.NEG_INF;
        }
      }
    }
    return out;
  }

  static mod(left: number, right: number): number {
    let out = Ty.ZERO | Ty.NEG_ZERO;
    if (right & Ty.ANY_ZERO || left & Ty.INF) {
      out |= Ty.NAN;
    }
    const frac = ((left | right) & Ty.FRAC) !== 0;
    if ((left | right) & Ty.POS) {
      out |= Ty.POS_INT;
      if (frac) {
        out |= Ty.POS_FRAC;
      }
    }
    if ((left | right) & Ty.NEG) {
      out |= Ty.NEG_INT;
      if (frac) {
        out |= Ty.NEG_FRAC;
      }
    }
    return out;
  }

  static mathop(fn: string, ty: number): number {
    switch (fn) {
      case 'abs': {
        let out = ty & (Ty.POS | Ty.ZERO);
        if (ty & Ty.NEG_INT) {
          out |= Ty.POS_INT;
        }
        if (ty & Ty.NEG_FRAC) {
          out |= Ty.POS_FRAC;
        }
        if (ty & Ty.NEG_INF) {
          out |= Ty.POS_INF;
        }
        if (ty & Ty.NEG_ZERO) {
          out |= Ty.ZERO;
        }
        return out;
      }
      case 'floor': {
        let out = ty & (Ty.INT | Ty.INF);
        if (ty & Ty.POS_FRAC) {
          out |= Ty.POS_INT | Ty.ZERO;
        }
        if (ty & Ty.NEG_FRAC) {
          out |= Ty.NEG_INT;
        }
        return out;
      }
      case 'ceiling': {
        let out = ty & (Ty.INT | Ty.INF);
        if (ty & Ty.POS_FRAC) {
          out |= Ty.POS_INT;
        }
        if (ty & Ty.NEG_FRAC) {
          out |= Ty.NEG_INT | Ty.NEG_ZERO;
        }
        return out;
      }
      case 'round': {
        let out = ty & (Ty.INT | Ty.INF);
        if (ty & Ty.POS_FRAC) {
          out |= Ty.POS_INT | Ty.ZERO;
        }
        if (ty & Ty.NEG_FRAC) {
          out |= Ty.NEG_INT | Ty.NEG_ZERO;
        }
        return out;
      }
      case 'sqrt': {
        let out = ty & (Ty.ANY_ZERO | Ty.POS_INF);
        if (ty & Ty.POS_REAL) {
          out |= Ty.POS_INT | Ty.POS_FRAC;
        }
        if (ty & Ty.NEG) {
          out |= Ty.NAN;
        }
        return out;
      }
      case 'sin':
      case 'cos':
        return Ty.REAL | (ty & Ty.INF ? Ty.NAN : 0);
      case 'tan':
        return Ty.NUM_NO_NAN | (ty & Ty.INF ? Ty.NAN : 0);
      case 'asin':
      case 'acos':
        return Ty.REAL | (ty & (Ty.POS | Ty.NEG) ? Ty.NAN : 0);
      case 'atan':
        return Ty.REAL;
      case 'ln':
      case 'log': {
        let out = 0;
        if (ty & Ty.POS) {
          out |= Ty.REAL;
        }
        if (ty & Ty.POS_INF) {
          out |= Ty.POS_INF;
        }
        if (ty & Ty.ANY_ZERO) {
          out |= Ty.NEG_INF;
        }
        if (ty & Ty.NEG) {
          out |= Ty.NAN;
        }
        return out;
      }
      case 'e ^':
      case '10 ^':
        return Ty.POS_INT | Ty.POS_FRAC | Ty.ZERO | Ty.POS_INF;
      default:
        return Ty.NUM;
    }
  }
}
