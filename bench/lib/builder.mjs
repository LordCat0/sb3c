import { createHash } from 'node:crypto';
import { zipSync, strToU8 } from 'fflate';

const EMPTY_SVG =
  '<svg version="1.1" xmlns="http://www.w3.org/2000/svg" width="2" height="2"></svg>';

// short helpers so benchmark scripts read almost like blocks
export const B = {
  v: (name) => ({ variable: name }),
  op: (opcode, inputs = {}, fields = {}) => ({ opcode, inputs, fields }),
  add: (a, b) => B.op('operator_add', { NUM1: a, NUM2: b }),
  sub: (a, b) => B.op('operator_subtract', { NUM1: a, NUM2: b }),
  mul: (a, b) => B.op('operator_multiply', { NUM1: a, NUM2: b }),
  div: (a, b) => B.op('operator_divide', { NUM1: a, NUM2: b }),
  mod: (a, b) => B.op('operator_mod', { NUM1: a, NUM2: b }),
  lt: (a, b) => B.op('operator_lt', { OPERAND1: a, OPERAND2: b }),
  gt: (a, b) => B.op('operator_gt', { OPERAND1: a, OPERAND2: b }),
  eq: (a, b) => B.op('operator_equals', { OPERAND1: a, OPERAND2: b }),
  and: (a, b) => B.op('operator_and', { OPERAND1: a, OPERAND2: b }),
  or: (a, b) => B.op('operator_or', { OPERAND1: a, OPERAND2: b }),
  not: (a) => B.op('operator_not', { OPERAND: a }),
  join: (a, b) => B.op('operator_join', { STRING1: a, STRING2: b }),
  letter: (index, text) =>
    B.op('operator_letter_of', { LETTER: index, STRING: text }),
  length: (text) => B.op('operator_length', { STRING: text }),
  round: (a) => B.op('operator_round', { NUM: a }),
  math: (fn, a) => B.op('operator_mathop', { NUM: a }, { OPERATOR: fn }),
  random: (a, b) => B.op('operator_random', { FROM: a, TO: b }),
  item: (list, index) =>
    B.op('data_itemoflist', { INDEX: index }, { LIST: list }),
  lengthOf: (list) => B.op('data_lengthoflist', {}, { LIST: list }),
  days: () => B.op('sensing_dayssince2000'),
  arg: (name) => B.op('argument_reporter_string_number', {}, { VALUE: name }),

  set: (name, value) =>
    B.op('data_setvariableto', { VALUE: value }, { VARIABLE: name }),
  change: (name, value) =>
    B.op('data_changevariableby', { VALUE: value }, { VARIABLE: name }),
  push: (list, value) =>
    B.op('data_addtolist', { ITEM: value }, { LIST: list }),
  replace: (list, index, value) =>
    B.op(
      'data_replaceitemoflist',
      { INDEX: index, ITEM: value },
      { LIST: list }
    ),
  deleteAll: (list) => B.op('data_deletealloflist', {}, { LIST: list }),
  deleteOf: (list, index) =>
    B.op('data_deleteoflist', { INDEX: index }, { LIST: list }),
  say: (text) => B.op('looks_say', { MESSAGE: text }),
  repeat: (times, body) => ({
    ...B.op('control_repeat', { TIMES: times }),
    stacks: { SUBSTACK: body }
  }),
  until: (condition, body) => ({
    ...B.op('control_repeat_until', { CONDITION: condition }),
    stacks: { SUBSTACK: body }
  }),
  forever: (body) => ({
    ...B.op('control_forever'),
    stacks: { SUBSTACK: body }
  }),
  when: (condition, body) => ({
    ...B.op('control_if', { CONDITION: condition }),
    stacks: { SUBSTACK: body }
  }),
  either: (condition, yes, no) => ({
    ...B.op('control_if_else', { CONDITION: condition }),
    stacks: { SUBSTACK: yes, SUBSTACK2: no }
  }),
  wait: (seconds) => B.op('control_wait', { DURATION: seconds }),
  broadcast: (name) => ({ ...B.op('event_broadcast'), broadcast: name }),
  cloneSelf: () =>
    B.op('control_create_clone_of', {
      CLONE_OPTION: B.op(
        'control_create_clone_of_menu',
        {},
        { CLONE_OPTION: '_myself_' }
      )
    }),
  stopAll: () => B.op('control_stop', {}, { STOP_OPTION: 'all' }),
  call: (proccode, args = []) => ({ call: proccode, args })
};

export class ProjectBuilder {
  constructor() {
    this.variables = new Map();
    this.lists = new Map();
    this.broadcasts = new Map();
    this.procedures = new Map();
    this.blocks = {};
    this.nextId = 0;
  }

  id() {
    return `b${this.nextId++}`;
  }

  variable(name, initial = 0) {
    this.variables.set(name, initial);
    return this;
  }

  list(name, items = []) {
    this.lists.set(name, items);
    return this;
  }

  variableField(name) {
    if (!this.variables.has(name)) {
      this.variables.set(name, 0);
    }
    return [name, `var-${name}`];
  }

  listField(name) {
    if (!this.lists.has(name)) {
      this.lists.set(name, []);
    }
    return [name, `list-${name}`];
  }

  // numbers and text become plain inputs, everything else becomes a block
  input(value, parent) {
    if (typeof value === 'number' || typeof value === 'string') {
      return [1, [10, String(value)]];
    }
    if (value.variable !== undefined) {
      return [3, [12, ...this.variableField(value.variable)], [10, '']];
    }
    const id = this.expression(value, parent);
    return value.opcode.endsWith('_menu') ? [1, id] : [3, id, [10, '']];
  }

  fields(node) {
    const fields = {};
    for (const [name, value] of Object.entries(node.fields ?? {})) {
      if (name === 'VARIABLE') {
        fields[name] = this.variableField(value);
      } else if (name === 'LIST') {
        fields[name] = this.listField(value);
      } else {
        fields[name] = [value, null];
      }
    }
    return fields;
  }

  expression(node, parent) {
    const id = this.id();
    const block = {
      opcode: node.opcode,
      next: null,
      parent,
      inputs: {},
      fields: this.fields(node),
      shadow: node.opcode.endsWith('_menu'),
      topLevel: false
    };
    this.blocks[id] = block;
    for (const [name, value] of Object.entries(node.inputs ?? {})) {
      block.inputs[name] = this.input(value, id);
    }
    return id;
  }

  statement(node, parent) {
    const id = this.id();
    if (node.call !== undefined) {
      const procedure = this.procedures.get(node.call);
      const block = {
        opcode: 'procedures_call',
        next: null,
        parent,
        inputs: {},
        fields: {},
        shadow: false,
        topLevel: false,
        mutation: {
          tagName: 'mutation',
          children: [],
          proccode: node.call,
          argumentids: JSON.stringify(procedure.argIds),
          warp: String(procedure.warp)
        }
      };
      this.blocks[id] = block;
      node.args.forEach((arg, index) => {
        block.inputs[procedure.argIds[index]] = this.input(arg, id);
      });
      return id;
    }

    const block = {
      opcode: node.opcode,
      next: null,
      parent,
      inputs: {},
      fields: this.fields(node),
      shadow: false,
      topLevel: false
    };
    this.blocks[id] = block;
    for (const [name, value] of Object.entries(node.inputs ?? {})) {
      block.inputs[name] = this.input(value, id);
    }
    if (node.broadcast !== undefined) {
      const broadcastId = `broadcast-${node.broadcast}`;
      this.broadcasts.set(broadcastId, node.broadcast);
      block.inputs.BROADCAST_INPUT = [1, [11, node.broadcast, broadcastId]];
    }
    for (const [name, body] of Object.entries(node.stacks ?? {})) {
      const first = this.stack(body, id);
      if (first) {
        block.inputs[name] = [2, first];
      }
    }
    return id;
  }

  stack(nodes, parent) {
    let first = null;
    let previous = null;
    for (const node of nodes) {
      const id = this.statement(node, previous ?? parent);
      if (previous) {
        this.blocks[previous].next = id;
      } else {
        first = id;
      }
      previous = id;
    }
    return first;
  }

  hat(opcode, fields, body) {
    const id = this.id();
    this.blocks[id] = {
      opcode,
      next: null,
      parent: null,
      inputs: {},
      fields,
      shadow: false,
      topLevel: true,
      x: 0,
      y: 0
    };
    this.blocks[id].next = this.stack(body, id);
    return this;
  }

  whenFlag(body) {
    return this.hat('event_whenflagclicked', {}, body);
  }

  whenReceived(name, body) {
    const broadcastId = `broadcast-${name}`;
    this.broadcasts.set(broadcastId, name);
    return this.hat(
      'event_whenbroadcastreceived',
      { BROADCAST_OPTION: [name, broadcastId] },
      body
    );
  }

  whenCloned(body) {
    return this.hat('control_start_as_clone', {}, body);
  }

  // proccode looks like "fib %s", one %s per argument
  define(proccode, argNames, warp, body) {
    const argIds = argNames.map((name) => `arg-${proccode}-${name}`);
    this.procedures.set(proccode, { argIds, warp });
    const definition = this.id();
    const prototype = this.id();
    this.blocks[definition] = {
      opcode: 'procedures_definition',
      next: null,
      parent: null,
      inputs: { custom_block: [1, prototype] },
      fields: {},
      shadow: false,
      topLevel: true,
      x: 0,
      y: 0
    };
    const inputs = {};
    argNames.forEach((name, index) => {
      const reporter = this.id();
      this.blocks[reporter] = {
        opcode: 'argument_reporter_string_number',
        next: null,
        parent: prototype,
        inputs: {},
        fields: { VALUE: [name, null] },
        shadow: true,
        topLevel: false
      };
      inputs[argIds[index]] = [1, reporter];
    });
    this.blocks[prototype] = {
      opcode: 'procedures_prototype',
      next: null,
      parent: definition,
      inputs,
      fields: {},
      shadow: true,
      topLevel: false,
      mutation: {
        tagName: 'mutation',
        children: [],
        proccode,
        argumentids: JSON.stringify(argIds),
        argumentnames: JSON.stringify(argNames),
        argumentdefaults: JSON.stringify(argNames.map(() => '')),
        warp: String(warp)
      }
    };
    this.pending = this.pending ?? [];
    this.pending.push({ definition, body });
    return this;
  }

  build() {
    for (const { definition, body } of this.pending ?? []) {
      this.blocks[definition].next = this.stack(body, definition);
    }
    const assetId = createHash('md5').update(EMPTY_SVG).digest('hex');
    const costume = {
      name: 'blank',
      dataFormat: 'svg',
      assetId,
      md5ext: `${assetId}.svg`,
      rotationCenterX: 1,
      rotationCenterY: 1
    };
    const variables = {};
    for (const [name, initial] of this.variables) {
      variables[`var-${name}`] = [name, initial];
    }
    const lists = {};
    for (const [name, items] of this.lists) {
      lists[`list-${name}`] = [name, items];
    }
    const project = {
      targets: [
        {
          isStage: true,
          name: 'Stage',
          variables,
          lists,
          broadcasts: Object.fromEntries(this.broadcasts),
          blocks: {},
          comments: {},
          currentCostume: 0,
          costumes: [costume],
          sounds: [],
          volume: 100,
          layerOrder: 0,
          tempo: 60,
          videoTransparency: 50,
          videoState: 'on',
          textToSpeechLanguage: null
        },
        {
          isStage: false,
          name: 'Bench',
          variables: {},
          lists: {},
          broadcasts: {},
          blocks: this.blocks,
          comments: {},
          currentCostume: 0,
          costumes: [costume],
          sounds: [],
          volume: 100,
          layerOrder: 1,
          visible: true,
          x: 0,
          y: 0,
          size: 100,
          direction: 90,
          draggable: false,
          rotationStyle: 'all around'
        }
      ],
      monitors: [],
      extensions: [],
      meta: { semver: '3.0.0', vm: '0.2.0', agent: 'sb3c bench' }
    };
    return zipSync({
      'project.json': strToU8(JSON.stringify(project)),
      [`${assetId}.svg`]: strToU8(EMPTY_SVG)
    });
  }
}
