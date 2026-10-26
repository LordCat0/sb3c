export type Sb3Primitive = [number, ...Array<string | number>];
export type Sb3InputValue = string | Sb3Primitive | null;
export type Sb3Input = [number, Sb3InputValue, Sb3InputValue?];
export type Sb3Field = [string | number | null, (string | null)?];

export interface Sb3Mutation {
  tagName?: string;
  proccode?: string;
  argumentids?: string;
  argumentnames?: string;
  argumentdefaults?: string;
  warp?: string | boolean;
  hasnext?: string | boolean;
  [key: string]: unknown;
}

export interface Sb3Block {
  opcode: string;
  next: string | null;
  parent: string | null;
  inputs: Record<string, Sb3Input>;
  fields: Record<string, Sb3Field>;
  shadow: boolean;
  topLevel: boolean;
  mutation?: Sb3Mutation;
}

export interface Sb3Costume {
  name: string;
  assetId: string;
  md5ext?: string;
  dataFormat: string;
  bitmapResolution?: number;
  rotationCenterX?: number;
  rotationCenterY?: number;
}

export interface Sb3Sound {
  name: string;
  assetId: string;
  md5ext?: string;
  dataFormat: string;
  rate?: number;
  sampleCount?: number;
}

export type Sb3Scalar = string | number | boolean;

export interface Sb3Target {
  isStage: boolean;
  name: string;
  variables: Record<string, [string, Sb3Scalar, boolean?]>;
  lists: Record<string, [string, Sb3Scalar[]]>;
  broadcasts: Record<string, string>;
  blocks: Record<string, Sb3Block | Sb3Primitive>;
  comments?: Record<string, { text: string }>;
  currentCostume: number;
  costumes: Sb3Costume[];
  sounds: Sb3Sound[];
  volume?: number;
  layerOrder?: number;
  tempo?: number;
  videoTransparency?: number;
  videoState?: string;
  textToSpeechLanguage?: string | null;
  visible?: boolean;
  x?: number;
  y?: number;
  size?: number;
  direction?: number;
  draggable?: boolean;
  rotationStyle?: string;
}

export interface Sb3Monitor {
  id: string;
  mode: string;
  opcode: string;
  params: Record<string, string>;
  spriteName: string | null;
  value: unknown;
  width?: number;
  height?: number;
  x?: number;
  y?: number;
  visible: boolean;
  sliderMin?: number;
  sliderMax?: number;
  isDiscrete?: boolean;
}

export interface Sb3Project {
  targets: Sb3Target[];
  monitors?: Sb3Monitor[];
  extensions?: string[];
  meta?: Record<string, unknown>;
}
