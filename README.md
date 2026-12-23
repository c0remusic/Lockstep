[![Lockstep's Track page, with steps 1 and 11 chosen and three values locked on them, in red](docs/images/readme-hero.png)](docs/Lockstep-manual.pdf)

Lockstep is a 16-Track drum machine for Windows, as a VST3 instrument, with a beta for macOS. It has 105 machines, a
mix of synthesis and samples, and a step sequencer with parameter locks. You can also play it with MIDI notes 36 to 51, one per Track. At
44.1 kHz a hit sounds 1.84 ms after its note, with no jitter.

**[Download for Windows](https://github.com/c0remusic/Lockstep/releases/latest)** &nbsp;|&nbsp;
**[Beta for macOS](https://github.com/c0remusic/Lockstep/releases/tag/lockstep-v1.0.0-macos-beta.1)** &nbsp;|&nbsp;
**[Read the manual (PDF)](docs/Lockstep-manual.pdf)** &nbsp;|&nbsp; [Install](#install) &nbsp;|&nbsp; [Build](#build)

## Parameter locks

Right-click a step, then drag a value to lock it on that step. You can choose several steps at once, and lock almost
everything except the machine and the output. The dashes on a step show which sections it locks. With slide on, locked
values glide to those of the next hit.

![Steps 1 and 11 chosen on Track 1: its decay locked at 70, in red, and the dashes of the Locks on step 1](docs/images/readme-locks.png)

Click **locks** on the Track or the Pattern page to see a Track's Locks in rows, one per value. You can draw in a row
with the mouse, and **+ lock** adds one for another value.

![Track 1's Locks in rows: its decay, its cutoff and its reverb send, with a cell for each step](docs/images/readme-lanes.png)

## Sequencer

There are 128 patterns. Each Track has 1 to 64 steps and its own speed, so Tracks can loop at different lengths. A step
can have up to 8 ratchets, play early or late, and carry a condition: a probability, a count such as 1:2, fill, or
whether the last condition passed.

![The Pattern page: ten Tracks of 16 steps, with 4 ratchets on two of the closed hat's, and the values of a step](docs/images/readme-steps.png)

A chain plays up to 64 patterns in order. **Live** records the notes you play and the values you turn. Drag **midi**
onto a DAW track to get the pattern's notes, or one Track's, as a clip; drag **wav** to get a Track as audio. The
sequencer can also send its notes to your DAW while it plays.

## Machines

The 12 families cover analogue models, FM, physical models, digital voices and 12-bit samples. Any machine can go on
any Track.

![The 105 machines by family](docs/images/readme-machines.png)

The Sampler plays your WAV, AIFF and FLAC files as one-shots, slices or loops stretched to the tempo. You can also layer
a sample over any other machine.

## Track sound

After the machine come a filter (9 types) with its own envelope, an amp and an EQ. Two drives (9 types) can sit before
or after the filter. The two LFOs run free or in time with the DAW, and can modulate another Track. A Track can duck
under the hits of any other.

![Track 1's filter, amp, two drives and sends](docs/images/readme-sound.png)

## Mix and effects

Each Track has sends to a delay, a reverb, a chorus and a phaser. The master has a compressor, a drive and a limiter.
If you would rather mix in your DAW, 15 separate outputs are available besides main.

![The Mix page: the Tracks' levels, pans and sends, and the four effects](docs/images/readme-mix.png)

## Library

The Library lists Kits, sounds saved from single Tracks, your sample folders and the machines. Click a row to hear it,
then drag it onto a pad. Lockstep opens with 16 Kits and 16 patterns.

![The Library page: the machines, by type and family](docs/images/readme-library.png)

## Ableton Push

With a Push 2, or a Push 3 connected to a computer, a Max for Live device puts Lockstep on the pads: 16 steps of the
Track shown, the 16 Tracks, the pattern banks and live recording. Hold a step and turn an encoder to lock the value on
it. The encoders use 64 parameters that follow the Track shown, and those need no extra device.

![The 64 pads by row: steps, Tracks, banks, patterns and live](docs/images/readme-push.png)

The device isn't in the download yet, and neither part has been tried on a real Push. To build it, run
`python -I source/elektron/edDrumsPush/make_device.py push`, then put `Lockstep Push.amxd` before Lockstep on its track
in Live. Page 17 of [the manual](docs/Lockstep-manual.pdf) covers the setup and lists the parameters.

## Manual

[The manual](docs/Lockstep-manual.pdf) is an 18-page PDF.

[![Four pages of the manual: First beat, Locks, Steps and Library](docs/images/readme-manual.png)](docs/Lockstep-manual.pdf)

## Install

**On Windows** x64, with a VST3 host:

1. [Download the zip](https://github.com/c0remusic/Lockstep/releases/latest) and unzip it.
2. Put `Lockstep.vst3` in `C:\Program Files\Common Files\VST3`.
3. Rescan the plug-ins in your DAW.

**On macOS** 11 or later, on Apple Silicon or Intel, with a VST3 or AU host:

1. Download the `.pkg` from the [beta's page](https://github.com/c0remusic/Lockstep/releases/tag/lockstep-v1.0.0-macos-beta.1) and open it.
2. macOS refuses it the first time, because Apple hasn't notarized it. In System Settings > Privacy & Security, click
   "Open Anyway" and confirm with your password.
3. Rescan the plug-ins in your DAW.

Nobody has played the macOS beta in a DAW yet: back up your set first, and
[report what happens](https://github.com/c0remusic/Lockstep/issues).

This page and the manual describe the current source. Version 1.0 for Windows has no undo, typed values,
sidechain, humanize, limiter, WAV export, per-Track MIDI export or live MIDI output. The macOS beta has them; on
Windows, build from source to get them.

**Optional: your own Machinedrum UW flash image (OS 1.63).** Some machines read their samples from it.
Without it, 77 of the 105 machines work fully, 10 use replacement waves made for Lockstep, and the 16 Crunch 12 machines
are silent. Duo Sample and FMD Chord are silent either way in version 1.0. The image belongs to Elektron and isn't
included.

## Build

Visual Studio 2022, after `git submodule update --init`:

```powershell
cmake . -B temp/cmake_lockstep -G "Visual Studio 17 2022" -DBUILD_TESTING=ON `
  -Dgearmulator_BUILD_JUCEPLUGIN_AU=OFF -Dgearmulator_BUILD_JUCEPLUGIN_CLAP=OFF -Dgearmulator_BUILD_JUCEPLUGIN_LV2=OFF `
  -Dgearmulator_BUILD_JUCEPLUGIN_Standalone=OFF -Dgearmulator_BUILD_JUCEPLUGIN_VST2=OFF -Dgearmulator_BUILD_FX_PLUGIN=OFF
cmake --build temp/cmake_lockstep --config Release -j 6 --target edDrumsPlugin_VST3
```

The build writes the VST3 to `bin/plugins`.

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
