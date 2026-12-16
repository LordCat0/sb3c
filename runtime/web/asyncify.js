// temporary functions that keep emcc happy
addToLibrary({
  start_unwind: () => {},
  stop_unwind: () => {},
  start_rewind: () => {},
  stop_rewind: () => {}
});
