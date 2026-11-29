# Blacklight: Retribution (BLRevive) on Apple Silicon

A native Apple Silicon port of the 32-bit Windows release of Blacklight: Retribution, made by **static
recompilation** with [Recomp-Framework](https://github.com/NightSightProductions/Recomp-Framework)'s `win32` target.
The game's original program, and the DLLs it ships (PhysX, Ogg Vorbis, OpenSSL), are translated to C on your Mac,
compiled natively, and linked against a runtime that stands in for Windows. Direct3D 9 runs straight on Metal.
It connects to the community [BLRevive](https://blrevive.gitlab.io/wiki/) (ZCure) servers.

**This repository contains no game code and no game data.** You need your own copy of the game, and the translation
happens on your machine from that copy. This is an unofficial fan project, not affiliated with or endorsed by the
game's developers or publishers, or by the BLRevive project. **I cannot guarantee there is no malware or broken code.
Use at your own risk.**

## What you need
- An Apple Silicon Mac.
- Blacklight: Retribution installed through Steam (see *Supported game version*), set up for BLRevive.
- The Steam client running and logged in whenever you play: the game logs in to BLRevive with a Steam ticket, and
  without Steam it says there is no internet connection.
- Apple's command line tools: `xcode-select --install`
- Python 3 with Capstone for the translator: `python3 -m venv ~/recomp-venv && ~/recomp-venv/bin/pip install capstone==5.0.6`
  (the Makefile uses `~/recomp-venv`; `make PYTHON=...` picks another).
- Recomp-Framework, checked out next to this folder.

## Build it
    git clone https://github.com/NightSightProductions/Recomp-Framework.git
    git clone https://github.com/bmbowdish/blacklight-retribution-recomp.git
    cd blacklight-retribution-recomp
    GAME="$HOME/Library/Application Support/Steam/steamapps/common/blacklightretribution/Binaries/Win32"
    ln -s "$GAME/FoxGame-win32-Shipping.exe" orig.exe
    make gen MODULE_DIR="$GAME"     # translates the game and its DLLs (several minutes)
    make boot                       # builds build/BLRevive

Until the Metal renderer is merged into Recomp-Framework's main branch, check out its `blr-win32` branch from
[bmbowdish/Recomp-Framework](https://github.com/bmbowdish/Recomp-Framework).

The program you build contains code translated from the game. It is for your own use: **please do not redistribute it.**

## Run it
    BLR_DIR="$GAME" ./build/BLRevive

`BLR_DIR` is the game's `Binaries/Win32` folder (the default is the maintainer's Steam library). Settings and saves go to
`~/Library/Application Support/BLRevive`; the log goes there too when the game is started from Finder.

- **Fullscreen and resolution** come from the game's own video settings.
- **Cmd+Shift+H** shows or hides Apple's Metal performance HUD (frame rate, GPU time).
- Only one copy runs at a time.

### Optional switches
Set these as environment variables when starting the game from Terminal.

| Switch | What it does |
|---|---|
| `RT_METAL_FRAMES=1..3` | Frames the CPU may queue ahead of the GPU (default 2). |
| `RT_D3DM_OCCLUSION=0` | Turns off occlusion culling, which is on by default (more GPU work; lens flares show through walls). |
| `RT_D3DM_NOVSYNC=1` | Presents without waiting for the display. |
| `RT_FRAME_LOG=ms` | Logs frames slower than that, plus a frame-rate line every 5 seconds. |
| `RT_TRACE_KEYS=1` | Logs keyboard and mouse input, mouse capture and focus changes. |
| `BLR_EXTRA_ARGS="..."` | More command-line switches for the game (e.g. `-windowed -ResX=1280 -ResY=720`). |

The framework's README lists the renderer's other settings.

## Supported game version
The port fits **one exact build** of the game: the Steam release's `Binaries/Win32/FoxGame-win32-Shipping.exe`,
25,544,816 bytes, SHA-256 `0f4a732484f566d928c580afdae6ef01c002198dd7158cb6de29b9a4960064c7`. The addresses in
`src/game.c` are positions inside that file. To check yours:

    shasum -a 256 "$GAME/FoxGame-win32-Shipping.exe"

## License
MIT, for the files in this repository (see `LICENSE`). The game and its data belong to their owners.
