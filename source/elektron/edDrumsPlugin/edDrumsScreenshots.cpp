// The README's and the manual's screenshots, by hand (not in the gate): a new instance as a user gets it (the factory's Kits and
// patterns), its pattern playing on a host's transport at 120 BPM, each page drawn to a PNG once the meters move.
//   edDrumsScreenshots [folder]   (docs/images by default, from the repository's root)

#include <cstdio>

#include "edDrumsEditor.h"
#include "edDrumsTestEnv.h"

namespace
{
	using namespace elektron::drums;

	constexpr int Block = 256;
	constexpr double Rate = 44100;

	class HostTransport final : public juce::AudioPlayHead
	{
	public:
		juce::Optional<PositionInfo> getPosition() const override
		{
			PositionInfo info;
			info.setBpm(120);
			info.setIsPlaying(true);
			info.setPpqPosition(quarters);
			return info;
		}
		double quarters = 0;
	};

	// _seconds of the pattern played, the editor ticked at 30 Hz as a display would
	void play(Processor& _processor, HostTransport& _transport, Editor& _editor, juce::AudioBuffer<float>& _buffer,
		const double _seconds)
	{
		juce::MidiBuffer midi;
		const int blocks = static_cast<int>(_seconds * Rate / Block);
		for(int i = 0; i < blocks; ++i)
		{
			midi.clear();
			_processor.processBlock(_buffer, midi);
			_transport.quarters += Block / Rate * 2.0;
			if(i % 6 == 0)
				_editor.tick();
		}
	}

	// The mouse pressed at _from, dragged by _by and released, as the user's
	void drag(Editor& _editor, const juce::Point<int> _from, const juce::Point<int> _by, const int _button)
	{
		const auto at = [&](const juce::Point<int> _now)
		{
			const auto now = juce::Time::getCurrentTime();
			return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), _now.toFloat(),
				juce::ModifierKeys(_button), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &_editor, &_editor, now, _from.toFloat(), now,
				1, _now != _from);
		};
		_editor.mouseDown(at(_from));
		for(int i = 1; i <= 10; ++i)
			_editor.mouseDrag(at(_from + _by * i / 10));
		_editor.mouseUp(at(_from + _by));
	}

	// Steps 1 and 11 of Track 1 chosen with the right button, then DECAY, CUTOFF and the reverb send turned: their Locks
	void lock(Editor& _editor)
	{
		_editor.showPage(Editor::Page::Track);
		_editor.tick();
		for(const int step : {0, 10})
			drag(_editor, _editor.trackPage().stepArea(step).getCentre(), {}, juce::ModifierKeys::rightButtonModifier);
		for(const auto& [id, by] : {std::pair{"t01_m2", 60}, std::pair{"t01_flt_freq", -40}, std::pair{"t01_send_reverb", -60}})
		{
			_editor.tick();
			drag(_editor, _editor.cellArea(id).getCentre(), {0, by}, juce::ModifierKeys::leftButtonModifier);
		}
	}

	// The manual's: Track 4's steps 3 and 7 chosen on the Pattern page, their ratchets turned up
	void ratchets(Editor& _editor)
	{
		_editor.showPage(Editor::Page::Pattern);
		_editor.tick();
		for(const int step : {2, 6})
			drag(_editor, _editor.patternPage().stepArea(3, step).getCentre(), {}, juce::ModifierKeys::rightButtonModifier);
		_editor.tick();
		drag(_editor, _editor.patternPage().stepValueArea(4).getCentre(), {0, -30}, juce::ModifierKeys::leftButtonModifier);
	}

	bool save(Editor& _editor, const juce::File& _file)
	{
		_editor.tick();
		const auto image = _editor.createComponentSnapshot(_editor.getLocalBounds(), true, 1.0f);
		_file.deleteFile();
		juce::FileOutputStream out(_file);
		const bool ok = out.openedOk() && juce::PNGImageFormat().writeImageToStream(image, out);
		std::printf("%s %s\n", ok ? "wrote" : "FAILED", _file.getFullPathName().toRawUTF8());
		return ok;
	}
}

int main(const int _argc, char** _argv)
{
	setvbuf(stdout, nullptr, _IONBF, 0);
	// A data folder of its own, empty: the instance starts as a new one does, never on the user's Bank
	const auto root = juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("edDrumsScreenshotsData");
	root.deleteRecursively();
	_putenv_s("GEARMULATOR_DATA_ROOT", root.getFullPathName().toRawUTF8());
	const juce::ScopedJuceInitialiser_GUI juce;
	const auto folder = _argc > 1 ? juce::File(juce::String::fromUTF8(_argv[1]))
		: juce::File::getCurrentWorkingDirectory().getChildFile("docs/images");
	folder.createDirectory();

	bool ok = true;
	{
		Processor processor;
		HostTransport transport;
		processor.setRateAndBufferSizeDetails(Rate, Block);
		processor.prepareToPlay(Rate, Block);
		processor.setPlayHead(&transport);
		juce::AudioBuffer<float> buffer(processor.getTotalNumOutputChannels(), Block);
		{
			Editor editor(processor);
			using P = Editor::Page;
			const std::pair<P, const char*> pages[]{{P::Track, "lockstep-track.png"},
				{P::Pattern, "lockstep-pattern.png"}, {P::Mix, "lockstep-mix.png"}, {P::Browse, "lockstep-library.png"}};
			for(const auto& [page, name] : pages)
			{
				editor.showPage(page);
				if(page == P::Browse)
					editor.showBrowseLibrary(3);	// the machines
				play(processor, transport, editor, buffer, 3.0);
				ok = save(editor, folder.getChildFile(name)) && ok;
			}
			const auto shot = [&](const char* _name)
			{
				play(processor, transport, editor, buffer, 3.0);
				ok = save(editor, folder.getChildFile(_name)) && ok;
			};
			editor.showPage(P::Track);
			editor.showFocus(2);	// the filter
			shot("lockstep-focus.png");
			editor.showTiles();
			editor.tick();
			drag(editor, editor.trackPage().machineNameArea().getCentre(), {}, juce::ModifierKeys::leftButtonModifier);
			shot("lockstep-machines.png");
			drag(editor, editor.trackPage().machineNameArea().getCentre(), {}, juce::ModifierKeys::leftButtonModifier);
			editor.showPage(P::Mix);
			editor.showMixFocus(1);	// the reverb
			shot("lockstep-mix-focus.png");
			editor.showMixFocus(MixPage::NoFocus);
			ratchets(editor);
			shot("lockstep-step.png");
			lock(editor);
			shot("lockstep-locks.png");
		}
		processor.setPlayHead(nullptr);
	}
	return ok ? 0 : 1;
}
