# CLAUDE.md

Guidance for Claude Code in this repository.

## Project

Lockstep is a drum instrument as a VST3: 16 Tracks, each playing one of the Elektron Machinedrum's machines (`mdVoice`,
OS 1.63's voice code ported to C++) or one of the Syntakt's (`syntakt::fast`, rewritten for speed), with a slot chain
per Track (drives, band, filter, amp), two LFOs per Track, sends, a master, an internal sequencer, Kits, Samples and a
Push companion, edited in one window of four pages (Track, Pattern, Mix, Library). Its code names it `edDrums`
(`source/elektron/edDrums/`, `edDrumsPlugin/`). It builds on JUCE 9 (`source/JUCE9`), without the Gearmulator plug-in
layers.

**Latency** is a requirement, measured rather than assumed: the time from a host note to the sound at the plug-in's
output, and its jitter. A change to the trig path or the render pipeline reports both, before and after.

The repository split on 2026-12-19 from [c0remusic/MModule](https://github.com/c0remusic/MModule) (MoDule, the
Machinedrum's engines as a plug-in), its history filtered with `git filter-repo` to Lockstep and what builds and tests
it: the engines it plays, the oracles its tests compare them with (`mdLib`, the whole Machinedrum firmware on emulated
DSPs; `mdEngine` and `mdDrums`, the engines without the OS; `stEngine`, the Syntakt's exact port) and the emulators
they run on (`source/dsp56300`, `source/mc68k`). MoDule's plug-in and the Gearmulator layers stay in MModule. The
combined work is AGPL v3 (`NOTICE.md`).

## Where things are
- `source/elektron/md/mdDrums/`: without JUCE. `mdDrums::Engine`, mdEngine as the plug-in drives it (flash lookup, 32-sample block rendering, Links, Chokes, LFOs); `mdDrums::Device`, the `synthLib::Device` over it; `mdDrumsMessages.*`, MoDule's own messages, its state format and the host parameters as the Machinedrum's messages. `mdDrumsPlugin/`: the processor, the Controller, the editor (its custom elements and views), the parameter JSON, the skins, and `Design/` (the approved v22 mockup and its boxes).
- `source/elektron/md/mdEngine/`: the engines without the OS (`EngineT` in `engine/MdEngine.h`), with its origin and local changes in `README.md`. Musashi's entry points serve one CPU class per executable, so nothing links it with `mdLib`'s `Microcontroller`: tests that compare the two run in separate processes.
- `source/elektron/syntakt/stFast/`: the Syntakt's machines rewritten for speed (`syntakt::fast`: 32-bit float, the 16 Tracks as SSE2 lanes, blocks of 32 at 48 kHz, the machine's own rate), BD MODERN, SD BASIC, CY ALLOY, PC CARBON, SD VINTAGE, CP VINTAGE, SY TOY (machine 36, the exact port's engine 8), SY BITS (machine 37, engine 9) and SP TWINSHOT (machine 44, engine 11) so far, their shared stages and voice skeleton in `stFastStages.*` (the interface a machine gives `Host` and the bench is written above `Controls`), their quality bench in `stFastBench.h` over the pure measures of `stFastMetrics.h`. The Syntakt always renders at 48 kHz (spec §11.2, amended 2026-10-27: it depends on its rate throughout, fold-over, one-sample feedback, period-2 locks); `fast::Host<Machine>` (`stFastResample.*`) brings it to a 44.1 kHz host through a polyphase resampler (Q11 in `stFastResampleTest`, flat within 0.1 dB to 18 kHz, 24 host samples of latency; a trig lands on the machine's 48 kHz block grid, up to 28.4 host samples late, which ticket 11 settles) and refuses other rates until ticket 16. It reads nothing of the firmware: its tables are made by formula (`stFastTables.*`), exact or fitted within a stated error that `stFastTablesTest` enforces against section 7; stFast links no stEngine, only its tests do. Each machine's test judges it against the exact port (`stEngine`) at 48 kHz, its 44.1 kHz output against its 48 kHz one, and its voice with the feedback table at 0, by the quality tests of `.scratch/elektron-drums/research/19-qualite-audio.md` §11 as ticket 05 set them. A machine with noise (SD VINTAGE, CP VINTAGE, SY BITS) seeds its generator by a law of its own; its test gives it the exact port's seeds (`bench::exactNoiseSeeds`). SP TWINSHOT's sample players run in the machine's integers (bit-exact, scalar per lane as a float one would be), what follows them in float; it holds no samples, plays those its caller gives (`setSamples`, the exact port's memory model), and its test the exact port's set (`SYNTAKT_SAMPLES`, `bench::loadSamplesOrSkip`). A machine renders the lanes `setLanes` gives it (4, 8, 12 or 16, a `Block`'s `lanes`, which bounds every stage), the others silent and frozen: a machine's cost follows its lanes, not its Tracks sounding, so a kit puts each machine's Tracks on its first lanes (`stFastMixCost`); `stFastLanesTest` checks that n lanes play the samples of 16, bit for bit.
- `source/elektron/md/mdVoice/`: the voice DSP's machines ported to C++ without an emulator (`md::voice::Voice`: the 64-word state block and the dispatcher of `.scratch/uc-less-engines/machinedrum-kit/08-dsp2-voice-abi.md`), GND--, GND-IM, TRX-BD, TRX-SD, TRX-XT, TRX-CP, TRX-RS, TRX-CB, TRX-CH, TRX-OH, TRX-CY, TRX-MA, TRX-CL, TRX-XC, TRX-B2, TRX-S2, EFM-BD, EFM-SD, EFM-XT, EFM-CP, EFM-RS, EFM-CB, EFM-HH, EFM-CY, GND-SN, GND-NS, E12-BD to -BC, P-I-BD to -HH and ROM-01 to -48. The TRX machines (a file each, `mdVoiceTrxBd.cpp` for TRX-BD and so on, TRX-OH on TRX-CH's, whose code it is, their shared helpers in `mdVoiceTrx.h`, found by `trx::routines` in `mdVoiceTrx.cpp`) read `md::voice::TrxTables`: the sine, which its constructor computes with the boot's recurrence, the sampled waveforms, words of the voice program that the caller copies from the flash image its owner imports (`md::fw::dspWords`; spec 11.4 as amended on 2026-10-31 allows that for the TRX waveforms and the UW bank only), and the two-pole filters' coefficient tables, which its constructor computes too (`makeFilters`). What the OS's ColdFire does for a voice is `mdVoiceCoefficients.*`, no emulator and no OS image: `coefficients` (the machine's parameters into its packet) and `Smoother` (a Track's 24 parameters), on `OsTables`, four tables from their formulas; `mdVoiceCoefficientsTest` compares them word for word with `MachineRunner`, then 16 voices without it with HostModel on `VoiceEngine`. The 48 ROM machines share one init, update and render (`mdVoiceRom.cpp`), which read what the caller owns and the 16 voices share (`md::voice::Shared`): the voice DSP's tables (`RomTables` computes the decoding, A-law for A = 36.856, and our own interpolator and decimator, which no formula gives as the OS's: Kaiser filters near them, `mdVoiceRomFiltersTest` measuring the difference, `mdVoicePortTest` putting the DSP's in their place), the bank as the DSP holds it (directory and 12-bit codes, as `fw::loadRomBankFromFlash` builds them; the port never reads the flash image or the OS) and the DSP's scratch memory, which TRX-BD writes too. Every ROM or TRX voice renders every block, Track 1 to 16 in turn: a reversed voice retriggered with an odd first part reads a word the last render left there, so a voice rendered alone (a preview) is exact but on that edge. A loop shorter than a block's advance (128 samples for a 44.1 kHz sample at the top step) puts the position past the length, where the DSP's fill counts 2^24 passes and stalls: the port renders that block silent. `mdVoicePortTest` gives it and mdEngine's `VoiceEngine`, on the emulator's interpreter (`VoiceEngine::setInterpreter`, for its hand-made packets: the interpreter reads a pointer past the DSP's memory as 0, which the JIT masks to 2M words; the OS's packets play on the JIT, as MoDule runs the voice DSP), the same slots, from the OS's coefficient functions and then at the edges, the ROM machines playing the flash image's UW bank (the test needs it) and samples the harness adds, and compares every voice's samples and its Y:S and X:S blocks word for word, requires every edge and probed branch it names, checks that it finds a sample and a state word changed on purpose, and checks the stall on the port alone (the DSP would hang).
- `source/elektron/md/mdFast/`: the Machinedrum's per-Track chain and sends rewritten (`md::fast`, ticket 10 of the build map): `Eq`, `Filter`, `Srr`, `Dist`, a public entry per stage over `syntakt::fast::Block`, 16 Tracks, in SSE2 doubles that keep the DSP's words and floors (float missed Q3 on quiet bands; SRR alone is float), `Echo` (float at its doors, integer words in its loop: feedback above 64 gains over 1) and `GateBox` (float, its gate in integers), `SendWords` (the OS's Echo and Gate Box routines and smoothing as C++). Tables by formula (`mdFastTables.*`), but `OsTables::onePole`. `mdFastTrackFxTest` and `mdFastSendsTest` compare them with `TrackFx` and `MasterEngine`; 0.85 % of a core for the chain, 0.42 % for the two sends.
- `source/elektron/edDrums/` (without JUCE) and `edDrumsPlugin/`: the instrument's engine (ticket 11 of the build map), `edDrums::Engine`: 16 Tracks, each a Machinedrum machine (`mdVoice`) or a Syntakt one (`syntakt::fast`), a ring per Track, a Hit sounding `Engine::HitDelay` samples after its note (81, 1.84 ms, jitter 0) at 44.1 kHz only so far (silent elsewhere, ticket 16). A quiet voice freezes and is not rendered. Each Track runs its slot chain (`edDrumsChain.*`, ticket 12: two drives pre or post, BAND, FILTER, AMP) before its ring, the Syntakt's at 48 kHz before its FIR; level, velocity and fades come after the chain; drives oversample off, 2x (default) or 4x (`edDrumsOversampler.*`). Two LFOs per Track (`edDrumsLfo.*`, ticket 13) follow the transport the Processor gives `Engine::setPosition`, a move limited in slope at its target. `Library` reads the sampled data from the flash image at load, if there is one: the defaults are the house's, and without an image 29 machines play whole, 5 on waves made here (`edDrumsHouseWaves`, TRX-BD, SD, XT, RS, XC), 2 partly and 71 stay silent, each reporting it (`MachineData`). The VST3 is named "Lockstep" (its codes unchanged, so sets keep loading); its data folder is Documents/c0remusic/Lockstep, copied once from the old "Elektron Drums Dev" folder (`Processor::migrateData`).
- `edDrumsPlugin/edDrumsEditor*`: Lockstep's editor, four pages (Track, Pattern, Mix, Library; the Library's class
  keeps Browse's name), drawn by `ui::Painter` in millimetres after `.scratch/elektron-drums-v2/mockup/
  v25-four-pages.html` (one mockup pixel is 0.4 mm); its tickets are `.scratch/lockstep-v25/`.
- `source/elektron/md/mdProtocol/`: the machines' MIDI without an emulator, linked by `mdLib`, `mdDrums` and Lockstep's tests. `mdautomation.*` maps host parameters to CC; `mdmachines.*` is the machine table; `mdsysexautomation.*` holds the SysEx codecs (Kits, patterns, `$5B`, master effects, `$62`); `mdkit.*` is the whole Kit (`MdKit`), its dump writer and reader and the Link and Choke messages (`$65`, `$66`); `mdkitchange.*` decodes, encodes and applies, without allocating, the messages that change one thing of the Kit (`$5B`, `$5D-$60`, `$62`, `$65`, `$66`) as OS 1.63 reads them, which the Device and `messages::parameterMessage` use and the allocating encoders wrap (ticket 39).
- `source/elektron/md/mdLib/`: the whole machine, the oracle (from md-mm). `mdhardware.*` runs the UC and the DSPs and delivers MIDI; `mddevice.*` is the `synthLib::Device`. Lockstep's plug-in does not link it.
- `source/elektron/syntakt/stDrums/`: `syntakt::Syntakt` with 16 tracks, without JUCE; `stDrumsFirmware.*` reads the
  user's OS 1.41 `.syx` into sections 3 and 7.
- Tests: next to their code, and the firmware comparisons in `mdLibTest/`.
- Shared Gearmulator layers kept: `synthLib/` (Device, MIDI, resampler), `baseLib/`, `dsp56300`, `mc68k`.

## Build

Windows, Visual Studio 2022, build directory `temp/cmake_lockstep`, VST3 only:

```powershell
cmake . -B temp/cmake_lockstep -G "Visual Studio 17 2022" -DBUILD_TESTING=ON `
  -Dgearmulator_BUILD_JUCEPLUGIN_AU=OFF -Dgearmulator_BUILD_JUCEPLUGIN_CLAP=OFF -Dgearmulator_BUILD_JUCEPLUGIN_LV2=OFF `
  -Dgearmulator_BUILD_JUCEPLUGIN_Standalone=OFF -Dgearmulator_BUILD_JUCEPLUGIN_VST2=OFF -Dgearmulator_BUILD_FX_PLUGIN=OFF
cmake --build temp/cmake_lockstep --config Release -j 6 --target edDrumsPlugin_VST3
```

The plug-in lands in `bin/plugins`. The gate configures the build the first time.

- Run firmware executables by hand only under a wall-clock guard (`Start-Process -PassThru` + `WaitForExit(ms)`, kill on timeout).
- A fresh clone has no submodules checked out: `git submodule update --init` (`source/dsp56300`, `source/mc68k`,
  `source/JUCE9`, `source/3rdparty/RmlUi`, `source/3rdparty/freetype`).

## Gate

Before every commit and push, one script (its test list is the gate's: add a new test there):

```powershell
pwsh -NoProfile -File scripts\windows\gate.ps1 -Log <file>
```

It builds the gate's targets, runs ctest on them with `--output-on-failure` (the tests that time nothing six at a time,
`-Jobs`, then those that time something one at a time), and ends on `GATE GREEN` (exit 0) or
`GATE RED` (exit 1). The log holds the build's errors, the machine's load before the tests, each test's line, the failing
tests' own messages (the whole ctest output beside it, `<log>.ctest.txt`), and the elapsed time. It keeps the display on
while it runs (`edDrumsVst3HostTest` captures the editor's window, which a sleeping display leaves blank).

The timing tests (`edDrumsWorstKitCost`, `edDrumsRateTest`, `mdDrumsEngineTest` and others) bound the audio thread's wall-clock time, so other programs
that take the processor make them fail: on 2026-10-21, with Ableton Live playing (2.6 cores) and another session's
survey on six processes, `mdDrumsVst3HostTest` failed 5 runs of 10 on "a block stalled the audio thread" (worst blocks
12 to 63 ms against the 10 ms bound). The gate writes the load it measured; a timing test that fails alone runs once
more, and passing then, the gate is green and says "timing test failed under load, passed on its second run". Any other
failure, or a timing test failing twice, is red. Gate on a quiet machine whenever possible. Each timing test runs
at High priority (`elektronTimingTest.h`): on 2026-11-17, under ten
busy processes, `mdDrumsEngineTest` took 31 to 34 % of a core at High against 32 to 48 % at Normal (22 % quiet), and
pinning it to one L3 (CPUs 8-15) added nothing at High and made Normal worse (68 %). No process setting gives back the
clock, caches and SMT siblings that the load shares.

Green is 88 passed out of 88 in `temp/cmake_lockstep`: `sophieTest` compares the port with Sophie's original, a
clone of mestela/schwung-sophie outside the repository that the gate gives the build as `SOPHIE_ORIGINAL_DIR`
(`<SyntaktData>\sophie-src`); `stEngineOracleTestScalar` and `stMainOracleTestScalar` run the Syntakt's two oracle tests again with the AVX2 kernels off (`SYNTAKT_NO_AVX2=1`), and ctest adds the 4 fixture tests `mdEngineFirmwareTest` requires (`mdEngineFirmwareHits`, `mdEngineFirmwareRomBank`, `mdEngineFirmwareGroups` and `mdEngineFirmwareMaster` boot the firmware to record the hits, the voice DSP's UW bank, the Link and Choke scenarios and the master effect scenarios with the mixer DSP's memory, which `mdEngineFirmwareTest` compares the engine with).

`MD_X20_OS` names the user's own MDX X.20 OS file, kept beside the ROMs on this PC and never in the repository: `mdX20OsTest` reads it where it is set, and runs only its LZMA and refusal checks without it; `mdX20BuiltinsTest` plays X.20's built-in Machines from it, and nothing without it; `mdX20PortTest` compares the port of their routines with X.20's own run in a 68k (exit 77 without it).

The ROM is required. A firmware test exits 77 without its ROM and ctest reports it Skipped, which proves nothing: the gate takes a skipped test as failed and names it ("skipped, which the gate takes as failed"). On 2026-10-25 it had said `GATE GREEN` with the 9 Syntakt tests skipped. It sets each `SYNTAKT_*` variable left unset from its `-SyntaktData` folder (`C:\dev\elektron\elektron-work` by default: `syntakt-1.41\` holds the sections of the user's OS 1.41, `vectors\` and `vectors-main\` the vectors and expected outputs, `references\` the references and the sample set; `SYNTAKT_OS_SYX` from `-SyntaktOs`, by default the `Syntakt_OS1.41.syx` of Elektron's download in `Downloads\Syntakt OS 1.40A\Syntakt OS\`) where the files are, and writes those it could not set at the top of the log; nothing of it enters the repository.
- The firmware tests read `GEARMULATOR_MD_FIRMWARE_BIN`; the engine tests find the flash image as `mdDrums::Engine::findFlashImage` says.
- `stEngineOracleTest` reads `SYNTAKT_SECTION7` (the user's OS 1.41 section 7) and `SYNTAKT_VECTORS` (the Syntakt port's vector files, `;`-separated), both outside the repository, and `SYNTAKT_SAMPLES` (the synthetic sample set SP TWINSHOT's vectors were recorded with, `twinshot_samples.bin`).
- `stVoiceCpuTest` reads `SYNTAKT_SECTION7` and `SYNTAKT_REFERENCES`, a directory outside the repository holding the original's `boot_sram.bin` and `bd_modern_note60.wav` (its header says what they are).
- `stMainOracleTest` reads `SYNTAKT_SECTION3` (the user's OS 1.41 section 3, the main CPU's) and `SYNTAKT_MAIN_VECTORS` (the vector files of CPU #1's ported routines, ST1V and ST1S, `;`-separated), both outside the repository; with `SYNTAKT_MAIN_OUTPUTS` (the original outputs of the block and mix sequences, `block_sequence.sto;mix_sequence.sto` in that order), `SYNTAKT_SECTION7` and `SYNTAKT_SAMPLES` it also checks the eight tracks end to end.
- `stSyntaktTest` reads `SYNTAKT_SECTION3`, `SYNTAKT_SECTION7`, `SYNTAKT_SAMPLES` and `SYNTAKT_SCENARIO` (the original firmware's outputs for its scenario, `syntakt_scenario.sto`, outside the repository): `syntakt::Syntakt` plays the scenario through its interface and its 14 outputs must match sample for sample. The expected file is remade by `stSyntaktTest --log calls.txt`, then `tools/syntakt3.py calls.txt syntakt_scenario.sto --samples twinshot_samples.bin` (about 5 minutes); `--wav out.wav` also writes the scenario's mix to listen to.
- `stDrumsFirmwareTest` reads `SYNTAKT_OS_SYX` (the user's `Syntakt_OS1.41.syx`, outside the repository): it unpacks its sections 3 and 7 (checked by their FNV-1a hashes, and section 3 against `SYNTAKT_SECTION3` and section 7's words against `SYNTAKT_SECTION7` where set).

## Tests

- A harness that paces a fake audio callback spin-waits to each deadline: a process without a visible window runs on the 15.6 ms timer, and a sleeping audio thread invents dropouts.
- A new test's `main` sets `setvbuf(stdout, nullptr, _IONBF, 0)`: `_IOLBF` crashes the Microsoft runtime at startup (0xc0000409).
- An editor test is the editor's clock (`Editor::setClock`): it steps `Editor::frame` as a display tick.
- Lockstep's editor tests click on the areas the editor's accessors give (`cellArea`, `stepArea`, `padArea`...),
  never on coordinates written in the test.
- `Sequencer::pattern(i)` is copy-on-write: an edit gives the editing copy its own pattern, so a reference read before
  it goes stale (wrong values, then a crash). Read it again after each edit.
## Critical implementation details

- **Environment overrides** in `mdLib` (`MD_*`, `MDMM_*`) go through `mdLib/mdenv.h` (`envOverride`, `envNumber`, `envCount<T>`), where unset, empty and unparsable all count as unset: PowerShell's `SetEnvironmentVariable($n, $null)` leaves an empty variable that child processes see.

## Code conventions

- Tabs (size 4), 120 columns, braces on their own line, namespace content indented; `.clang-format` in `source/`.
- PascalCase classes; camelCase functions, variables and namespaces; `m_` members, `_` parameters (`void func(int _param)`).
- Early returns over nesting. C++17.
- Commit subjects are imperative sentences that say what the change does for the machine ("Write a step edit into the pattern edited, not into A01"); the body says why, with the numbers measured.

## Git

- `origin` is c0remusic/Lockstep, default branch `main`. Its history and MModule's share no commit since the filter:
  bring a fix of c0remusic/MModule in as a patch (`git format-patch`, then `git am` with paths that still exist here),
  then gate.
- Commit messages carry no `Co-authored-by` trailer.
- Stage with explicit pathspecs.
- `source/dsp56300` pins commits of c0remusic/dsp56300-md-mm and `source/mc68k` of c0remusic/mc68k-md-mm, the user's
  forks, both on their `mmodule` branch: changes there are fine.

## Reference

- `.scratch/lockstep-v25/`: the editor's tickets; `.scratch/elektron-drums-v1/`, `.scratch/elektron-drums-v2/`: the
  instrument's build maps.
- `.scratch/parallel-transport/`: transport and performance work; decisions in `issues/`, measurements in `implementation-log.md`.
