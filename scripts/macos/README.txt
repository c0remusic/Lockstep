Lockstep - macOS universal (Apple Silicon and Intel), VST3 and AU
================================================================

A 16-Track drum instrument, edited in one window and played from your DAW or
from its own sequencer.

THIS MAC BUILD IS A BETA. It was built and signed ad hoc by GitHub's macOS
runner, which ran its automatic tests: nobody has played it in a DAW on a Mac
yet. Reports are welcome, working or not:
https://github.com/c0remusic/Lockstep/issues


Requirements
------------

- macOS 11 or later, and a VST3 or AU host.
- Optionally, your own Machinedrum UW flash image (OS 1.63), from which some
  machines take their sampled data. Elektron owns it, so it doesn't come with
  Lockstep.


Install
-------

The installer package (Lockstep-...-macOS-universal.pkg) puts both into
/Library/Audio/Plug-Ins/. Apple hasn't notarized it, so macOS refuses it the
first time: open System Settings > Privacy & Security, scroll down to the
message about the package, click "Open Anyway" and confirm with your password.

Or by hand, from this zip:

1. Copy "Lockstep.vst3" to ~/Library/Audio/Plug-Ins/VST3/ and, for AU hosts,
   "Lockstep.component" to ~/Library/Audio/Plug-Ins/Components/
2. The bundles are signed ad hoc, not notarized: macOS blocks them until you
   remove the quarantine flag, in Terminal:
     xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Lockstep.vst3
     xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/Lockstep.component

Then rescan plug-ins in your host and load "Lockstep" (c0remusic).


Licence
-------

GNU AGPL v3: see NOTICE.md, LICENSE.md (GPL v3), LICENSE-AGPL.txt (AGPL v3) and
Barlow-OFL.txt (the Barlow font, SIL Open Font License 1.1).

Not affiliated with Elektron. "Elektron" and "Machinedrum" are trademarks of
Elektron Music Machines MAQ AB, used only to name the hardware.
