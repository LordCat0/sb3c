# sb3c

sb3c is a neat CLI tool that compiles Scratch projects directly to machine code.
<br />
sb3c does not use an interpreter or a JIT, rather it converts your projects to C code that then gets compiled by whatever C compiler you have installed. 

## Prerequisites (What you must have installed)
- [NodeJS](https://nodejs.org/en/download) to install and use this tool.
- A C compiler, such as [GCC](https://gcc.gnu.org/) or [Clang](https://clang.llvm.org/).
- [Emscripten](https://emscripten.org/), if you want to compile to the web.

## Installation
Run `npm install @lordcat/sb3c --global`

## Usage
Once sb3c (and prerequisites) are installed:
```
usage: sb3c <project.sb3> [options]

options:
  -o, --output=<file>   where to put the result, the extension picks what you get:
                          .exe or none  an executable
                          .html         one web page with everything inside
                          .zip          a web page with its assets in a folder (recommended)
                          .wasm         a wasm file and the script that runs it
                          .c            just the generated C, nothing gets compiled
                        the last three need Emscripten
  -O, --optimize=<level>
                        optimization level: 0, 1, 2, 3, s or g (default 2)
  --emit-c=<file>       also save the generated C
  --cc=<compiler>       C compiler to use (default: gcc, clang or cc,
                        or emcc for web builds)
  --cflag=<flag>        extra flag for the C compiler, can be repeated
  --fps=<n>             frames per second (default 30)
  --turbo               start in turbo mode
  --no-fencing          let sprites leave the stage
  --no-limits           lift the clone, list and size limits
  --max-clones=<n>      clone limit (default 300)
  --stage=<w>x<h>       stage size (default 480x360)
  --username=<name>     value of the username block
  -g                    keep debug info
  -v, --verbose         print the compiler commands
  -h, --help            show this message
  --version             show the version
```

## Q&A
Q: Does it support custom extensions?
<br />
A: Not *yet*, but there are plans to support it in the near future.
<hr />
Q: Which mods does it support?
<br />
A: As of right now, sb3c only supports projects that work in Scratch.
<hr />
Q: Which devices can compiled projects run on?
<br />
A: Whichever operating system you compiled it on, meaning a project compiled on Linux can only run on Linux.
<hr />
Q: How does its speed compare to other mods?
<br />
A: As of December 24th 2026, sb3c scores the highest on Mistium's Scratch benchmarking (See image below).
<br />
<a href="https://scratchbench.mistium.com/">
  <img src="https://i.postimg.cc/QNcnB2Xt/image.png" width="300">
</a>
<br />
Site shown: https://scratchbench.mistium.com/