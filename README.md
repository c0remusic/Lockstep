[![Lockstep: a drum machine as a plug-in. Its Track page, with steps 1 and 11 chosen and three values locked on them, in red](docs/images/readme-hero.png)](docs/Lockstep-manual.pdf)

A drum instrument as a VST3. 16 Tracks, each playing one of 105 machines, edited in one window and played from your DAW
or from its own sequencer.

**[Download for Windows](https://github.com/c0remusic/Lockstep/releases/latest)** &nbsp;|&nbsp;
**[Read the manual (PDF)](docs/Lockstep-manual.pdf)** &nbsp;|&nbsp; [Install](#install) &nbsp;|&nbsp; [Build](#build)

![16 Tracks, 105 machines, 128 patterns, 4 send effects and a master, 1.84 ms from a note to its hit](docs/images/readme-numbers.png)

At 44.1 kHz every hit sounds 81 samples after its note, with no jitter.

## Every step has its own sound

Right-click a step and turn a value: that step alone takes it. Almost any parameter can be locked, on as many steps as
you choose, and a dash in the section's colour shows which steps hold some. With slide on, the values glide to the next
hit.

![Steps 1 and 11 chosen on Track 1: its decay locked at 70, in red, and the dashes of the Locks on step 1](docs/images/readme-locks.png)

## A sequencer that varies

Up to 64 steps per Track, each Track with its own length and speed. A step can play up to 8 ratchets, fall early or
late, and wait for its turn: by chance, one time in two, only on a fill, or only if the condition before it passed.
Patterns chain into a song, or follow your DAW's program changes.

![The Pattern page: ten Tracks of 16 steps, with 4 ratchets on two of the closed hat's, and the values of a step](docs/images/readme-steps.png)

Turn on **live** to record what you play and turn, or drag **midi** into your DAW to take the pattern out.

## 105 machines

Analogue circuits, FM, physical models, digital voices and samples, in 12 families. Any of them goes on any Track.

![The 105 machines by family](docs/images/readme-machines.png)

The **Sampler** plays your own WAV, AIFF and FLAC files: one-shot, sliced, repitched, stretched or warped, clean or
through a 12-bit grain. A sample can also be layered over any machine.

## Shape it

Each Track has a filter of 9 types with its envelope, an amp, an EQ, two drives of 9 types before or after the filter,
and two LFOs that move almost any of it in time with the DAW, or move another Track.

![Track 1's filter, amp, two drives and sends](docs/images/readme-sound.png)

## Mix it

Every Track sends to a delay, a reverb, a chorus and a phaser, then the master compresses and drives the sum. Or give a
Track one of 15 separate outputs and mix it in your DAW.

![The Mix page: the Tracks' levels, pans and sends, and the four effects](docs/images/readme-mix.png)

## Find it again

One Library holds your Kits, single Track sounds, sample folders and all the machines. Click a row to hear it, drag it
onto a pad to use it. 16 Kits and 16 patterns are there from the start.

![The Library page: the machines, by type and family](docs/images/readme-library.png)

## The manual

16 pages drawn like the plug-in, from a first beat in five minutes to every gesture.

[![Four pages of the manual: First beat, Locks, Steps and Library](docs/images/readme-manual.png)](docs/Lockstep-manual.pdf)

## Install

You need **Windows** x64 and a VST3 host.

1. [Download the zip](https://github.com/c0remusic/Lockstep/releases/latest) and unzip it.
2. Put `Lockstep.vst3` in `C:\Program Files\Common Files\VST3`.
3. Rescan the plug-ins in your DAW.

**Optional: your own Machinedrum UW flash image (OS 1.63).** Lockstep reads the sampled data of some machines from it.
Without it, 77 of the 105 machines play whole, 10 play on waves made here and 18 stay silent (the 16 of Crunch 12, Duo
Sample and FMD Chord): the manual marks them. Elektron owns the image, so it does not come with Lockstep.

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
