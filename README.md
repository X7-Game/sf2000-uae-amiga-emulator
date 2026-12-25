uae4all, X7 Game's fork
=======================

The Amiga core of [X7 Game](https://github.com/MarsInsanity/X7Game), a firmware
for the R36SX handheld (MIPS 74Kc at 900 MHz, one core). It is
[angree/sf2000-uae-amiga-emulator](https://github.com/angree/sf2000-uae-amiga-emulator)
at `49c7d1b`, made for Linux and RetroArch and for many more games. Every
change is a commit of its own that says why.

## What is different

* **Disks:** it reads `.ipf` files, which are exact copies of the original
  disks with their copy protection, and a `.zip` with all the disks of a game
  (`x7disks.c`). Of about 2,500 `.ipf` games, about 2,000 run. 90 more need a
  newer Amiga.
* **Closer to the real machine:** the 68000's exceptions, the interrupts, the
  copper, the timers and the disk drives, down to the cycle where a game or its
  copy protection depends on it.
* **60 Hz** for the American games that need it.
* **Speed:** pictures are left out only when the sound runs low.
* **Save states** go on with the memory sizes, the drives and the timers they
  were saved with.
* **Without a Kickstart ROM** there is a message, not a crash.

## Building

    make -f Makefile.libretro platform=unix CC=mipsel-linux-gcc CXX=mipsel-linux-g++

makes `uae4all_libretro.so`. It needs zlib. Kickstart 1.3 goes into RetroArch's
system folder as `kick13.rom`. The original's builds for the SF2000 and the
GB300 have not been tried with these changes.

`x7disks.c` is BSD-3-Clause (its IPF reader is MAME's), the rest is GPL-2.0.
The original's readme follows.

------------------------------------------------------------------------------

# UAE4ALL for SF2000 / GB300

World's first Amiga 500 emulator for Data Frog SF2000 and GB300 handheld devices. And they said it couldn't be done!

Based on uae4all-psp, ported to SF2000/GB300 multicore framework.

## Downloads

Download from [GitHub Releases](https://github.com/angree/sf2000-uae-amiga-emulator/releases)

## Installation

### SF2000

1. Extract `core_87000000` from the SF2000 zip
2. Copy to SD card: `cores/amiga/core_87000000`
3. Copy Kickstart ROM to: `bios/kick13.rom` (or kick20.rom, kick30.rom)
4. Copy ADF games to: `ROMS/` folder
5. Create ROM stubs: `amiga;GameName.adf.gba` (empty files)

### GB300

1. Extract `core_87000000` from the GB300 zip
2. Copy to SD card: `cores/amiga/core_87000000`
3. Copy Kickstart ROM to: `bios/kick13.rom` (or kick20.rom, kick30.rom)
4. Copy ADF games to: `ROMS/` folder
5. Create ROM stubs: `amiga;GameName.adf.gba` (empty files)

## Kickstart ROMs

Place Kickstart ROMs in `bios/` folder with these filenames:

| Filename | Version |
|----------|---------|
| `kick13.rom` | Kickstart 1.3 |
| `kick20.rom` | Kickstart 2.0 |

Kickstart 1.3 recommended for best compatibility. Kickstart 3.0 is not supported.

## Controls

| Button | Action |
|--------|--------|
| D-Pad | Joystick directions |
| A | Fire button 1 (Red) |
| B | Fire button 2 (Blue) |
| L | Previous disk |
| R | Next disk |
| SELECT | Toggle virtual keyboard |
| START | Open menu |

## Mouse Mode

Hold **L+R for 3 seconds** to toggle mouse mode.

| Button | Action |
|--------|--------|
| D-Pad | Move mouse cursor |
| A | Left Mouse Button (LMB) |
| B | Right Mouse Button (RMB) |

Mouse speed adjustable in Settings menu (1-8).

## Save States

Save and load states are working. Loading saves made in interlace mode is not supported.

## Display Options

| Option | Description |
|--------|-------------|
| Y-Correction | Shifts display vertically (-20 to +20 pixels) |
| Y-Stretch | Stretches image vertically (0-40 pixels) |

## Splash Screen

Animated splash screen at startup ensures proper audio initialization before gameplay.

## Multi-Disk Games

For multi-disk games, name your ADF files with disk number:
- `Game_1.adf`
- `Game_2.adf`
- `Game_3.adf`

## Build Differences: SF2000 vs GB300

Both platforms use the **same libretro core** (`.a` library file). The core is compiled with identical flags:

```
platform=sf2000
MIPS toolchain: /tmp/mips32-mti-elf/2019.09-03-2/
Flags: -EL -G0 -mips32 -msoft-float -DSF2000
```

The **only difference** is the final linking step, which uses platform-specific:
- **Linker script** (`bisrv_08_03.ld`) - contains firmware memory addresses
- **Firmware binary** (`bisrv_08_03.asd`) - device-specific firmware

| Component | SF2000 | GB300 |
|-----------|--------|-------|
| Core `.a` file | Identical | Identical |
| Linker addresses | SF2000 firmware | GB300 firmware |
| Final `core_87000000` | ~1.67 MB | ~1.67 MB |

### Build Process

1. Compile libretro core → `uae4all_libretro_sf2000.a` (same for both)
2. Link with platform framework:
   - SF2000: `sf2000_multicore` + SF2000 linker script
   - GB300: `gb300_multicore` + GB300 linker script
3. Output: `core_87000000` (platform-specific binary)

## Known Issues

- AGA games will not work (this is an OCS emulator)
- Loading saves made in interlace mode not supported

## License

This program is free software; you can redistribute it and/or modify it under the terms of the **GNU General Public License version 2** as published by the Free Software Foundation.

See [LICENSE](LICENSE) file for details.

## Credits

This emulator is based on a long chain of open source projects:

**Original UAE (Unix Amiga Emulator)**
- Bernd Schmidt and the UAE Team
- https://github.com/bernds/UAE

**UAE4ALL**
- Chui, john4p, TomB, notaz
- Dreamcast/GP2X/Wii ports

**UAE4ALL with FAME/C**
- Chips (Raspberry Pi port)
- https://github.com/AnotherBrowser/uae4all

**SF2000/GB300 Port**
- angree (2024-2025)
- SF2000/GB300 multicore framework integration
- Retro Handheld Discord community
