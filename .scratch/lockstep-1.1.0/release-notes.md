Lockstep 1.1 takes your patterns out as MIDI and WAV, undoes your edits, and comes to macOS as a beta.

**[Read the manual (PDF)](https://github.com/c0remusic/Lockstep/blob/main/docs/Lockstep-manual.pdf)**

## New

- **Locks in rows.** Click "locks" on the Track or the Pattern page to see every value a Track locks, step by step, and draw in it with the mouse.
- **Export.** A pattern or a single Track as MIDI, and a Track as WAV, over 1, 2, 4 or 8 passes. Save the file, or drag it into your DAW.
- **Notes out.** With "notes out" on in the Menu, the sequencer's notes reach your DAW as they play.
- **Undo and redo.** The last 100 edits: steps, chain, knobs, machines, samples, Track sounds and Kits.
- **Typed values.** Right-click a number and type it. A cutoff takes hertz too: `800 hz` or `1.2k`.
- **Sound.** A sidechain and humanize on each Track, and a limiter after the master. All three are off in your old sets, which should sound as they did.
- **Pages.** Steps are drawn as high as their velocity, the Pattern page has mute and solo on each row, and the Track page shows the Track's hit.

A set saved with 1.1 may lose the new settings if you open it in 1.0.

## Install

**Windows x64:** unzip `Lockstep-1.1.0-win64.zip`, close your DAW, and copy `Lockstep.vst3` to `C:\Program Files\Common Files\VST3` over the older one. Then rescan the plug-ins.

**macOS 11 or later, beta:** open `Lockstep-1.1.0-macOS-universal.pkg`, which installs the VST3 and the AU for Apple Silicon and Intel. Apple hasn't notarized it, so macOS refuses it the first time: in System Settings > Privacy & Security, click "Open Anyway" and confirm with your password. Automatic tests and Apple's AU validation pass, but nobody has played it in a DAW on a Mac yet. [Tell us what happens](https://github.com/c0remusic/Lockstep/issues), working or not.

## Silent machines

77 of the 105 machines work fully as installed, and 10 more use replacement waves made for Lockstep. The 16 Crunch 12 machines are silent unless you add your own Machinedrum UW flash image (OS 1.63), which also gives those 10 machines their original waves. It belongs to Elektron and isn't included; page 1 of the manual says where to put it.

Duo Sample and FMD Chord are silent in this version, even with the image.

## Licence

GNU AGPL v3. `NOTICE.md` in the zips lists the parts it is built from. Not affiliated with Elektron.
