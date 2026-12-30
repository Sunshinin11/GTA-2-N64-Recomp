# Building, controls and options

## Build a ROM

This repository keeps only source code: there is no prebuilt engine or host tools in `tools/vendor/`, so the engine
is compiled once with libdragon (on Windows, in WSL).

1. Install [libdragon](https://github.com/n64brew/libdragon) (preview branch, the commit in [tools/libdragon.pin](../tools/libdragon.pin)) at `/opt/libdragon` or in `N64_INST`, plus `git`, `patch`, `make`, `python3` and [ffmpeg](https://ffmpeg.org/).
2. Copy the `data` folder of your GTA 2 for PC into `gamedata/`, including `data/movie/intro.bik` if you want the intro movie. See [Game files you need](#game-files-you-need) for the list, and [gamedata/README.md](../gamedata/README.md) for the accepted layouts.
3. Run:
   ```bash
   bash setup_engine.sh        # once: downloads gta2_re at the pinned commit and applies the N64 patch
   python3 tools/ci_links.py   # once, on Linux/WSL: links for the headers included with a different case
   bash build.sh               # compiles the engine and writes output/GTA 2 N64.z64
   ```
4. Your ROM is at `output/GTA 2 N64.z64`.

The first build takes several minutes because it converts the radio stations and the intro; later builds reuse them.

After `bash build.sh engine` (only the code, no game data needed), `build.cmd` and `python3 tools/pack_rom.py` can
also pack ROMs: they take the engine from `build/engine/` and the libdragon tools from `$N64_INST/bin`.

### Game files you need

All of these come from the `data` folder of your GTA 2 for PC install. Copying the whole folder is the simplest way: other files in it are ignored.

| Files | What they are | Needed |
|---|---|---|
| `e.gxt`, `s.gxt` | English and Spanish text | `e.gxt` is required. Without `s.gxt` there is no Spanish |
| `fstyle.sty` | Menu and shared graphics | Yes |
| `bil.gmp` `bil.sty` `bil.scr`, `ste.*`, `wil.*` | The three cities: map, graphics, main script | Yes |
| `bil/`, `ste/`, `wil/` | Mission scripts of each city | Yes |
| `lorne2{e,m,h}.gmp` + `.scr`, `mike1{e,m,h}.gmp` + `.scr`, `mike2{e,m,h}.gmp` + `.scr` | Bonus levels | Yes |
| `nyc.gci` | Car data | Yes |
| `test1.seq` | Level sequence | Yes |
| `attract/` | Demo replays | Yes |
| `keyboard/` | Keyboard layouts | Yes |
| `frontend/` | Menu screens | Yes |
| `audio/bil.*`, `ste.*`, `wil.*`, `fstyle.*` (`.raw` + `.sdt`) | Sound banks | Yes |
| `gtaudio/*.wav` | Radio stations: `1`–`11`, `5a`–`11a` and `101a`, plus the city ambience heard on foot: `12` | Yes, unless built with fewer radios |
| `movie/intro.bik` | **Intro movie (FMV).** Converted at build time; needs [ffmpeg](https://ffmpeg.org/) on `PATH` | Optional: without it, or without ffmpeg, the ROM has no intro |

Run the ROM on a real N64 with an Expansion Pak and a compatible flashcart, or in an accurate emulator such as
[ares](https://ares-emu.net/) with the Expansion Pak enabled.

### Controls

| N64 | In game | In menus |
|---|---|---|
| D-pad | Move / turn | Navigate |
| Analog | Turn only | Navigate |
| A | Accelerate | Confirm |
| B | Reverse. While paused: asks whether to quit the game (then A quits, B goes back) | Back |
| Start | Pause | Confirm |
| Z / L | Attack | |
| R | Brake / jump | |
| C-left | Next weapon | |
| C-up | Enter / exit car. While paused: C-up + C-right + d-pad left together opens the cheat menu | |
| C-right | Next radio station | |
| C-down | Special (horn, etc.) | |

## Compile from source

See [Build a ROM](#build-a-rom). `bash build.sh engine` compiles only the engine, in `build/engine/`;
`bash build.sh clean` cleans.

`bash setup_engine.sh --force` redoes the engine checkout. **Do not edit `src/gta2_re/` for changes you want to
keep**: it is generated. Port changes to the engine live in `assets/patches/gta2_re_n64.patch` (regenerate it with
`git -C src/gta2_re diff`, after `git add -N` of any new file).

### Saves

Saves go to the Controller Pak, in any of the four controllers. The players, the high scores and the options share one note, and each saved game has its
own; the game asks for 12 free pages the first time. Without a pak it says so at power-on and can be played without saving. The ROM header asks for a
Controller Pak in the first controller; in [ares](https://ares-emu.net/), check that it is selected there. Saves from older ROMs, which used the
cartridge SRAM or FlashRAM, are not read by this one.

## Build options

Pass these to `make` or `build.sh`. Most stage options also exist on `tools/pack_rom.py` (see `--help`).

| Option | Meaning |
|---|---|
| `GAME_DATA=/path/to/data` | Where your GTA 2 data is (default `gamedata`) |
| `MAPS="bil ste wil"` | Cities to include (fewer = smaller ROM). `pack_rom.py --maps` |
| `INCLUDE_INTRO=0` | Leave out the intro movie (saves about 9.5 MB). `pack_rom.py --no-intro`, or `--intro-kbps` to change its quality |
| `RADIO_RATE=12000` | Radio sample rate in Hz (`8000` = smaller). `pack_rom.py --radio-rate` |
| `N64_INST=/path` | libdragon install location |
| `OVERSCAN_X=0` `OVERSCAN_Y=0` | Safe-area borders when the Options page's TV MARGIN is off. The default `0` is the full image. TV MARGIN on, for TVs that crop the edges, uses `24` and `16` (`N64_MARGIN_X` / `N64_MARGIN_Y`) |

Compile-time tuning, passed as `EXTRA_CFLAGS="-DNAME=value ..."`. These require compiling from source:

| Define | Default | Meaning |
|---|---|---|
| `N64_CAM_ZOOM_QUALITY_PCT` | `116` | Camera height in quality mode. Higher = closer to the ground and faster |
| `N64_CAM_ZOOM_PERF_PCT` | `126` | Camera height in performance mode |
| `N64_KF_PED_PCT` | `100` | Pedestrians during a kill frenzy, as a percentage of the PC amount. Otherwise chosen on the Options page: pedestrians 35 / 40 / 50%, traffic 40 / 50 / 60% |
| `N64_SKID_MAX` | `120` | Tyre marks alive at the same time. A car spinning on the spot reaches the limit: each mark is a sprite (engine limit: 360) |
| `N64_SKID_PHASE_STEPS` | `15` | How long tyre marks last: game logic steps in each of their 4 phases (`45` = as on PC) |
| `N64_DEBUG_OVERLAY` | `0` | `1` shows FPS, free RAM, the save system, the pedestrian counts, the sound counters and the frame counters (`skip`: frames with no image; `low`: game frames with almost nothing; `long`: gaps of 0.5 s or more) on screen, plus the busiest pieces of code (address and % of the CPU time) and, under `mem`, the code that spends the most time in `memset` and `memcpy`. A fatal error of the engine, or 30 s with no frame, stops on a crash screen that says why |
| `N64_HUD_SCALE` | `1.25f` | Size of the HUD markers: bars, hearts, money, wanted level (`1.0f` = as on PC) |
| `N64_PAGER_SCALE` | `1.5f` | Size of the pagers: mission clock and counter (`1.0f` = as on PC) |
| `N64_HUD_INSET_LEFT` / `_RIGHT` / `_TOP` | `8.0f` / `16.0f` / `6.0f` | Distance of the HUD markers from the screen edges |
| `N64_HUD_SHARP` | `1` | HUD and in-game text use full-resolution textures and whole-pixel positions. `0` = like the world |
| `N64_GAME_320` | `1` | Gameplay at 320x240. `0` = gameplay at 640x240 |
| `N64_MENU_320` | `1` | With `N64_GAME_320=0`: menus at 320x240. `0` = menus at 640x240 too |
| `N64_LIGHTS` | `2` | Initial lighting: `0` off, `1` flat, `2` smooth. The Options menu time of day overrides it |
| `N64_LIGHT_GAIN` | `0.6` | Strength of coloured lights (`1.0` = PC) |
| `N64_AMBIENT_FLOOR` | `100` | Minimum ambient light, 0–255 (`0` = as dark as PC) |
| `N64_CACHE_N` | `352` | Converted-texture cache slots (192 of 1 KB, 64 of 2 KB and 96 of 4 KB) |
| `N64_HEAP_RESERVE_KB` | `128` | RAM the renderer caches must leave free for the engine |
| `N64_LANG_DEFAULT` | `'e'` | Language before any setting is saved: `'e'` English, `'s'` Spanish, `'p'` Brazilian Portuguese |
| `N64_FB_DUMP` | off | Test builds: every N frames, writes the picture to the debug log (ISViewer) |
