# FNaF 1 PSP → Xbox 360 (RGH) — native port bootstrap

**Status: bootstrap only; not a playable port yet.**

This repository is an original Xbox 360 homebrew implementation, not a PSP emulator. It uses the community Xbox 360 SDK [xenosworks/xsdk](https://github.com/xenosworks/xsdk), which targets `.xex` titles for RGH/JTAG consoles.

## Included

- `assets/romfs/`: 248 extracted PNG/WAV/TXT assets from the supplied archive.
- `assets/manifest.json`: sizes and SHA-256 hashes.
- `analysis/PSP_ANALYSIS.md`: inspection of the supplied PBP/ELF.
- `src/main.c`: native XEX bootstrap; initializes video and displays a placeholder frame.
- `.github/workflows/build.yml`: GitHub Actions build pipeline.

## Build

Push to `main` or run **Actions → Build Xbox 360 XEX → Run workflow**. The workflow builds xsdk's PowerPC toolchain, its matching shader compiler, xsdk, then this project. It uploads `fnaf360.xex` as an Actions artifact.

## Next implementation milestones

1. Decode/load PNG assets and WAV audio on Xbox 360.
2. Implement scene renderer and camera-map/UI transitions.
3. Implement door/light/power mechanics and night clock.
4. Implement animatronic state machines, phone calls, endings and save data.
5. Test on actual RGH hardware and fix timing/performance.

The original archive has no editable game source. Its embedded executable is a MIPS PSP ELF, so gameplay must be reimplemented. The current `.xex` is only a build/console smoke-test target.
