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
- [Features](#features)
- [Differences from V.Dream](#differences-from-vdream)
- [Status](#status)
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

## Features

- **Three consoles in one program**: V.Smile (V.Smile Motion games included), V.Smile Baby and V.Flash / V.Smile Pro.
- **Game list** as a list or as covers, with V.Smile and V.Flash covers downloaded by themselves. Your own pictures are
  never replaced, and it can all be turned off in *Settings › General*.
- **Loading screen** with the cover, the title and the console, until the game's first picture.
- **Keyboard and gamepad**, with a picture of each console's controller in *Settings › Controls*. On an Xbox pad, each
  colour of the console falls on the button of the same colour.
- **Accessory games** playable with the PC's mouse and keyboard:
  - ***V.Smile Art Studio***: the mouse replaces the tablet's pen, and the album keeps the drawings.
  - ***PC Pal Island***: the mouse and keyboard replace the game's own. The arrow keys move the pointer too, Enter and
    Space click.
  - ***Smart Keyboard*** (*Clavier Tip Tap*, *Teclado Interactivo*): Player 1 and Player 2 are on Home and End, the
    colours on keypad 1, 2, 3 and 4, and Ctrl+Backspace exits.
- **V.Flash audio CD player**: open a `.cue` with *System › Run homebrew...*.
- **Save states**, rewind, slow motion and fast forward.
- **Portable version**: settings, saves and unpacked games stay in its folder.
- **Debugger**: registers, memory, sprites and 3D models.

---

## Differences from V.Dream

| | Original V.Dream (2.0.0) | VDream Reborn |
|---|---|---|
| **Speed of V.Flash games** | saturated processor, 12 fps in a *Cars* race on 2 cores | 59 fps in the same race |
| **Starting a V.Flash game from a `.zip`** | 34 s for *Cars* | 5 s the first time, then 2 s |
| **V.Flash menus** | one press counts as 2 or 3 | one press counts as one |
| **V.Flash A, B, C, D buttons** | missing, some questions cannot be answered | 1, 2, 3 and 4 keys, or the gamepad |
| **V.Flash picture** | missing doors and numbers in *Cars*, pink pattern in *Bratz* | drawn correctly |
| **Audio CDs on V.Flash** | changing track goes back to the console's menu | every button of the player works |
| **V.Smile controller** | ignored by about a third of the tested games (*Wall-E*, *Ratatouille*, *Up*…) | recognised |
| **Large V.Smile cartridges** | black screen (*Cars 2*, *Shrek Forever After*, *Toy Story 3*, *Super WHY!*) | they start |
| **Art Studio, PC Pal Island, Smart Keyboard** | stuck without their accessory | playable with the mouse and keyboard |
| **Sound** | breaks when the PC is too slow | no more breaks: the sound slows down with the game |
| **Folder of large `.zip` files** | the window freezes while refreshing | it stays smooth |
| **When a game starts** | black window | loading screen |
| **Covers** | added by hand | downloaded by themselves for V.Smile and V.Flash |

The details of each version are in the [changelog](CHANGELOG.md) (in French).

### Measurements

On a powerful desktop PC (24 threads). "2 cores" means the emulator was limited to 2 cores of that PC: **a real
low-end PC will be slower**.

| Measurement | Original V.Dream | VDream Reborn |
|---|---|---|
| *Cars* race (V.Flash), limited to 2 cores | 12 fps | 59 fps |
| *Cars* menu, top speed without a limit | 59 fps | 196 fps |
| Opening *Cars* from a `.zip` | 34 s | 5 s the first time, then 2 s |
| Loading a *Cars* level | 16 s | 11 s |
| Refreshing a folder of 50 V.Flash `.zip` files | window frozen for about 150 s in total | no freeze measured |

One game of each V.Flash series (10 in all), limited to 2 cores, over 2 minutes of automatic play: 61 to 142 fps
on average. For most of them, the heaviest passages drop to between 40 and 55 fps.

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

## Known limits

- **V.Smile without a BIOS**: about half of the tested games crash or show nothing. Use a real BIOS.
  *PC Pal Island* and the *Smart Keyboard* do not work without one.
- **V.Smile Motion**: the V.Motion games are played with the stick and the buttons. Moving the controller is not
  supported yet.
- **V.Smile accessories not emulated**: the *Jammin' Gym Class* mat, the Smartbook and the V.Link.
- **Smart Keyboard**: the German version (*Schreibspass*) could not be tried.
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
git tag vX.Y.Z
git push origin vX.Y.Z
```

*Actions › build › Run workflow* works too. A version already released is never replaced. The
page's text comes from [CHANGELOG.md](CHANGELOG.md).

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
