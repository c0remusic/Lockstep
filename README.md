# Lockstep

A drum instrument as a VST3: 16 Tracks, each playing one of the Elektron Machinedrum's machines or one of the
Syntakt's, edited in one window and played from your DAW or from its own sequencer.

## What it does

- Machinedrum machines from OS 1.63's voice code, ported to C++ without an emulator: TRX, EFM, E12, P-I, GND and the
  ROM machines.
- Syntakt machines rewritten for speed, each checked against an exact port of the Syntakt's code.
- Per Track: a slot chain (two drives, before or after the filter, a band, a filter, an amp), two LFOs that follow the
  host's transport, level, velocity and fades.
- Sends, a master section, Kits, Samples and an internal sequencer with locks.
- An editor of four pages: Track, Pattern, Mix and Library.
- A Push companion.

Every Hit sounds a fixed 81 samples (1.84 ms) after its note at 44.1 kHz, with no jitter.

## You need

- **Windows** x64 and a VST3 host.
- Optionally, your own Machinedrum UW flash image (OS 1.63). Lockstep reads the sampled data of some machines from it.
  Without it, 29 machines play whole, 5 play on waves made here, 2 play in part and the rest stay silent; the
  plug-in says which. Elektron owns the image, so it does not come with Lockstep.

## Status

In development. There is no release yet: build it from source.

## Build

Visual Studio 2022, after `git submodule update --init`:

```powershell
cmake . -B temp/cmake_lockstep -G "Visual Studio 17 2022" -DBUILD_TESTING=ON `
  -Dgearmulator_BUILD_JUCEPLUGIN_AU=OFF -Dgearmulator_BUILD_JUCEPLUGIN_CLAP=OFF -Dgearmulator_BUILD_JUCEPLUGIN_LV2=OFF `
  -Dgearmulator_BUILD_JUCEPLUGIN_Standalone=OFF -Dgearmulator_BUILD_JUCEPLUGIN_VST2=OFF -Dgearmulator_BUILD_FX_PLUGIN=OFF
cmake --build temp/cmake_lockstep --config Release -j 6 --target edDrumsPlugin_VST3
```

The VST3 lands in `bin/plugins`.

## Licence and credits

The combined work is distributed under the GNU AGPL v3 (see [NOTICE.md](NOTICE.md)). It is built from:

- [MModule](https://github.com/c0remusic/MModule) (MoDule), from which this repository split on 2026-12-19;
- [Gearmulator](https://github.com/dsp56300/gearmulator) by The Usual Suspects (GPL v3): the DSP56300 emulation that
  the tests' oracles run on ([upstream README](README.upstream.md));
- [Machinemodule](https://github.com/sd88me/mpc-vst-machinedrum) by sd88me (AGPL v3): the Machinedrum engine
  without its OS;
- four voices ported from the LXR firmware (Erica Synths, GPL v3) and the Sophie percussion voice (MIT), as
  [NOTICE.md](NOTICE.md) details.

Lockstep is not affiliated with Elektron, Erica Synths or The Usual Suspects. "Elektron", "Machinedrum" and "Syntakt"
are trademarks of Elektron Music Machines MAQ AB, used only to name the hardware.
