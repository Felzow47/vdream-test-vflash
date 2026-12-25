# VDream Reborn - V.Smile, V.Smile Baby and V.Flash emulator

<p align="center"><img src="assets/img/logo.png" width="420" alt="VDream Reborn"></p>

[Version française](README.md)

Free emulator and debugger for VTech's educational consoles: **V.Smile** (2004), **V.Smile Baby** (2006) and
**V.Flash / V.Smile Pro** (2006). The goal is to keep this piece of heritage playable, even on a modest PC.
The interface is in **French, English and Spanish**.

It is not made for one game in particular: Disney, Shrek, Bratz, Spider-Man, Scooby-Doo, Dora, SpongeBob… The
games tested on each console are counted in [Status](#status).

**VDream Reborn is a fork of [V.Dream](https://github.com/fodsoft/vdream)**, created by FODSOFT (Néo Foderé
de Frutos). I first wanted to offer these fixes as a pull request, but they are disabled on the original
repository, so the fork now lives its own life.

> [!IMPORTANT]
> **No game or BIOS is included.** You need your own copies.

> [!CAUTION]
> **Disclaimer - AI usage**
>
> Most of the changes in this fork were written **with the help of AI tools**.
>
> The result is still a homemade tool: it may contain bugs, regressions, or debatable choices. **Feedback, issues, and PRs are welcome** - especially if you prefer fixing things by hand rather than via a prompt.

---

## Contents

- [Screenshots](#screenshots)
- [Status](#status)
- [What the fork fixes](#what-the-fork-fixes)
- [Measurements](#measurements)
- [Known limits](#known-limits)
- [Usage](#usage)
- [Building](#building)
- [Project structure](#project-structure)
- [License and credits](#license-and-credits)

---

## Screenshots

### Game list

| List | Covers |
|---|---|
| ![List](assets/captures/library_list_en.png) | ![Covers](assets/captures/library_covers_en.png) |

### In game

| V.Flash | V.Smile | V.Smile Baby |
|---|---|---|
| ![Shrek le Troisième](assets/captures/game_vflash_2.png)<br>*Shrek le Troisième* | ![La Petite Sirène](assets/captures/game_vsmile_3.png)<br>*La Petite Sirène* | ![L'Arche de Noé](assets/captures/game_vsmilebaby_2.png)<br>*L'Arche de Noé* |
| ![Bratz Fashion Pixiez](assets/captures/game_vflash_3.png)<br>*Bratz Fashion Pixiez* | ![Superman](assets/captures/game_vsmile_2.png)<br>*Superman* | ![Un Jour à la Ferme](assets/captures/game_vsmilebaby_3.png)<br>*Un Jour à la Ferme* |
| ![Cars](assets/captures/game_vflash.png)<br>*Cars* | ![Cars](assets/captures/game_vsmile.png)<br>*Cars* | ![Mickey](assets/captures/game_vsmilebaby.png)<br>*Mickey* |

### Loading

<img src="assets/captures/loading_en.png" width="450" alt="Loading screen">

### Controls

| V.Flash | V.Smile | V.Smile Baby |
|---|---|---|
| ![V.Flash](assets/captures/controls_vflash_en.png) | ![V.Smile](assets/captures/controls_vsmile_en.png) | ![V.Smile Baby](assets/captures/controls_vsmilebaby_en.png) |

### About

<img src="assets/captures/about_en.png" width="376" alt="About">

---

## Status

| Console | Tested | Result |
|---|---|---|
| **V.Smile** | 226 game files (all languages), 90 s each, with a real BIOS | ✅ 223 display and answer the controller; the other 3 are incomplete or damaged copies |
| **V.Smile Baby** | 29 game files, 90 s each, with a real BIOS | ✅ all of them run |
| **V.Flash / V.Smile Pro** | 50 games, 2 min each, with a real BIOS, with and without button presses | ✅ all of them start and answer the buttons, no crash |

These are automatic tests: they open each game, press the buttons, and check the picture, the sound and
crashes. **They do not tell whether a game can be finished.**

---

## What the fork fixes

### V.Flash / V.Smile Pro

- **Saturated CPU**: the emulator started one thread per logical core, nearly all of them spinning for nothing.
  The automatic setting now uses 4 at most.
- **Faster 3D**: triangles are computed 4 pixels at a time, and the ARM recompiler is more direct.
- **Menus** were drawn 5 to 6 times per displayed frame, so a short press counted as 2 or 3.
- **Starting a game**: a double click started it twice, and each start unpacked the `.zip` 4 times.
- **In-game loading** is shorter, and no longer endless with a disc speed above 4x.
- **A, B, C and D buttons** of the pad: they did not exist, so some questions could not be answered. They are the
  1, 2, 3 and 4 keys, and can be changed in *Settings › Controls*.
- **Transparent objects**: for example the doors and numbers of the trucks in *Cars*.
- **Fades between two scenes** covered only part of the picture. A pink pattern stayed on the characters of
  *Bratz*, and the white fades of *Défis Sports* were missing.

### V.Smile and V.Smile Baby

- **16 MB cartridges**: *Cars 2*, *Shrek Forever After*, *Toy Story 3* and *Super WHY!* stayed on a black screen.
- **Controller ignored by 29 of the first 89 games tested** (Wall-E, Ratatouille, Up, Mickey…): the pad signalled itself
  only once, sometimes before the game was listening.
- **Freds Zahlen Rallye** no longer crashes at start.
- **23 V.Smile Baby cartridges** were taken for V.Smile games: they now open on the right console.
- **9 good copies added to the list of known games**: they open without a warning.
- **Less work per frame**: faster random number generator and recompiler.

### Sound

- No more breaks when the PC is slightly too slow, and less delay. If the game slows down, the sound slows
  down with it and gets slightly lower.

### Interface

- **Game list**: the window no longer freezes when a folder of large `.zip` files is refreshed.
- **Loading screen**: the cover, the title and a spinning ring show as soon as a game is started, until its first
  picture, instead of a black window.
- **Automatic covers** for V.Smile and V.Flash, downloaded in the background. Your own pictures are never
  replaced, and it can all be turned off in *Settings › General*. The console's logo stays visible with the cover.
- **Flickering covers**: they reloaded for ever when too many were on screen.
- **Controls**: V.Smile Baby has its picture, and each arrow points at the right button.
- **Gamepad**: the colours follow those of an Xbox pad (Y yellow, X blue, B red, A green), L2 and R2 are recognised, and
  the three modes of the V.Smile Baby have a button. It can all be changed in *Settings › Controls*.
- **Translations** completed in French, English and Spanish.
- **Repaired settings**: frame skip and full screen at launch did nothing.
- **Portable copy**: games are unpacked in its own folder, and leftovers are removed.
- **Updates** are looked for in the releases of this fork.

---

## Measurements

On a powerful desktop PC (24 threads). "2 cores" means the emulator was limited to 2 cores of that PC: **a real
low-end PC will be slower**. *Cars* is the example because the work started with it; the same
fixes serve every V.Flash game.

| Measurement | Before | After |
|---|---|---|
| *Cars* race (V.Flash), limited to 2 cores | 12 fps | 59 fps |
| *Cars* menu, top speed without a limit | 59 fps | 196 fps |
| Opening *Cars* from a `.zip` | 34 s | 5 s the first time, then 2 s |
| Loading a *Cars* level | 16 s | 11 s |
| Refreshing a folder of 50 V.Flash `.zip` files | window frozen for about 150 s in total | no freeze measured |

One game of each V.Flash series (10 in all), limited to 2 cores, over 2 minutes of automatic play: 61 to 142 fps
on average. For most of them, the heaviest passages drop to between 40 and 55 fps.

The measuring tool is in the repository: `tests/vflash_bench.c`. It gives the time of each frame and a
fingerprint of the picture and sound, to tell a speed gain from a change of behaviour.

---

## Known limits

- **V.Smile without a BIOS**: about half of the tested games crash or show nothing. Use a real BIOS.
- **BIOS language**: the setting works on V.Smile, not on V.Smile Baby or V.Flash. It does not translate games.
- **Graphics card**: at x1 resolution the processor draws everything, so DirectX, OpenGL and Vulkan change
  nothing. At x2, a V.Flash game runs about twice as slow (measured on *Cars*).
- **Covers**: for V.Flash they are pictures of the discs, none of them French. No source was found for V.Smile
  Baby.
- **Separate window**: messages shown in the game stay in English, and there is no loading screen.
- **V.Flash Help and Menu buttons**: they can be assigned, but have no effect in games yet.
- **V.Flash on 2 cores**: *Bratz* and *Défis Sports* stay around 50 fps in play, and *Shrek* drops to 41 fps at times.
- **Never tested here**: a real low-end PC, Linux, Android and Windows on ARM.

---

## Usage

1. Download the latest version from the [Releases](https://github.com/Felzow47/vdream-reborn/releases): installer
   or portable version for Windows, AppImage for Linux. Then start `vdream.exe`.
2. In *Settings › General*, choose the game folder of each console and your BIOS files.
3. Double-click a game.

| Console | Games | BIOS |
|---|---|---|
| V.Smile | `.bin`, `.rom`, `.vsm` | strongly recommended |
| V.Smile Baby | `.bin`, `.rom`, `.vsm` | optional |
| V.Flash / V.Smile Pro | `.cue` + `.bin`, `.iso`, `.img`, `.chd` | **required** |

Archives (`.zip`, `.7z`, `.rar`…) are accepted for the three consoles.

**Portable or installed**: if a `portable.txt` file sits next to `vdream.exe`, settings, saves and unpacked games
stay in that folder. Otherwise they go to `%APPDATA%\VDream`.

---

## Building

You need CMake, Ninja, a C/C++ compiler and **Qt 6**. This fork is built and tested on Windows 11 with Qt 6.10.2
and MinGW 13.1:

```powershell
cmake -S . -B build/gui -G Ninja -DCMAKE_BUILD_TYPE=Release -DVDREAM_BUILD_GUI=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.10.2/mingw_64
cmake --build build/gui --parallel
```

The program is then `build/gui/bin/vdream.exe`. `make help` lists the other targets (Visual Studio, Linux,
Android, WebAssembly), inherited from the original project.

**Publishing a version**: a normal push builds nothing on GitHub. A tag starts the build and publishes it, and its number
becomes the program's:

```powershell
git push origin main
git tag v3.1.0
git push origin v3.1.0
```

*Actions › build › Run workflow* works too. A version already released is never replaced. The
page's text comes from [CHANGELOG.md](CHANGELOG.md): the section of that number, or else "Prochaine version".

---

## Project structure

```
core/        # vdcore: emulation of the three consoles, sound, rendering, save states
gui/         # Qt interface: library, settings, covers, translations
debugger/    # debugger: registers, memory, sprites, 3D models
updater/     # finds and installs updates
installer/   # Windows and Linux installers
tests/       # test cartridges and the V.Flash measuring tool
docs/        # V.Smile and V.Flash hardware documentation
```

---

## License and credits

Released under the [GNU GPL v3](LICENSE), like the original project.

- **VDream Reborn**: [Felzow47](https://github.com/Felzow47)
- **V.Dream**, the original project: © 2026 FODSOFT™, Néo Foderé de Frutos
- The V.Flash part of V.Dream takes inspiration from [VFlashEm](https://github.com/WizzardSK/flashem-libretro/) by WizzardSK
- V.Smile covers: [libretro-thumbnails](https://github.com/libretro-thumbnails/VTech_-_V.Smile)
- Pictures of the V.Flash discs: [Internet Archive](https://archive.org/details/VTechVFlashManuals_201710)

VDream Reborn is an **independent** project, neither affiliated with nor endorsed by FODSOFT™ or VTech®.
