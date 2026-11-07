export interface ImageSize {
  width: number;
  height: number;
}

export class ImageProbe {
  static size(data: Uint8Array): ImageSize | null {
    return (
      ImageProbe.png(data) ??
      ImageProbe.gif(data) ??
      ImageProbe.bmp(data) ??
      ImageProbe.jpeg(data)
    );
  }

  private static png(data: Uint8Array): ImageSize | null {
    if (
      data.length < 24 ||
      data[0] !== 0x89 ||
      data[1] !== 0x50 ||
      data[2] !== 0x4e ||
      data[3] !== 0x47
    ) {
      return null;
    }
    const view = new DataView(data.buffer, data.byteOffset, data.byteLength);
    return {
      width: view.getUint32(16),
      height: view.getUint32(20)
    };
  }

  private static gif(data: Uint8Array): ImageSize | null {
    if (
      data.length < 10 ||
      data[0] !== 0x47 ||
      data[1] !== 0x49 ||
      data[2] !== 0x46
    ) {
      return null;
    }
    return {
      width: data[6] | (data[7] << 8),
      height: data[8] | (data[9] << 8)
    };
  }

  private static bmp(data: Uint8Array): ImageSize | null {
    if (data.length < 26 || data[0] !== 0x42 || data[1] !== 0x4d) {
      return null;
    }
    const view = new DataView(data.buffer, data.byteOffset, data.byteLength);
    return {
      width: Math.abs(view.getInt32(18, true)),
      height: Math.abs(view.getInt32(22, true))
    };
  }

  // jpeg hides its size in a start of frame marker somewhere down the file
  private static jpeg(data: Uint8Array): ImageSize | null {
    if (data.length < 4 || data[0] !== 0xff || data[1] !== 0xd8) {
      return null;
    }
    let offset = 2;
    while (offset + 9 < data.length) {
      if (data[offset] !== 0xff) {
        offset++;
        continue;
      }
      const marker = data[offset + 1];
      const isFrame =
        marker >= 0xc0 &&
        marker <= 0xcf &&
        marker !== 0xc4 &&
        marker !== 0xc8 &&
        marker !== 0xcc;
      if (isFrame) {
        return {
          height: (data[offset + 5] << 8) | data[offset + 6],
          width: (data[offset + 7] << 8) | data[offset + 8]
        };
      }
      if (marker === 0xff || (marker >= 0xd0 && marker <= 0xd9)) {
        offset += 2;
        continue;
      }
      offset += 2 + ((data[offset + 2] << 8) | data[offset + 3]);
    }
    return null;
  }
}
