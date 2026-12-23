import { lookupTable } from '../lookup';
import { blockData } from './blockdata';

export class BlockTable {
  static readonly commands = lookupTable(blockData.commands);
  static readonly reporters = lookupTable(blockData.reporters);
  static readonly effects = lookupTable(blockData.effects);
  static readonly rotationStyles = lookupTable(blockData.rotationStyles);
  static readonly ofProperties = lookupTable(blockData.ofProperties);
  static readonly currentUnits = lookupTable(blockData.currentUnits);
  static readonly ignored = new Set(blockData.ignored);
}
