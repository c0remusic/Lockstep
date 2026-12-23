#pragma once

#include <map>
#include <set>
#include <vector>

#include "edDrumsEditorPageHost.h"

// A Track's Locks step by step, which the Track page shows in its tiles' place and the Pattern page in its rows'
// (mockups locks-view.html and locks-pattern.html of .scratch/lockstep-1.1.0): a lane for each value the pattern
// playing locks on the Track shown, five at a time, its 16 steps under the page's own; + LOCK lists the values a lane
// can be added for. One for both pages: a lane added on one is on the other
namespace elektron::drums
{
	class LocksView final
	{
	public:
		static constexpr int Lanes = 5;

		// Where a page has it, in the pages' mm: the first lane's first step, the next step and the next lane; the
		// first lane's name (x, baseline), over its steps or beside them; CLEAR's left; + LOCK (x, baseline), its
		// right end where the names are over the steps
		struct Place
		{
			juce::Rectangle<float> cell;
			float stepPitch = 0, lanePitch = 0;
			juce::Point<float> name;
			bool beside = false;
			float clearX = 0;
			juce::Point<float> add;
		};

		explicit LocksView(PageHost& _host) : m_host(_host) {}

		// Its first lanes, + LOCK's list shut
		void open();
		// + LOCK's list, in the lanes' place
		bool listShown() const { return m_adding; }
		void shutList() { m_adding = false; }
		// How many values the pattern playing locks on the Track shown, and the word that opens the view
		int count() const;
		juce::String word() const;

		juce::String contentKey() const;
		void build(const Place& _place);
		void draw(ui::Painter& _p) const;

		// Areas, for tests: step _i of the page shown on the lane of _parameter (or SampleLock, SampleLayerLock), its
		// CLEAR, + LOCK, the list's entry of _parameter, page _page of lanes; empty where not shown
		juce::Rectangle<int> stepArea(int _parameter, int _i) const;
		juce::Rectangle<int> clearArea(int _parameter) const;
		juce::Rectangle<int> addArea() const;
		juce::Rectangle<int> entryArea(int _parameter) const;
		juce::Rectangle<int> pageArea(int _page) const;

	private:
		// A lane: what it locks, its section, its value as the Track page writes it (no parameter: a sample's)
		struct Line
		{
			int parameter = 0, section = 0;
			ui::Cell cell;
		};
		struct Entry
		{
			int parameter = 0, section = 0;
			juce::String name;
			juce::Rectangle<float> r;
			bool taken = false;
		};
		// What a press on a lane does: draws Locks at the pointer's height, takes them off (Alt), or moves one finely
		// (Shift)
		enum class Gesture { Draw, Erase, Fine };

		int sectionOf(int _parameter) const;
		// The parameters the Track shown locks, and with those of the lanes added, in the sections' order
		std::set<int> locked() const;
		std::vector<int> parameters() const;
		// The lanes added on the Track shown in the pattern playing, and those a Lock was taken off
		std::set<int>& added() const;
		int pages() const { return (static_cast<int>(m_lines.size()) + Lanes - 1) / Lanes; }
		void buildLane(int _row, int _line);
		void buildList();
		void drawLane(ui::Painter& _p, int _row, const Line& _line) const;
		// Where _value (normalised) stands on a lane, 0 its foot, and the value at a height
		static float heightOf(const Line& _line, float _value);
		static float valueAt(const Line& _line, float _height);
		static juce::String textOf(const Line& _line, float _value);
		// PITCH's on a trig with a note of its own, which plays over a Lock: that note is what the lane shows and sets
		bool ownNote(const Line& _line, int _step) const;
		// The step's own value on a lane, normalised, -1 for none
		float valueOf(const Line& _line, int _step) const;
		void set(const Line& _line, int _step, float _value);
		void remove(const Line& _line, int _step);
		juce::Rectangle<float> stepBox(int _row, int _i) const;
		juce::Rectangle<float> clearBox(int _row) const;
		juce::Rectangle<float> addBox() const;
		juce::Rectangle<float> pageBox(int _page) const;
		int rowOf(int _parameter) const;

		PageHost& m_host;
		Place m_place;
		std::vector<Line> m_lines;
		std::vector<Entry> m_entries;
		mutable std::map<int, std::set<int>> m_added;	// by pattern * 16 + Track
		int m_track = -1;		// the Track build laid out
		int m_page = 0;			// the lanes shown, five a page
		int m_show = -1;		// the lane just added, whose page build shows
		bool m_adding = false;
		Gesture m_gesture = Gesture::Draw;
		int m_last = 0;			// the step the drag last set (0-15)
		float m_start = 0;		// Fine: the value at the press
	};
}
