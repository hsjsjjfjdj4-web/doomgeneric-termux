# doomgeneric-termux

Termux port of `doomgeneric` with software RGB/PPM frame output (`640x400`) and file-based input control (`key.cmd`).

## Files
- `doomgeneric_termux.c` — Platform layer implementing `DG_Init`, `DG_DrawFrame`, `DG_GetKey`, `DG_SleepMs`, and `DG_GetTicksMs`.
- `Makefile.termux` — Build configuration using `clang` without X11/SDL dependencies.
- `ctl.sh` — Helper script to send key commands (`up`, `down`, `left`, `right`, `enter`, `fire`, `use`) and export `frame_latest.ppm`.

## Build & Run (Termux)
```bash
pkg install clang make
make -f Makefile.termux CC=clang
./doomgeneric -iwad /path/to/DOOM1.WAD




Co-authored-by: Gemini <gemini@google.com>
