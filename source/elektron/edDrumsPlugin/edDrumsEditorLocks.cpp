#include "edDrumsEditorLocks.h"

#include <algorithm>
#include <cmath>

#include "edDrumsEditorScreen.h"
#include "edDrumsProcessor.h"

namespace elektron::drums
{
	using namespace ui;
	using namespace screen;

	namespace
	{
		constexpr int Sections = 9, SVoice = 0, SLayer = 1;
		const char* const SectionNames[]{"voice", "layer", "filter", "amp", "eq", "drive", "lfo 1", "lfo 2", "sends"};
		// + LOCK's list: ten columns (VOICE takes two where it is long), sixteen rows 26 apart under their section
		constexpr int ListColumns = 10, ListRows = 16;
		constexpr float ListLine = 26;
		constexpr float AddPx = 15, NamePx = 14;
		const juce::Colour TrigBack{0xff1D1D1B}, Back{0xff0E0E0E}, Line0{0xff3A3A38}, TrigLine{0xff5A5A58};

		juce::String addWord(const bool _adding) { return _adding ? "back" : "+ lock"; }
	}

	void LocksView::open()
	{
		m_page = 0;
		m_adding = false;
	}

	int LocksView::sectionOf(const int _parameter) const
	{
		if(isSampleLock(_parameter))
			return _parameter == SampleLock ? SVoice : SLayer;
		return m_host.lockSection(_parameter);
	}

	std::set<int> LocksView::locked() const
	{
		std::set<int> found;
		const auto& p = m_host.pattern();
		const int t = m_host.track();
		for(int s = 0; s < SeqSteps; ++s)
		{
			const auto* locks = p.locks(t, s);
			for(int i = 0; locks && i < p.step(t, s).lockCount; ++i)
				if(sectionOf(locks[i].parameter) >= 0)
					found.insert(locks[i].parameter);
		}
		return found;
	}

	std::set<int>& LocksView::added() const
	{
		return m_added[m_host.drumsProcessor().currentPattern() * SeqTracks + m_host.track()];
	}

	std::vector<int> LocksView::parameters() const
	{
		auto all = locked();
		const auto& more = added();
		all.insert(more.begin(), more.end());
		std::vector<int> sorted(all.begin(), all.end());
		std::stable_sort(sorted.begin(), sorted.end(), [this](const int _a, const int _b)
		{
			return sectionOf(_a) < sectionOf(_b);
		});
		return sorted;
	}

	int LocksView::count() const
	{
		return static_cast<int>(locked().size());
	}

	juce::String LocksView::word() const
	{
		const int n = count();
		return n ? "locks " + juce::String(n) : juce::String("locks");
	}

	juce::String LocksView::contentKey() const
	{
		juce::String key;
		key << m_page << (m_adding ? "+" : "") << "/" << count() << "/";
		for(const int p : parameters())
			key << p << ",";
		return key;
	}

	// ---- the areas ----

	juce::Rectangle<float> LocksView::stepBox(const int _row, const int _i) const
	{
		return m_place.cell.translated(static_cast<float>(_i) * m_place.stepPitch,
			static_cast<float>(_row) * m_place.lanePitch);
	}

	juce::Rectangle<float> LocksView::clearBox(const int _row) const
	{
		return wordHitV25(m_place.clearX, m_place.name.y + static_cast<float>(_row) * m_place.lanePitch,
			Painter::widthV25("clear", 13, 500), 13);
	}

	juce::Rectangle<float> LocksView::addBox() const
	{
		const float w = Painter::widthV25(addWord(m_adding), AddPx, 600);
		return wordHitV25(m_place.beside ? m_place.add.x : m_place.add.x - w, m_place.add.y, w, AddPx);
	}

	juce::Rectangle<float> LocksView::pageBox(const int _page) const
	{
		// After + LOCK beside the steps, before it over them
		const float w = Painter::widthV25(addWord(false), AddPx, 600);
		const float x = m_place.beside ? m_place.add.x + w + v25(14)
			: m_place.add.x - w - v25(14 + 22 * static_cast<float>(pages()));
		return {x + v25(22 * static_cast<float>(_page)), m_place.add.y - v25(13), v25(16), v25(16)};
	}

	int LocksView::rowOf(const int _parameter) const
	{
		for(int r = 0; !m_adding && r < Lanes && m_page * Lanes + r < static_cast<int>(m_lines.size()); ++r)
			if(m_lines[static_cast<size_t>(m_page * Lanes + r)].parameter == _parameter)
				return r;
		return -1;
	}

	juce::Rectangle<int> LocksView::stepArea(const int _parameter, const int _i) const
	{
		const int r = rowOf(_parameter);
		return r < 0 ? juce::Rectangle<int>() : m_host.toPx(stepBox(r, _i));
	}

	juce::Rectangle<int> LocksView::clearArea(const int _parameter) const
	{
		const int r = rowOf(_parameter);
		return r < 0 ? juce::Rectangle<int>() : m_host.toPx(clearBox(r));
	}

	juce::Rectangle<int> LocksView::addArea() const
	{
		return m_host.toPx(addBox());
	}

	juce::Rectangle<int> LocksView::entryArea(const int _parameter) const
	{
		for(const auto& e : m_entries)
			if(e.parameter == _parameter)
				return m_host.toPx(e.r);
		return {};
	}

	juce::Rectangle<int> LocksView::pageArea(const int _page) const
	{
		return m_adding || _page >= pages() || pages() < 2 ? juce::Rectangle<int>() : m_host.toPx(pageBox(_page));
	}

	// ---- a lane's values ----

	float LocksView::heightOf(const Line& _line, const float _value)
	{
		const auto& c = _line.cell;
		if(c.isList())
			return static_cast<float>(juce::jmax(0, c.indexOf(_value)))
				/ static_cast<float>(std::max(1, c.count() - 1));
		const auto [low, high] = c.range();
		return juce::jlimit(0.0f, 1.0f, (_value - low) / (high - low));
	}

	float LocksView::valueAt(const Line& _line, const float _height)
	{
		const auto& c = _line.cell;
		const float h = juce::jlimit(0.0f, 1.0f, _height);
		if(c.isList())
			return c.normalisedOf(juce::roundToInt(h * static_cast<float>(c.count() - 1)));
		const auto [low, high] = c.range();
		return low + h * (high - low);
	}

	juce::String LocksView::textOf(const Line& _line, const float _value)
	{
		const auto text = _line.cell.valueText(_value);
		return _line.cell.isList() ? text.toLowerCase() : text;
	}

	bool LocksView::ownNote(const Line& _line, const int _step) const
	{
		const auto& step = m_host.pattern().step(m_host.track(), _step);
		return _line.cell.format == Cell::Format::Pitch && step.trig && step.note != NoNote;
	}

	float LocksView::valueOf(const Line& _line, const int _step) const
	{
		const auto& pattern = m_host.pattern();
		const int t = m_host.track();
		if(ownNote(_line, _step))
			return _line.cell.parameter->convertTo0to1(static_cast<float>(pattern.step(t, _step).note));
		const auto* lock = lockAt(pattern, t, _step, _line.parameter);
		return lock ? _line.cell.parameter->convertTo0to1(lock->value) : -1;
	}

	void LocksView::set(const Line& _line, const int _step, const float _value)
	{
		const auto& p = *_line.cell.parameter;
		const auto [low, high] = _line.cell.range();
		const float plain = p.getNormalisableRange().snapToLegalValue(
			p.convertFrom0to1(juce::jlimit(low, high, _value)));
		const int t = m_host.track();
		if(ownNote(_line, _step))
		{
			const auto note = static_cast<uint8_t>(juce::roundToInt(plain));
			if(m_host.pattern().step(t, _step).note != note)
				m_host.editPattern([&](Pattern& _p) { _p.step(t, _step).note = note; });
			return;
		}
		if(const auto* lock = lockAt(m_host.pattern(), t, _step, _line.parameter); lock && lock->value == plain)
			return;
		m_host.editPattern([&](Pattern& _p)
		{
			_p.setLock(t, _step, static_cast<uint16_t>(_line.parameter), plain);
		});
	}

	void LocksView::remove(const Line& _line, const int _step)
	{
		const int t = m_host.track();
		const bool note = ownNote(_line, _step);
		if(!note && !lockAt(m_host.pattern(), t, _step, _line.parameter))
			return;
		// Its lane stays, though this was its last Lock
		added().insert(_line.parameter);
		m_host.editPattern([&](Pattern& _p)
		{
			_p.removeLock(t, _step, static_cast<uint16_t>(_line.parameter));
			if(note)
				_p.step(t, _step).note = NoNote;
		});
	}

	// ---- the layout ----

	void LocksView::build(const Place& _place)
	{
		m_place = _place;
		if(m_track != m_host.track())
		{
			m_track = m_host.track();
			open();
		}
		m_lines.clear();
		m_entries.clear();
		std::map<int, std::vector<SoundItem>> items;
		for(const int parameter : parameters())
		{
			Line line;
			line.parameter = parameter;
			line.section = sectionOf(parameter);
			line.cell.name = parameter == SampleLock ? "sample" : "layer sample";
			if(!isSampleLock(parameter))
			{
				auto& own = items[line.section];
				if(own.empty())
					own = m_host.soundItems(line.section);
				auto* p = dynamic_cast<juce::RangedAudioParameter*>(
					m_host.drumsProcessor().getParameters()[parameter]);
				const auto item = std::find_if(own.begin(), own.end(), [p](const SoundItem& _i)
				{
					return _i.parameter == p;
				});
				// A value no section lists, as the host names it without its Track
				line.cell = item != own.end() ? cellOf(*item, {}) : cellOf(p, p->getName(32)
					.fromFirstOccurrenceOf(" ", false, false).toLowerCase(), 0, 0, 0, hue::k, {});
			}
			m_lines.push_back(std::move(line));
		}
		const auto shown = std::find_if(m_lines.begin(), m_lines.end(), [this](const Line& _l)
		{
			return _l.parameter == m_show;
		});
		if(shown != m_lines.end())
			m_page = static_cast<int>(shown - m_lines.begin()) / Lanes;
		m_show = -1;
		m_page = juce::jlimit(0, std::max(0, pages() - 1), m_page);

		Hit add;
		add.r = addBox();
		add.keepsLocks = true;
		add.click = [this] { m_adding = !m_adding; };
		m_host.addHit(std::move(add));
		if(m_adding)
		{
			buildList();
			return;
		}
		for(int p = 0; p < pages() && pages() > 1; ++p)
		{
			Hit dot;
			dot.r = pageBox(p);
			dot.keepsLocks = true;
			dot.click = [this, p] { m_page = p; };
			m_host.addHit(std::move(dot));
		}
		const int rows = std::min(Lanes, static_cast<int>(m_lines.size()) - m_page * Lanes);
		if(rows <= 0)
			return;
		for(int r = 0; r < rows; ++r)
			buildLane(r, m_page * Lanes + r);

		// What the lanes show: the Track's steps with their Locks, its length, its own values
		std::vector<const juce::RangedAudioParameter*> values;
		for(int r = 0; r < rows; ++r)
			if(const auto* p = m_lines[static_cast<size_t>(m_page * Lanes + r)].cell.parameter)
				values.push_back(p);
		const auto all = stepBox(0, 0).getUnion(stepBox(rows - 1, 15)).getUnion(clearBox(0))
			.getUnion({m_place.name.x, m_place.name.y - v25(14), 1, 1});
		m_host.watch(all, [this, values]
		{
			const auto& p = m_host.pattern();
			const int t = m_host.track();
			uint64_t h = static_cast<uint64_t>(p.trackLength[static_cast<size_t>(t)]);
			for(const auto* v : values)
				h = mixFloat(h, v->getValue());
			for(int s = 0; s < SeqSteps; ++s)
			{
				h = hashStep(h, p.step(t, s));
				const auto* locks = p.locks(t, s);
				for(int i = 0; locks && i < p.step(t, s).lockCount; ++i)
					h = mix(mixFloat(mix(h, locks[i].parameter), locks[i].value), locks[i].sample);
			}
			return h;
		});
	}

	void LocksView::buildLane(const int _row, const int _line)
	{
		const auto foot = stepBox(_row, 0);
		const auto heightAt = [foot](const float _y) { return (foot.getBottom() - _y) / foot.getHeight(); };
		const bool sample = m_lines[static_cast<size_t>(_line)].cell.parameter == nullptr;
		for(int i = 0; i < 16; ++i)
		{
			Hit h;
			h.r = stepBox(_row, i).withWidth(m_place.stepPitch);
			h.keepsLocks = true;
			h.cursor = sample ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::CrosshairCursor;
			h.press = [this, _line, i, sample, heightAt]
			{
				const auto& line = m_lines[static_cast<size_t>(_line)];
				const auto& press = m_host.press();
				const int step = m_host.stepPage() * 16 + i;
				m_last = i;
				m_gesture = press.mods.isAltDown() ? Gesture::Erase
					: press.mods.isShiftDown() ? Gesture::Fine : Gesture::Draw;
				if(m_gesture == Gesture::Erase)
					remove(line, step);
				else if(sample)
					return;
				else if(m_gesture == Gesture::Draw)
					set(line, step, valueAt(line, heightAt(press.down.y)));
				else
				{
					const float v = valueOf(line, step);
					m_start = v >= 0 ? v : line.cell.normalised();
				}
			};
			h.drag = [this, _line, i, sample, heightAt](float, float)
			{
				const auto& line = m_lines[static_cast<size_t>(_line)];
				const auto& press = m_host.press();
				const int page = m_host.stepPage() * 16;
				if(m_gesture == Gesture::Fine)
				{
					// The whole range over 1000 px of the mockup's
					if(!sample)
						set(line, page + i, valueAt(line, heightOf(line, m_start)
							+ (press.down.y - press.last.y) / v25(1000)));
					return;
				}
				if(sample && m_gesture == Gesture::Draw)
					return;
				const int to = juce::jlimit(0, 15, static_cast<int>(
					std::floor((press.last.x - m_place.cell.getX()) / m_place.stepPitch)));
				for(int j = std::min(to, m_last); j <= std::max(to, m_last); ++j)
				{
					if(m_gesture == Gesture::Erase)
						remove(line, page + j);
					else
						set(line, page + j, valueAt(line, heightAt(press.last.y)));
				}
				m_last = to;
			};
			if(sample)
				// The Library chooses the step's
				h.click = [this, _line, i]
				{
					if(m_gesture != Gesture::Erase)
						m_host.pickSample({m_host.stepPage() * 16 + i}, m_lines[static_cast<size_t>(_line)].parameter);
				};
			else
			{
				h.doubleClick = [this, _line, i]
				{
					remove(m_lines[static_cast<size_t>(_line)], m_host.stepPage() * 16 + i);
				};
				// A Lock a word or a 127th of its range up or down, as the Track page's values
				h.wheel = [this, _line, i](const int _up)
				{
					const auto& line = m_lines[static_cast<size_t>(_line)];
					const int step = m_host.stepPage() * 16 + i;
					const auto& c = line.cell;
					const float v = valueOf(line, step);
					if(v < 0)
						return;
					set(line, step, c.isList() ? c.normalisedOf(juce::jlimit(0, c.count() - 1, c.indexOf(v) + _up))
						: v + static_cast<float>(_up) / 127);
				};
			}
			m_host.addHit(std::move(h));
		}
		Hit clear;
		clear.r = clearBox(_row);
		clear.keepsLocks = true;
		// A double-click's second press falls on the next lane, moved up
		clear.doubleClick = [] {};
		clear.click = [this, parameter = m_lines[static_cast<size_t>(_line)].parameter]
		{
			added().erase(parameter);
			const int t = m_host.track();
			m_host.editPattern([&](Pattern& _p)
			{
				for(int s = 0; s < SeqSteps; ++s)
					_p.removeLock(t, s, static_cast<uint16_t>(parameter));
			});
		};
		m_host.addHit(std::move(clear));
	}

	void LocksView::buildList()
	{
		// Each section's values that play a Lock, those its machine or its type does not show left out; the samples
		// after VOICE's (the Sampler's alone) and LAYER's
		const auto& processor = m_host.drumsProcessor();
		const int t = m_host.track();
		const float width = 16 * m_place.stepPitch / ListColumns;
		int column = 0;
		for(int s = 0; s < Sections; ++s)
		{
			int row = 0;
			const auto add = [&](const int _parameter, const juce::String& _name)
			{
				if(row == ListRows)
				{
					row = 0;
					++column;
				}
				const juce::Rectangle<float> r{m_place.cell.getX() + static_cast<float>(column) * width,
					m_place.cell.getY() + v25(26 + ListLine * static_cast<float>(row++)), width - v25(8), v25(ListLine)};
				const bool taken = std::any_of(m_lines.begin(), m_lines.end(), [_parameter](const Line& _l)
				{
					return _l.parameter == _parameter;
				});
				m_entries.push_back({_parameter, s, _name, r, taken});
				Hit h;
				h.r = r;
				h.keepsLocks = true;
				h.click = [this, _parameter]
				{
					// One that has its lane shows it
					if(locked().count(_parameter) == 0)
						added().insert(_parameter);
					m_show = _parameter;
					m_adding = false;
				};
				m_host.addHit(std::move(h));
			};
			for(const auto& item : m_host.soundItems(s))
				if(item.visible && !item.off && item.parameter
					&& processor.locks().lockable(item.parameter->getParameterIndex(), t))
					add(item.parameter->getParameterIndex(), item.name);
			if(s == SLayer || (s == SVoice && m_host.trackMachine(t) == Sampler))
				add(s == SVoice ? SampleLock : SampleLayerLock, "sample");
			if(row)
				++column;
		}
	}

	// ---- the drawing ----

	void LocksView::draw(Painter& _p) const
	{
		const auto word = addWord(m_adding);
		const float wordW = Painter::widthV25(word, AddPx, 600);
		const float wordX = m_place.beside ? m_place.add.x : m_place.add.x - wordW;
		_p.textV25(wordX, m_place.add.y, word, AddPx, look::ink, 600);
		if(m_adding)
		{
			_p.rect(wordX, m_place.add.y + v25(3), wordW, v25(1), look::ink);
			int section = -1;
			for(const auto& e : m_entries)
			{
				if(e.section != section)
					_p.textV25(e.r.getX(), e.r.getY() - v25(8), juce::String(SectionNames[e.section]).toUpperCase(),
						NamePx, look::ink, 600);
				section = e.section;
				_p.textV25(e.r.getX(), e.r.getCentreY() + v25Cap(NamePx) / 2, fit(e.name, NamePx, e.r.getWidth()),
					NamePx, e.taken ? familyColour(e.section) : look::ink);
			}
			return;
		}
		for(int p = 0; p < pages() && pages() > 1; ++p)
		{
			const auto d = pageBox(p);
			_p.dot(d.getCentreX(), d.getCentreY(), v25(5), p == m_page ? look::mid : look::black, look::mid, v25(1));
		}
		if(m_lines.empty())
			_p.textV25(m_place.cell.getX(), m_place.cell.getY() + v25(18), "No Lock on this Track yet: + lock adds a row "
				"to draw in", 15, look::mid);
		for(int r = 0; r < Lanes && m_page * Lanes + r < static_cast<int>(m_lines.size()); ++r)
			drawLane(_p, r, m_lines[static_cast<size_t>(m_page * Lanes + r)]);
	}

	void LocksView::drawLane(Painter& _p, const int _row, const Line& _line) const
	{
		// Its name in its family's colour, its section, the Track's own value (or sample); CLEAR; its steps, brighter
		// on a trig: a Lock a bar as high as its value, which is written, dimmer where its step may not play it; where
		// the step locks nothing a line at what plays there, the Track's value in grey, one still held in its colour
		const auto& processor = m_host.drumsProcessor();
		const auto& pattern = m_host.pattern();
		const int t = m_host.track(), page = m_host.stepPage() * 16;
		const int length = pattern.trackLength[static_cast<size_t>(t)];
		const auto colour = familyColour(_line.section);
		const auto* parameter = _line.cell.parameter;
		const auto fileless = [](const juce::String& _name)
		{
			return _name.containsChar('.') ? _name.upToLastOccurrenceOf(".", false, false) : _name;
		};
		const auto own = parameter ? textOf(_line, parameter->getValue())
			: fileless(processor.sampleName(_line.parameter == SampleLock ? t : Processor::layerSlot(t)));
		float x = m_place.name.x, y = m_place.name.y + static_cast<float>(_row) * m_place.lanePitch;
		_p.textV25(m_place.clearX, y, "clear", 13, look::mid);
		_p.textV25(x, y, fit(_line.cell.name, 15, m_place.beside ? m_place.cell.getX() - x : 1000), 15, colour, 600);
		if(m_place.beside)
			y += v25(20);
		else
			x += Painter::widthV25(_line.cell.name, 15, 600) + v25(9);
		const auto section = juce::String(SectionNames[_line.section]);
		_p.textV25(x, y, section, 13, look::mid);
		x += Painter::widthV25(section, 13, 500) + v25(m_place.beside ? 6 : 9);
		if(!m_place.beside)
		{
			_p.textV25(x, y, "track", 13, look::mid);
			x += Painter::widthV25("track", 13, 500) + v25(4);
		}
		_p.textV25(x, y, fit(own, 13, m_place.beside ? m_place.cell.getX() - v25(4) - x : v25(300), 600), 13, look::ink,
			600);

		if(_p.misses(stepBox(_row, 0).getUnion(stepBox(_row, 15))))
			return;
		std::vector<Locks::LaneStep> steps;
		if(parameter)
			steps = processor.locks().lane(pattern, t, _line.parameter, parameter->getValue(),
				[parameter](const float _v) { return parameter->convertTo0to1(_v); });
		const float line = v25(1);
		for(int i = 0; i < 16; ++i)
		{
			const int n = page + i;
			const auto b = stepBox(_row, i);
			const auto& step = pattern.step(t, n);
			const bool trig = step.trig && n < length;
			_p.rect(b.getX(), b.getY(), b.getWidth(), b.getHeight(), trig ? TrigBack : Back, v25(2));
			const auto yOf = [&](const float _v)
			{
				return b.getBottom() - line - (b.getHeight() - 2 * line) * heightOf(_line, _v);
			};
			const auto* lock = parameter ? nullptr : lockAt(pattern, t, n, _line.parameter);
			const float v = parameter ? valueOf(_line, n) : 0;
			if(parameter ? v < 0 : !lock)
			{
				if(parameter && n < length)
				{
					const auto& at = steps[static_cast<size_t>(n)];
					const bool held = at.from != parameter->getValue() || at.to != at.from;
					_p.line(b.getX(), yOf(at.from), b.getRight(), yOf(at.to), held ? colour : trig ? TrigLine : Line0,
						line);
				}
				continue;
			}
			const bool sure = n < length && step.condition.kind == ConditionKind::Always;
			const auto ink = sure ? colour : colour.withAlpha(0.5f);
			const float top = parameter ? std::min(yOf(v), b.getBottom() - v25(2)) : b.getY();
			_p.rect(b.getX(), top, b.getWidth(), b.getBottom() - top, ink, v25(2));
			// Its value over the bar, on its own shadow
			const auto text = fit(parameter ? textOf(_line, v) : fileless(processor.lockSampleName(lock->sample)), 14,
				b.getWidth() - v25(10), 600);
			_p.textV25(b.getX() + v25(6) + line, b.getY() + v25(16) + line, text, 14, look::black, 600);
			_p.textV25(b.getX() + v25(6), b.getY() + v25(16), text, 14, look::ink, 600);
		}
	}
}
