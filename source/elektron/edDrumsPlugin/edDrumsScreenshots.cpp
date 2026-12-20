// The README's screenshots, by hand (not in the gate): a new instance as a user gets it (the factory's Kits and
// patterns), its pattern playing on a host's transport at 120 BPM, each page drawn to a PNG once the meters move.
//   edDrumsScreenshots [folder]   (docs/images by default, from the repository's root)

#include <cstdio>

#include "edDrumsEditor.h"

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
		}
		processor.setPlayHead(nullptr);
	}
	return ok ? 0 : 1;
}
