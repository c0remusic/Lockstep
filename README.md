# Lockstep

A drum instrument as a VST3: 16 Tracks, each playing one of its machines, edited in one window and played from your
DAW or from its own sequencer.

![Lockstep's Track page: Track 1's voice, filter, amp, drives, sends and LFOs, its steps and the 16 Tracks](docs/images/lockstep-track.png)

## Machines

Every Track picks its machine from one Library, sorted by family under names of its own:

- **Basic**: bare generators.
- **Circuit**: a drum machine's analogue circuits, modelled.
- **FM Perc**: two-operator FM.
- **Crunch 12**: 12-bit samples.
- **Physical**: skins, wood and metal, struck.
- **Modern Digi**: digital drum voices, kicks to cymbals, synths and a sample player.
- **Analog** (30 machines) and **Analog Perc** (3): classic analogue drum circuits, modelled and tuned by ear: kicks,
  snares, rims, oscillators, metallic hats and cymbals, noise.
- **FM Drums** (6): FM kick, snare, metal, perc and tone, and a chord of four oscillators.
- **VA Drums** (4): virtual-analogue drum, snare, cymbal and hi-hat.
- **Hyper FM**: an FM percussion voice with comb, bit crush, drive and filter.
- **Sampler**: your own samples, played one-shot, on a grid, repitched, warped, sliced or stretched.

## What it does

- Per Track: a slot chain (two drives, before or after the filter, a band, a filter, an amp), two LFOs that follow the
  host's transport, level, velocity and fades.
- Sends, a master section, Kits, Samples and an internal sequencer with locks.
- An editor of four pages: Track, Pattern, Mix and Library.
- A Push companion.

Every Hit sounds a fixed 81 samples (1.84 ms) after its note at 44.1 kHz, with no jitter.

| Pattern | Mix | Library |
|---|---|---|
| ![The Pattern page: 16 Tracks of steps and the step's locks](docs/images/lockstep-pattern.png) | ![The Mix page: the Tracks' levels and sends, the four send effects and the master](docs/images/lockstep-mix.png) | ![The Library page: the machines, sortable, with the Tracks that play them](docs/images/lockstep-library.png) |

## You need

- **Windows** x64 and a VST3 host.
- Optionally, your own Machinedrum UW flash image (OS 1.63). Lockstep reads the sampled data of some machines from it.
  Without it, 29 machines play whole, 5 play on waves made here, 2 play in part and the rest stay silent; the
  plug-in says which. Elektron owns the image, so it does not come with Lockstep.

## Status

Version 1.0, for Windows: **[download the VST3](https://github.com/c0remusic/Lockstep/releases/latest)**, unzip it
and put `Lockstep.vst3` in `C:\Program Files\Common Files\VST3`. Or build it from source.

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

Lockstep is not affiliated with Elektron, Erica Synths or The Usual Suspects. "Elektron" and "Machinedrum" are
trademarks of Elektron Music Machines MAQ AB, used only to name the hardware.
