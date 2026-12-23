// a sprite variable called "constructor" should not dig up javascript's own one
export function lookupTable<T>(entries: Record<string, T>): Record<string, T> {
  return Object.assign(Object.create(null), entries);
}
