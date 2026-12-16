class SbHost {
  static KEYS = {
    ' ': 1,
    ArrowLeft: 2,
    ArrowUp: 3,
    ArrowRight: 4,
    ArrowDown: 5,
    Enter: 6,
    Backspace: 8
  };

  constructor(module) {
    this.module = module;
    this.inPage = typeof document !== 'undefined';
    this.canvas = null;
    this.context = null;
    this.pressed = new Map();
    this.due = 0;
    this.stopped = false;
    module['onAbort'] = (reason) => this.fail(reason);
    if (module['sbAssets'] && this.inPage && location.protocol === 'file:') {
      this.fail(
        'this page has to come from a web server, browsers will not load its files straight off a disk'
      );
    }
  }

  status(text) {
    const element = this.inPage && document.getElementById('status');
    if (element) {
      element.textContent = text;
      element.hidden = text === '';
    }
  }

  fail(error) {
    if (this.stopped) {
      return;
    }
    this.stopped = true;
    const message =
      error instanceof RangeError
        ? 'a script called itself too many times and ran out of stack'
        : String(error);
    console.error(`sb3c: ${message}`);
    this.status(message);
    if (!this.inPage) {
      process.exitCode = 1;
    }
  }

  async boot(address) {
    try {
      await this.loadAssets(address);
      this.module['_sb_web_start']();
      this.status('');
      this.schedule(0);
    } catch (error) {
      this.fail(error);
    }
  }

  // only zip builds keep their assets outside of the wasm
  async loadAssets(address) {
    const load = async (asset) => {
      const response = await fetch(asset.file);
      if (!response.ok) {
        throw new Error(`could not load ${asset.file}`);
      }
      const bytes = new Uint8Array(await response.arrayBuffer());
      if (bytes.length !== asset.size) {
        throw new Error(`${asset.file} is not the size it should be`);
      }
      for (const offset of asset.offsets) {
        HEAPU8.set(bytes, address + offset);
      }
    };
    await Promise.all((this.module['sbAssets'] ?? []).map(load));
  }

  schedule(rest) {
    this.due = performance.now() + rest;
    if (this.inPage) {
      requestAnimationFrame(() => this.tick());
    } else if (rest > 0) {
      setTimeout(() => this.tick(), rest);
    } else {
      setImmediate(() => this.tick());
    }
  }

  tick() {
    if (this.stopped) {
      return;
    }
    const start = performance.now();
    // screens never tick exactly on time
    if (this.inPage && start < this.due - 2) {
      requestAnimationFrame(() => this.tick());
      return;
    }
    try {
      let rest = 0;
      do {
        rest = this.module['_sb_web_frame']();
      } while (rest === 0 && performance.now() - start < 10);
      if (rest >= 0) {
        this.schedule(rest);
      }
    } catch (error) {
      this.fail(error);
    }
  }

  open(width, height, title) {
    this.canvas = document.getElementById('stage');
    if (!this.canvas) {
      this.canvas = document.createElement('canvas');
      document.body.append(this.canvas);
    }
    this.canvas.width = width;
    this.canvas.height = height;
    this.canvas.style.setProperty('--ratio', String(width / height));
    this.canvas.style.touchAction = 'none';
    this.canvas.setAttribute('aria-label', title);
    this.context = this.canvas.getContext('2d', { alpha: false });
    this.listen();
  }

  present(buffer, address, width, height) {
    const pixels = new Uint8ClampedArray(buffer, address, width * height * 4);
    this.context.putImageData(new ImageData(pixels, width, height), 0, 0);
  }

  listen() {
    this.canvas.addEventListener('pointerdown', (event) => {
      if (event.isPrimary && event.button === 0) {
        this.canvas.setPointerCapture(event.pointerId);
        this.pointer(event, 1);
      }
    });
    this.canvas.addEventListener('pointerup', (event) => {
      if (event.isPrimary && event.button === 0) {
        this.pointer(event, -1);
      }
    });
    this.canvas.addEventListener('pointercancel', (event) => {
      if (event.isPrimary) {
        this.pointer(event, -1);
      }
    });
    window.addEventListener('pointermove', (event) => {
      if (event.isPrimary) {
        this.pointer(event, 0);
      }
    });
    window.addEventListener('keydown', (event) => this.keyDown(event));
    window.addEventListener('keyup', (event) => this.keyUp(event));
    window.addEventListener('blur', () => {
      this.pressed.clear();
      this.send('_sb_web_blur');
    });
  }

  send(name, ...values) {
    if (this.stopped) {
      return;
    }
    try {
      this.module[name](...values);
    } catch (error) {
      this.fail(error);
    }
  }

  pointer(event, change) {
    const box = this.canvas.getBoundingClientRect();
    if (box.width === 0 || box.height === 0) {
      return;
    }
    const x = (event.clientX - box.left) / box.width;
    const y = (event.clientY - box.top) / box.height;
    this.send('_sb_web_pointer', x, y, change);
  }

  keyDown(event) {
    const typing =
      event.target instanceof Element &&
      event.target.closest('input, textarea, select, [contenteditable]');
    if (typing || event.ctrlKey || event.metaKey || event.isComposing) {
      return;
    }
    const letter = [...event.key].length === 1 ? event.key.codePointAt(0) : 0;
    const key = SbHost.KEYS[event.key] ?? letter;
    if (!key) {
      return;
    }
    // no scrolling or quick searching while somebody is playing
    event.preventDefault();
    this.pressed.set(event.code, key);
    this.send('_sb_web_key', key, true);
    if (letter) {
      this.send('_sb_web_text', letter);
    }
  }

  keyUp(event) {
    const key = this.pressed.get(event.code);
    if (key) {
      this.pressed.delete(event.code);
      this.send('_sb_web_key', key, false);
    }
  }
}

var sbHost = new SbHost(Module);
