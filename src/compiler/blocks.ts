import { blockData } from './blockdata';

export class BlockTable {
  static readonly commands = blockData.commands;
  static readonly reporters = blockData.reporters;
  static readonly effects = blockData.effects;
  static readonly rotationStyles = blockData.rotationStyles;
  static readonly ofProperties = blockData.ofProperties;
  static readonly currentUnits = blockData.currentUnits;
  static readonly ignored = new Set(blockData.ignored);
}
