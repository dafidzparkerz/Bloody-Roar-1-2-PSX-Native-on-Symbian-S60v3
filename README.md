# Bloody Roar 1 & 2: static recompilation for Symbian S60v3

Bloody Roar and Bloody Roar II (PlayStation, USA) running **natively on Symbian S60 3rd Edition phones** such as the Nokia E72. This is not an emulator, and not a decompilation either: a tool translates each game's MIPS program into C on your computer, the C is compiled for the phone's ARM11 processor, and the PlayStation's graphics, geometry, sound, film, disc and memory card parts are replaced by code written for the phone.

**No game data is included**, no translated game code and no ready-made .sisx. You need your own discs:

| Folder | Game | Disc | Image |
|---|---|---|---|
| `bloodyroar/` | Bloody Roar | SCUS-94199 | 2 `.bin` tracks |
| `bloodyroar2/` | Bloody Roar II | SCUS-94424 | 1 `.bin` |

Images must have 2352 byte sectors. Each folder builds by itself and has its own copy of the engine.

## Features
- Software renderer in whole-number and ARM assembler code: no graphics chip or float unit needed
- Films, music, voices and sound effects
- The whole disc in one packed `.cdz` file of about 262 MB, less than half of the original
- Save states, and the game's own memory card
- 3D resolution AUTO, 320x240, 256x192 or 192x144: only arena and fighters get smaller, text and energy bars stay sharp
- Frame Skip AUTO, or 30 FPS for an even picture in fights; the game keeps its speed with both
- Launcher with key settings, dithering and more

## State
Both are version 1.0. On the Nokia E72 Bloody Roar ran at 31-33 fps in fights at 320x240, and Bloody Roar II holds 30 fps at 320x240.

Not tested: VS fights of Bloody Roar past the setup screen, and playing it through to an ending. There is also a build for the Nokia E6 (640x480).

## Install
1. Pack your disc (needs gcc and Python 3):
   - `python3 tools/cdz/pack.py "Bloody Roar (Track 1).bin" "Bloody Roar (Track 2).bin" BRoar.cdz`
   - `python3 tools/cdz/pack.py "Bloody Roar II.bin" BRoar2.cdz`
2. Copy the `.cdz` to the memory card: `E:\Data\broar\` for the first game, `E:\Data\broar2\` for the second. The original `.bin` works too, but is twice as large
3. Install the .sisx, open the game and choose PLAY GAME

A save state only fits the program version that made it. The game's own saves lie in the folder `card` and stay valid. If something goes wrong, `log.txt` and `crash.txt` in the data folder tell where.

Instructions in Indonesian: [Bloody Roar](bloodyroar/PETUNJUK.md), [Bloody Roar II](bloodyroar2/PETUNJUK.md).

## Keys (can be changed in the launcher)
| Key | PlayStation | Bloody Roar II |
|---|---|---|
| D-pad | D-pad | move |
| OK, S or 5 | X | kick, choose in menus |
| A | Square | punch |
| D | Circle | change into the beast |
| E | Triangle | punch + kick, back in menus |
| R | R1 | guard |
| W | L1 | punch + kick + beast |
| Q / T | L2 / R2 | sidestep |
| Left soft key | Start | pause, skip a film |
| Space | | save / load state |
| Call | | FPS display |

What the buttons do in a fight can be seen and changed in the games' own CONTROLLER CONFIG.

## Build
In the folder of the game, with `GAME` = `broar` or `broar2`:

1. `python3 tools/prepare.py GAME <.cue, .bin or folder of your disc>` takes the program from your disc
2. `bash tools/mk.sh GAME` translates it into `build/GAME/gen` and builds the PC test program
3. `bash tools/arm.sh GAME` builds the phone's code, `build/GAME/all.o`
4. `python3 tools/art.py` makes icon and launcher pictures in `symbian/data` from pictures that the PC test program took (its first lines tell which). They are the game's art: do not publish them
5. Put `SIGNKEY=<path of your .cer/.key without extension>` in `local.env`
6. `./build_symbian.sh` makes the .sisx in `dist`, `./build_symbian.sh e6` the one for the Nokia E6

Tools: Linux, GnuPoc with GCCE and the S60 3.2 SDK (`~/symbian/env.sh` sets the paths), clang of the Android NDK 28 in `~/Android/Sdk/ndk`, Python 3 with Pillow, and the Unicorn library for the emulator (its path is in `tools/arn.sh`).

## How it fits together
| Path in a game's folder | Contents |
|---|---|
| `games/` | what belongs to this game alone: its settings, replaced functions, test scripts |
| `tools/rec.py` | the translator: MIPS program to C |
| `engine/src/rt.c` | the console around the program: clock, pads, memory card, frame skip |
| `engine/src/gpu.c`, `gte.c`, `spu.c`, `film.c` | graphics, geometry unit, sound, films |
| `engine/src/disc.c`, `cdz.c`, `engine/any/cdx.c` | the disc: `.bin` or packed `.cdz` |
| `engine/src/state.c`, `popup.c` | save states and their window |
| `symbian/src/main.cpp` | launcher, screen, sound output, keys, log |
| `engine/pc/` | test program for Linux and the ARM11 emulator |

`tools/run.sh NAME` plays a key script from the game's `test` folder on the PC and collects pictures; `tools/arn.sh GAME SCRIPT` runs the phone's code in the emulator.

## License
GPL-3.0, see `LICENSE`; other people's parts are listed in `THIRD_PARTY_NOTICES.md`. Bloody Roar and Bloody Roar II belong to their owners; this is an unofficial project without any game files.
