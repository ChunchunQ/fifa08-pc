# FIFA 08 for PC

FIFA 08, the Xbox 360 game, running natively on Windows. The game's own code is statically recompiled with
[ReXGlue](https://github.com/rexglue/rexglue-sdk) and drawn by [ReGPU](third_party/ReGPU) on Direct3D 12.

![A match in FIFA 08 on PC](docs/img/match.jpg)

## Play it

**[Download the ready build and see how to play](https://nobkonline.com/fifa08/how-to-play/)** (Windows 10 / 11).
The same file is under [Releases](https://github.com/ChunchunQ/fifa08-pc/releases).

**You need your own FIFA 08 disc for Xbox 360** (Europe; tested: English, French / German / Italian, Spanish / Dutch / Swedish) and a legal copy made from it. This project contains no game files. Please do
not ask for them here.

The ready build also has online play through [NOBK Online](https://nobkonline.com/fifa08/), the settings panel (F1), Turkish menus and
automatic updates. **This repository is the port without those parts**, so what you build from it runs offline: Kick-Off, Manager Mode,
Be a Pro, tournaments, Challenge Mode, the Lounge and the arena.

## What it does

- Up to 4K and 240 FPS. Game speed stays the same at every frame rate; cutscenes and replays are no longer held at 30 / 40 FPS.
- NVIDIA DLSS, DLAA and DLSS 5 neural rendering, AMD FSR, MSAA and anisotropic filtering.
- PlayStation buttons or your keyboard keys in the game's own menus.
- The first start prepares everything for your graphics card behind a progress screen, so the matches do not stop for it.

In a match, straight from the game at 1080p:

| | |
|---|---|
| ![In a match](docs/img/play_1.jpg) | ![In a match](docs/img/play_2.jpg) |
| ![In a match](docs/img/play_3.jpg) | ![In a match](docs/img/play_4.jpg) |

DLSS 5 off and on, the same frame:

![DLSS 5 off and on](docs/img/dlss5_1.jpg)
![DLSS 5 off and on](docs/img/dlss5_2.jpg)

| | |
|---|---|
| ![Title](docs/img/title.jpg) | ![The arena](docs/img/arena.jpg) |
| ![Stadium](docs/img/stadium.jpg) | ![Goalkeeper](docs/img/replay.jpg) |

## Build it

See [BUILDING.md](BUILDING.md).

| Path | What |
|---|---|
| `src/` | the app and the game fixes (frame rate, goal nets, sound); `src/offline/` paths and settings |
| `config/`, `fifa08_manifest.toml` | ReXGlue codegen configuration |
| `regpu/` | the renderer plugin for this game: boot screen, shader finder, shader fixes, button icons |
| `third_party/ReGPU/` | ReGPU (Direct3D 12) with the changes the port needs |
| `tools/` | build scripts and small helpers for the game's file formats |

Settings are in `fifa08.toml` beside `fifa08.exe`, for example:

```toml
fifa08_render = "auto"           # auto, 720p, 1080p, 1440p, 4k
fifa08_frame_rate = 60           # 30, 60, 120, 144, 165, 180, 240
fifa08_vsync = true
fifa08_button_icons = "auto"     # auto (your keys), xbox, ps, kb
fifa08_msaa = 1                  # 1, 2, 4, 8
fifa08_upscaler = "off"          # off, dlaa, dlss_quality, dlss_balanced, dlss_performance, fsr_native, fsr_quality, ...
fifa08_neural = "off"            # DLSS 5: off, on (fast), full; needs NVIDIA's nvngx_dlssnr.dll beside the exe and an RTX card
```

## Credits and licences

- This port: MIT ([LICENSE](LICENSE)).
- Parts of `src/` (sound, the Xenos renderer's defaults) come from [road07/fifa07-recomp](https://github.com/road07/fifa07-recomp), MIT.
  The XMA decoder in `src/xma_fix` is Xenia's and ReXGlue's, BSD.
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), BSD. ReGPU, MIT. The glue in `regpu/` builds on Glue2GPU, MIT.
- The game links FFmpeg from the ReXGlue SDK, LGPL 2.1. Licence texts: [docs/licenses](docs/licenses).

FIFA 08 is a trademark and copyright of Electronic Arts and its licensors. This project is not affiliated with or endorsed by them.
