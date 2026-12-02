#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <numeric>

using namespace juce;
#include "Lists.inc"
static const StringArray presets {
#include "Presets.inc"
};
static constexpr const char* names[]{"In","Master","Smooth","Shine","Punch","Tune","Sauce","Out"};
static constexpr int frameSize = 1024, queueSize = 16384;

class Sauce final : public AudioProcessor {
public:
    struct Stereo { float l = 0, r = 0; };
    Sauce() : AudioProcessor(BusesProperties().withInput("Input", AudioChannelSet::stereo(), true)
                                                .withOutput("Output", AudioChannelSet::stereo(), true)),
              state(*this, nullptr, "TheSauce", layout()) {}
    static AudioProcessorValueTreeState::ParameterLayout layout() {
        AudioProcessorValueTreeState::ParameterLayout result;
        for (int i = 0; i < 8; ++i) {
            const bool trim = i == 0 || i == 7;
            result.add(std::make_unique<AudioParameterFloat>(ParameterID(names[i], 1), names[i],
                trim ? NormalisableRange<float>(-24, 24, 0.1f) : NormalisableRange<float>(0, 100, 0.1f), 0.f));
        }
        result.add(std::make_unique<AudioParameterBool>(ParameterID("Bypass", 1), "Visual Bypass", false));
        return result;
    }
    const String getName() const override { return "The Sauce"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const String getProgramName(int) override { return {}; }
    void changeProgramName(int, const String&) override {}
    bool hasEditor() const override { return true; }
    AudioProcessorEditor* createEditor() override;
    AudioProcessorParameter* getBypassParameter() const override { return state.getParameter("Bypass"); }
    bool supportsDoublePrecisionProcessing() const override { return true; }
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        const auto input = b.getMainInputChannelSet();
        return input == b.getMainOutputChannelSet() && (input == AudioChannelSet::mono() || input == AudioChannelSet::stereo());
    }
    void prepareToPlay(double rate, int) override { sampleRate.store(static_cast<float>(rate)); }
    void releaseResources() override {}
    void getStateInformation(MemoryBlock& out) override {
        if (auto xml = state.copyState().createXml()) copyXmlToBinary(*xml, out);
    }
    void setStateInformation(const void* bytes, int size) override {
        if (auto xml = getXmlFromBinary(bytes, size))
            if (xml->hasTagName(state.state.getType())) state.replaceState(ValueTree::fromXml(*xml));
    }
    void processBlock(AudioBuffer<float>& b, MidiBuffer&) override { observe(b); }
    void processBlock(AudioBuffer<double>& b, MidiBuffer&) override { observe(b); }
    void processBlockBypassed(AudioBuffer<float>& b, MidiBuffer&) override { observe(b); }
    void processBlockBypassed(AudioBuffer<double>& b, MidiBuffer&) override { observe(b); }

    AudioProcessorValueTreeState state;
    AbstractFifo fifo{queueSize};
    std::array<Stereo, queueSize> samples{};
    std::atomic<bool> editorOpen{false};
    std::atomic<float> sampleRate{48000}, bpm{120}, beat{-1};
private:
    template<class T> void observe(const AudioBuffer<T>& b) noexcept {
        if (!editorOpen.load(std::memory_order_relaxed) || b.getNumChannels() == 0) return;
        if (auto* playhead = getPlayHead())
            if (const auto position = playhead->getPosition()) {
                if (const auto tempo = position->getBpm()) bpm.store(static_cast<float>(*tempo), std::memory_order_relaxed);
                if (const auto ppq = position->getPpqPosition()) beat.store(static_cast<float>(*ppq), std::memory_order_relaxed);
            }
        const auto* left = b.getReadPointer(0);
        const auto* right = b.getReadPointer(jmin(1, b.getNumChannels() - 1));
        const int count = b.getNumSamples();
        const auto write = fifo.write(count);
        int source = 0;
        write.forEach([&](int index) {
            samples[static_cast<size_t>(index)] = {static_cast<float>(left[source]), static_cast<float>(right[source])};
            ++source;
        });
    }
};

static void drawSpark(Graphics& g, Point<float> centre, float radius, Colour tone, float opacity) {
    Path star;
    star.addStar(centre, 4, radius * .19f, radius);
    g.setColour(tone.withAlpha(jlimit(0.f, 1.f, opacity * .2f)));
    g.fillEllipse(Rectangle<float>(radius * 2.f, radius * 2.f).withCentre(centre));
    g.setColour(tone.interpolatedWith(Colours::white, .68f).withAlpha(jlimit(0.f, 1.f, opacity)));
    g.fillPath(star);
}

#include "PresetArt.inc"

class Skin final : public LookAndFeel_V4 {
public:
    void drawButtonBackground(Graphics& g, Button& b, const Colour& color, bool hovered, bool down) override {
        if (b.getButtonText() == "THE SAUCE") return;
        const auto area = b.getLocalBounds().toFloat().reduced(.5f);
        const auto shade = down ? color.darker(.35f) : hovered ? color.brighter(.20f) : color;
        g.setGradientFill(ColourGradient(shade.brighter(.13f),area.getTopLeft(),shade.darker(.19f),area.getBottomLeft(),false));
        g.fillRoundedRectangle(area, 5.f);
        g.setColour(accent.withAlpha(b.getToggleState() ? .56f : .20f));
        g.drawRoundedRectangle(area,5.f,1.f);
    }
    void drawButtonText(Graphics& g, TextButton& button, bool hovered, bool down) override {
        if (button.getButtonText() == "Bypass") {
            const auto centre = button.getLocalBounds().toFloat().getCentre();
            Path arc;
            arc.addCentredArc(centre.x, centre.y + 1, 7, 7, 0,
                              .66f, MathConstants<float>::twoPi - .66f, true);
            g.setColour(button.getToggleState() ? tone(0xffe69280) : accent);
            g.strokePath(arc, PathStrokeType(1.7f, PathStrokeType::curved, PathStrokeType::rounded));
            g.drawLine(centre.x, centre.y - 9.f, centre.x, centre.y, 1.7f);
        } else if (button.getButtonText() == "THE SAUCE") {
            const auto bounds = button.getLocalBounds().toFloat().reduced(5, 1);
            GlyphArrangement glyphs;
            glyphs.addFittedText(Font(FontOptions("Georgia", 41.f, Font::bold | Font::italic)),
                                 "The Sauce", bounds.getX(), bounds.getY(), bounds.getWidth(), bounds.getHeight(),
                                 Justification::centredLeft, 1);
            Path wordmark;
            glyphs.createPath(wordmark);
            const auto ink = wordmark.getBounds();
            const auto gold = light ? tone(0xff78511d) : tone(0xffdcb568);
            ColourGradient metal(tone(0xfffff3cf), ink.getX(), ink.getY(), gold.darker(.5f), ink.getX(), ink.getBottom(), false);
            metal.addColour(.42, gold);
            metal.addColour(.51, tone(0xffffecc0));
            g.setColour(Colours::black.withAlpha(.37f));
            g.fillPath(wordmark, AffineTransform::translation(1.f, 3.f));
            g.setGradientFill(metal);
            g.fillPath(wordmark);
            if (!bypassed) {
                const float cycle = std::fmod(logoTime, 4.f);
                const float travel = jlimit(0.f, 1.f, cycle / 1.4f);
                const float shineX = ink.getX() - 32.f + (ink.getWidth() + 64.f) * travel;
                ColourGradient sheen(Colours::white.withAlpha(0.f), shineX - 23.f, ink.getY(),
                                    Colours::white.withAlpha(0.f), shineX + 23.f, ink.getY(), false);
                sheen.addColour(.5, Colours::white.withAlpha(.76f));
                g.setGradientFill(sheen);
                g.fillPath(wordmark);
            }
            for (int i = 0; i < 3; ++i) {
                const float x = ink.getX() + ink.getWidth() * (.50f + i * .16f);
                float y = ink.getBottom();
                while (y > ink.getY() && !wordmark.contains(x, y)) y -= .5f;
                if (y < ink.getCentreY()) continue;
                const float t = bypassed ? .25f : std::fmod(logoTime * .68f + i * .27f, 1.f);
                const float length = 2.f + 8.f * t;
                Path drip;
                drip.startNewSubPath(x - 1.7f, y - 1.f);
                drip.cubicTo(x + .2f, y + 2.f, x - 2.7f, y + length, x, y + length);
                drip.cubicTo(x + 2.8f, y + length, x + .8f, y + 3.f, x + 1.7f, y - 1.f);
                drip.closeSubPath();
                g.setGradientFill(ColourGradient(gold.brighter(.55f), x-2, y, gold.darker(.25f), x+1.5f, y+length, false));
                g.fillPath(drip);
            }
        } else {
            LookAndFeel_V4::drawButtonText(g, button, hovered, down);
        }
    }
    Colour accent{0xffdfba77};
    bool light = false, bypassed = false;
    float motion = 0.f, logoTime = 0.f;
    Colour tone(uint32 code) const {
        const Colour colour(code);
        return bypassed ? colour.withSaturation(0.f) : colour;
    }
    Label* createSliderTextBox(Slider& slider) override {
        auto* label = LookAndFeel_V4::createSliderTextBox(slider);
        label->setInterceptsMouseClicks(false, true);
        if (slider.getName() == "In" || slider.getName() == "Out")
            label->setFont(Font(FontOptions(10.f)));
        return label;
    }
    Slider::SliderLayout getSliderLayout(Slider& slider) override {
        const auto area = slider.getLocalBounds();
        return {area, Rectangle<int>(slider.getTextBoxWidth(), slider.getTextBoxHeight()).withCentre(area.getCentre())};
    }
    void drawRotarySlider(Graphics& g, int x, int y, int w, int h, float pos,
                          float start, float end, Slider&) override {
        const Point<float> c{x + w * 0.5f, y + h * 0.5f};
        const float r = jmin(w, h) * 0.42f;
        const float angleSpan = end - start;
        if (pos > 0.f && w > 90) {
            Path sweep;
            sweep.addCentredArc(c.x, c.y, r, r, 0.f, start, start + angleSpan * pos, true);
            const float pulse = .5f + .5f * std::sin(motion * 2.3f + x * .02f);
            g.setColour(accent.withAlpha(pos * (.14f + pulse * .18f)));
            g.strokePath(sweep, PathStrokeType(6.f, PathStrokeType::curved, PathStrokeType::rounded));
            g.setColour(accent.withAlpha(.40f + pos * .36f));
            g.strokePath(sweep, PathStrokeType(1.7f, PathStrokeType::curved, PathStrokeType::rounded));
            const int glints = 1 + static_cast<int>(pos * 5.f);
            for (int j = 0; j < glints; ++j) {
                const float travel = std::fmod(motion * (.15f + pos * .25f) + j * .204f, 1.f);
                const float angle = start + angleSpan * pos * travel;
                const float twinkle = std::pow(.5f + .5f * std::sin(motion * 3 + j * 2.7f), 3.f);
                drawSpark(g, c + Point<float>(std::sin(angle), -std::cos(angle)) * (r + 3.f),
                          2.f + pos * 5.f, accent, pos * twinkle);
            }
        }
        const auto dial = Rectangle<float>(r * 1.65f, r * 1.65f).withCentre(c);
        g.setColour(Colours::black.withAlpha(0.25f));
        g.fillEllipse(dial.translated(0, 4).expanded(2));
        g.setGradientFill(ColourGradient(tone(0xffdec496), dial.getTopLeft(), tone(0xff53412e), dial.getBottomRight(), false));
        g.fillEllipse(dial);
        g.setColour(tone(0xff99918a).withAlpha(0.5f));
        g.drawEllipse(dial, 1);
        ColourGradient face(tone(0xff484039), dial.getTopLeft(), tone(0xff0c0b0e), dial.getBottomRight(), false);
        face.addColour(.45, tone(0xff201b1b));
        face.addColour(.52, tone(0xff39302a));
        g.setGradientFill(face);
        g.fillEllipse(dial.reduced(4));
        g.setColour(tone(0xffd6b78a).withAlpha(.23f));
        g.drawEllipse(dial.reduced(6), .7f);
        for (int i = 0; i <= 28; ++i) {
            const float angle = jmap(i / 28.0f, start, end);
            const auto direction = Point<float>(std::sin(angle), -std::cos(angle));
            g.setColour(i / 28.0f <= pos ? accent : tone(0xff65636a));
            g.drawLine({c + direction * (r - 3), c + direction * r}, 1.3f);
        }
        const float angle = jmap(pos, start, end);
        const auto direction = Point<float>(std::sin(angle), -std::cos(angle));
        g.setColour(accent);
        g.drawLine({c + direction * (r * .49f), c + direction * (r * .72f)}, 2.3f);
    }
};
static const std::array<uint32, 14> palette{0xffdfba77,0xffb38aff,0xff64baff,0xffff6375,0xff54daa3,0xfff68fc1,0xffaaaab2,0xff8079a2,0xffff532d,0xff37b6f4,0xffdb264a,0xff7de7a0,0xffceb67f,0xffffbd80};

class SauceEditor final : public AudioProcessorEditor, private Timer {
public:
    explicit SauceEditor(Sauce& processor) : AudioProcessorEditor(processor), p(processor) {
        setLookAndFeel(&skin);
        skin.setColour(PopupMenu::backgroundColourId, Colour(0xff202127));
        skin.setColour(PopupMenu::textColourId, Colours::whitesmoke);
        skin.setColour(PopupMenu::highlightedBackgroundColourId, Colour(0xff514436));
        canvas.setSize(1120, 680);
        addAndMakeVisible(canvas);
        logo.setButtonText("THE SAUCE");
        logo.setInterceptsMouseClicks(false, false);
        logo.setWantsKeyboardFocus(false);
        canvas.addAndMakeVisible(logo);
        configure(previous, "<", [this] { stepPreset(-1); });
        configure(next, ">", [this] { stepPreset(1); });
        configure(preset, "Init", [this] { browser(); });
        configure(ab, "A / B", [this] {
            const auto current = knobValues();
            if (!abReady) { alternate = current; abReady = true; }
            applyKnobs(alternate);
            alternate = current;
            slotB = !slotB;
        });
        configure(settings, "Settings", [this] { settingsMenu(); });
        configure(power, "Bypass", [this] { writeParameter("Bypass", settingBypass() ? 0.f : 1.f); });
        power.setTooltip("Bypass");
        configure(display, "Visualizer", [this] {
            PopupMenu m;
            entries(m, real, 1, displayMode());
            show(m, display, [this](int id) { if (id) set("display", id - 1); });
        });
        configure(advanced, "Advanced", [this] { advancedMenu(); });
        configure(ai, "AI Master", [this] { beginScan(1); });
        configure(gain, "Auto Gain", [this] { set("gain", !setting("gain")); });
        configure(cal, "Calibrate", [this] { beginScan(2); });
        for (int i = 0; i < 8; ++i) {
            auto& knob = knobs[static_cast<size_t>(i)];
            const auto* id = names[i];
            knob.setName(id);
            knob.setLookAndFeel(&skin);
            knob.setTooltip(id);
            knob.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
            const bool trim = i == 0 || i == 7;
            knob.setTextBoxStyle(Slider::TextBoxBelow, false, trim ? 42 : 64, trim ? 15 : 22);
            knob.setTextValueSuffix(i == 0 || i == 7 ? " dB" : "%");
            knob.setDoubleClickReturnValue(true, 0);
            knob.manual = [&knob] { knob.showTextBox(); };
            attachments[static_cast<size_t>(i)] = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state, id, knob);
            canvas.addAndMakeVisible(knob);
        }
        spectro.clear(spectro.getBounds(), Colours::black);
        setResizable(true, true);
        setResizeLimits(840, 510, 2240, 1360);
        if (auto* limits = getConstrainer()) limits->setFixedAspectRatio(1120.0 / 680.0);
        selectScale(setting("scale", 100));
        p.editorOpen.store(true);
        startTimerHz(60);
    }
    ~SauceEditor() override {
        stopTimer();
        p.editorOpen.store(false);
        PopupMenu::dismissAllActiveMenus();
        for (auto& knob : knobs) knob.setLookAndFeel(nullptr);
        setLookAndFeel(nullptr);
    }
    void resized() override {
        canvas.setTransform(AffineTransform::scale(getWidth() / 1120.f));
        logo.setBounds(26, 10, 245, 62);
        previous.setBounds(365, 26, 32, 32);
        preset.setBounds(402, 26, 248, 32);
        next.setBounds(655, 26, 32, 32);
        ab.setBounds(699, 26, 53, 32);
        advanced.setBounds(854, 26, 90, 32);
        settings.setBounds(950, 26, 84, 32);
        power.setBounds(1044, 24, 47, 36);
        display.setBounds(42, 107, 234, 29);
        for (int i = 1; i <= 6; ++i)
            knobs[static_cast<size_t>(i)].setBounds(92 + (i - 1) * 170, 438, 133, 114);
        knobs[0].setBounds(904, 589, 72, 65);
        knobs[7].setBounds(1000, 589, 72, 65);
        TextButton* utilities[]{&ai, &gain, &cal};
        for (int i = 0; i < 3; ++i)
            utilities[i]->setBounds(33 + i * 142, 615, 128, 32);
    }
    void paint(Graphics& g) override {
        g.addTransform(AffineTransform::scale(getWidth() / 1120.f));
        const auto ink = skin.light ? skin.tone(0xff222027) : skin.tone(0xffece8e1);
        const auto muted = skin.light ? skin.tone(0xff635956) : skin.tone(0xffaaa4ac);
        const auto accent = skin.accent;
        const auto base = skin.light ? skin.tone(0xffe7e2db) : skin.tone(0xff1c1a1c);
        const auto edge = skin.light ? skin.tone(0xffb8afa4) : skin.tone(0xff3b373c);
        g.fillAll(base.darker(.17f));
        g.setGradientFill(ColourGradient(base.brighter(.08f), 0, 0, base.darker(.45f), 0, 680, false));
        g.fillRect(0, 0, 1120, 680);
        const auto chassis = Rectangle<float>(8.f, 8.f, 1104.f, 664.f);
        ColourGradient bevel(accent.withAlpha(.42f), chassis.getTopLeft(), accent.withAlpha(.13f), chassis.getBottomRight(), false);
        bevel.addColour(.48, accent.withAlpha(.04f));
        bevel.addColour(.84, accent.withAlpha(.24f));
        g.setGradientFill(bevel);
        g.drawRoundedRectangle(chassis, 15.f, 1.25f);
        g.setColour(edge.withAlpha(.68f));
        g.drawRoundedRectangle(chassis.reduced(3.f), 12.f, .7f);
        ColourGradient fascia(accent.withAlpha(.13f), 25.f, 15.f, accent.withAlpha(0.f), 520.f, 78.f, false);
        fascia.addColour(.29, accent.withAlpha(.035f));
        g.setGradientFill(fascia);
        g.fillRoundedRectangle(Rectangle<float>(24.f, 14.f, 1072.f, 60.f), 9.f);
        const Rectangle<float> deck(26.f, 438.f, 1068.f, 145.f);
        ColourGradient enamel(base.brighter(.06f), deck.getTopLeft(), base.darker(.43f), deck.getBottomRight(), false);
        enamel.addColour(.48, base.darker(.22f));
        g.setGradientFill(enamel);
        g.fillRoundedRectangle(deck, 10.f);
        g.setGradientFill(ColourGradient(accent.withAlpha(.26f), deck.getTopLeft(), edge.withAlpha(.60f), deck.getBottomRight(), false));
        g.drawRoundedRectangle(deck, 10.f, 1.f);
        g.setColour(edge); g.drawHorizontalLine(79, 27, 1093);
        const Rectangle<float> panel{26, 90, 1068, 342};
        const auto screen = skin.light ? skin.tone(0xffede9e3) : skin.tone(0xff0c0d12);
        ColourGradient glass(screen.brighter(.10f), panel.getTopLeft(), screen.darker(.28f), panel.getBottomRight(), false);
        glass.addColour(.56, screen);
        g.setGradientFill(glass); g.fillRoundedRectangle(panel, 14);
        g.setGradientFill(ColourGradient(accent.withAlpha(.62f), panel.getTopLeft(), edge, panel.getBottomRight(), false));
        g.drawRoundedRectangle(panel, 14, 1.25f);
        g.setColour(accent.withAlpha(.12f)); g.drawRoundedRectangle(panel.reduced(3), 12, 1);
        const auto visualKnobs = knobValues();
        const float drive = std::accumulate(visualKnobs.begin() + 1, visualKnobs.begin() + 7, 0.f) / 600.f;
        const auto centre = Point<float>(560.f, 250.f);
        for (int ring = 0; ring < 6; ++ring) {
            const float width = 530.f + ring * 113.f;
            const float height = 205.f + ring * 69.f;
            Path orbit;
            orbit.addEllipse(-width * .5f, -height * .5f, width, height);
            orbit.applyTransform(AffineTransform::rotation(.20f * std::sin(phase * .36f + ring * .86f))
                                                    .translated(centre.x, centre.y));
            ColourGradient trail(accent.withAlpha(0.f), 50.f, 104.f, accent.withAlpha(0.f), 1070.f, 495.f, false);
            trail.addColour(.32, accent.withAlpha(.07f + drive * .13f));
            trail.addColour(.61, accent.withAlpha(.16f + drive * .18f));
            g.setGradientFill(trail);
            g.strokePath(orbit, PathStrokeType(ring % 3 == 0 ? 1.3f : .7f));
        }
        for (int i = 0; i < 28; ++i) {
            const float angle = i * 2.39996f + phase * (.10f + drive * .15f);
            const auto star = centre.translated(std::cos(angle) * (230.f + i * 9.7f),
                                                std::sin(angle) * (115.f + i * 6.9f));
            const float glint = std::pow(.5f + .5f * std::sin(phase * 2.f + i * 1.7f), 5.f);
            drawSpark(g, star, 1.5f + glint * (3.f + drive * 5.f), accent, glint * (.42f + drive * .45f));
        }
        for (const auto& inset : {Rectangle<float>(35, 142, 253, 278), Rectangle<float>(824, 142, 260, 278)}) {
            ColourGradient smokedGlass(screen.darker(.14f).withAlpha(.89f), inset.getTopLeft(),
                                      screen.darker(.45f).withAlpha(.76f), inset.getBottomRight(), false);
            g.setGradientFill(smokedGlass);
            g.fillRoundedRectangle(inset, 8.f);
            g.setColour(accent.withAlpha(.17f));
            g.drawRoundedRectangle(inset, 8.f, .85f);
        }
        const Rectangle<float> plot{43, 173, 237, 165};
        text(g, "SIGNAL ANALYSIS", {43, 150, 235, 20}, 11, muted);
        graph(g, plot, accent, muted, screen);
        meters(g, {44, 350, 235, 65}, accent, muted);
        const auto& props = visualKnobs;
        const int activePreset = setting("preset");
        const float swing = activePreset == 28 || activePreset == 23 ? std::sin(presetSeconds * MathConstants<float>::pi) * 82.f : 0.f;
        if (activePreset == 29) {
            constexpr float scale = 7.f;
            pixelCore.clear(pixelCore.getBounds(), Colours::transparentBlack);
            {
                Graphics pixels(pixelCore);
                pixels.addTransform(AffineTransform::translation(-290.f, -94.f).scaled(1.f / scale));
                orb(pixels, {560.f, 250.f}, accent, props);
            }
            Graphics::ScopedSaveState nearest(g);
            g.setImageResamplingQuality(Graphics::lowResamplingQuality);
            g.drawImage(pixelCore, Rectangle<float>(290.f, 94.f, pixelCore.getWidth() * scale, pixelCore.getHeight() * scale));
        } else {
            orb(g, {560.f + swing, 250.f}, accent, props);
        }
        if (!skin.bypassed)
            presetArt::draw(g, presetArt::style(activePreset).scene, presetSeconds, accent);
        text(g, "SIGNAL METRICS", {836, 150, 236, 20}, 11, muted);
        const auto db = [](float level) {
            return level > 0.f ? String(Decibels::gainToDecibels(level, -120.f), 1) + " dBFS"
                               : String::fromUTF8("-inf dBFS");
        };
        const StringArray labels{"Peak L", "Peak R", "RMS L", "RMS R", "Stereo correlation", "Sample rate"};
        const StringArray values{db(peak[0]), db(peak[1]), db(rms[0]), db(rms[1]),
                                 rms[0] > 0 && rms[1] > 0 ? String(correlation, 2) : String("-"),
                                 String(p.sampleRate.load() / 1000.f, 1) + " kHz"};
        for (int i = 0; i < labels.size(); ++i) {
            const float row = 177.f + i * 34.f;
            text(g, labels[i], {836, row, 139, 16}, 12, ink);
            text(g, values[i], {958, row, 114, 16}, 12, muted, Justification::centredRight);
            g.setColour(edge);
            g.fillRect(836.f, row + 20.f, 236.f, 1.f);
        }
        const float intensity = drive;
        g.setColour(edge);
        g.drawHorizontalLine(594, 29, 865);
        g.setGradientFill(ColourGradient(accent.withAlpha(.12f + intensity * .4f), 33, 594, accent.withAlpha(0.f), 860, 594, false));
        g.fillRect(33.f, 594.f, 827.f, 1.f);
        for (int i = 1; i <= 6; ++i)
            text(g, String(names[i]).toUpperCase(), {92.f + (i - 1) * 170, 554, 133, 18}, 13, ink, Justification::centred);
        text(g, "IN", {904, 657, 72, 17}, 11, muted, Justification::centred);
        text(g, "OUT", {1000, 657, 72, 17}, 11, muted, Justification::centred);
        text(g, status(), {33, 653, 825, 18}, 11, muted);
        for (int i = 0; i < 7; ++i) {
            const float sweep = .5f + .5f * std::sin(phase * .94f - i * .84f);
            drawSpark(g, {82.f + i * 122.f, 594.f}, 1.f + intensity * 3.5f, accent, sweep * intensity * .85f);
        }
    }
    void paintOverChildren(Graphics& g) override {
        if (skin.bypassed) g.fillAll(Colours::black.withAlpha(.24f));
    }
private:
    struct Knob : Slider {
        std::function<void()> manual;
        void mouseDown(const MouseEvent& e) override {
            if (e.mods.isPopupMenu()) { if (manual) manual(); return; }
            setMouseDragSensitivity(e.mods.isShiftDown() ? 820 : 240);
            Slider::mouseDown(e);
        }
    };
    Sauce& p;
    Component canvas;
    Skin skin;
    TooltipWindow tooltips{this, 520};
    std::array<Knob, 8> knobs;
    std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,8> attachments;
    TextButton logo, previous, next, preset, ab, settings, power, display, advanced;
    TextButton ai, gain, cal;
    std::array<float,8> alternate{};
    bool slotB = false, abReady = false;
    static constexpr int fps = 60;
    int scan = 0, analysisTicks = 0;
    double scanStart = 0, statusUntil = 0;
    String message;
    Random rng;
    float phase = 0, correlation = 0;
    std::array<float, 2> peak{}, rms{}, vu{};
    std::array<Sauce::Stereo, frameSize> frame{}, window{};
    int frameWrite = 0;
    dsp::FFT fft{10};
    dsp::WindowingFunction<float> hann{frameSize, dsp::WindowingFunction<float>::hann};
    std::array<float, frameSize * 2> frequency{};
    Image pixelCore{Image::ARGB, 76, 49, true, SoftwareImageType{}};
    float presetSeconds = 0.f;
    int animatedPreset = -1;
    Image spectro{Image::RGB, 225, 100, true};

    int setting(Identifier id, int fallback = 0) const { return static_cast<int>(p.state.state.getProperty(id, fallback)); }
    void set(Identifier id, int value) { p.state.state.setProperty(id, value, nullptr); }
    int displayMode() const { const int id = setting("display"); return isPositiveAndBelow(id, real.size()) ? id : 0; }
    bool settingBypass() const { return p.state.getRawParameterValue("Bypass")->load() > .5f; }
    std::array<float, 8> knobValues() const {
        std::array<float, 8> result{};
        for (int i = 0; i < 8; ++i) result[static_cast<size_t>(i)] = p.state.getRawParameterValue(names[i])->load();
        return result;
    }
    void writeParameter(const String& id, float value) {
        auto* parameter = p.state.getParameter(id);
        parameter->beginChangeGesture();
        parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
        parameter->endChangeGesture();
    }
    void applyKnobs(const std::array<float,8>& values) {
        for (int i = 0; i < 8; ++i) writeParameter(names[i], values[static_cast<size_t>(i)]);
    }
    void configure(TextButton& button, const String& label, std::function<void()> action) {
        button.setButtonText(label);
        button.onClick = std::move(action);
        canvas.addAndMakeVisible(button);
    }
    static void text(Graphics& g, const String& value, Rectangle<float> bounds, float size, Colour colour,
                     Justification align = Justification::centredLeft) {
        g.setColour(colour);
        g.setFont(Font(FontOptions(size)));
        g.drawFittedText(value, bounds.toNearestInt(), align, 1, .75f);
    }
    void show(PopupMenu& menu, Component& anchor, std::function<void(int)> callback) {
        menu.setLookAndFeel(&skin);
        menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&anchor),
            [self = Component::SafePointer<SauceEditor>(this), callback = std::move(callback)](int id) {
                if (self != nullptr) callback(id);
            });
    }
    static void entries(PopupMenu& menu, const StringArray& values, int offset, int active) {
        for (int i = 0; i < values.size(); ++i) menu.addItem(offset + i, values[i], true, i == active);
    }
    void notify(const String& body) {
        message = body;
        statusUntil = Time::getMillisecondCounterHiRes() + 5000;
    }
    void selectScale(int scale) { setSize(1120 * scale / 100, 680 * scale / 100); }
    String status() const;
    void graph(Graphics&, Rectangle<float>, Colour, Colour, Colour);
    void meters(Graphics&, Rectangle<float>, Colour, Colour);
    void orb(Graphics&, Point<float>, Colour, const std::array<float,8>&);
    void timerCallback() override;
    void analyse();
    void browser();
    void selectPreset(int);
    void stepPreset(int);
    void randomize(int);
    void advancedMenu();
    void settingsMenu();
    void beginScan(int);
};

void SauceEditor::timerCallback() {
    const bool bypassed = settingBypass();
    if (bypassed != skin.bypassed) {
        skin.bypassed = bypassed;
        p.editorOpen.store(!bypassed, std::memory_order_relaxed);
        startTimerHz(bypassed ? 15 : fps);
        if (bypassed) scan = 0;
    }
    const int currentPreset = setting("preset");
    if (currentPreset != animatedPreset) {
        animatedPreset = currentPreset;
        presetSeconds = 0.f;
    }
    if (!bypassed) {
        presetSeconds = std::fmod(presetSeconds + 1.f / fps, 8.f);
        phase += (setting("preset") == 6 ? .7f : 2.f) / fps;
        skin.logoTime += 1.f / fps;
        if (++analysisTicks >= jmax(1, fps / jmax(1, setting("refresh", 30)))) {
            analysisTicks = 0;
            analyse();
        }
    }
    const int index = setting("preset");
    const auto caption = isPositiveAndBelow(index, presets.size()) ? presets[index] : String("Presets");
    preset.setButtonText(caption);
    ab.setButtonText(slotB ? "B / A" : "A / B");
    display.setButtonText(real[displayMode()]);
    gain.setToggleState(setting("gain") != 0, dontSendNotification);
    power.setToggleState(bypassed, dontSendNotification);
    skin.light = setting("light") != 0;
    skin.motion = phase;
    skin.accent = Colour(palette[static_cast<size_t>(jlimit(0, static_cast<int>(palette.size()) - 1, setting("accent")))]);
    if (bypassed) skin.accent = Colour(0xff969696);
    for (auto* button : {&logo,&previous,&next,&preset,&ab,&settings,&power,
                         &display,&advanced,&ai,&gain,&cal}) {
        button->setColour(TextButton::buttonColourId, skin.light ? skin.tone(0xffded7cc) : skin.tone(0xff25262e));
        button->setColour(TextButton::buttonOnColourId, skin.accent.withMultipliedBrightness(.55f));
        button->setColour(TextButton::textColourOffId, skin.light ? skin.tone(0xff24202a) : skin.tone(0xffe7e1db));
        button->setColour(TextButton::textColourOnId, Colours::white);
    }
    for (auto& knob : knobs) {
        knob.setColour(Slider::textBoxTextColourId, skin.tone(0xfff6e8d4));
        knob.setColour(Slider::textBoxOutlineColourId, Colours::transparentBlack);
        knob.repaint();
    }
    const auto elapsed = Time::getMillisecondCounterHiRes() - scanStart;
    if (scan && elapsed >= 2900) {
        if (scan == 1) { randomize(2); notify("Visual settings updated"); }
        else notify("Visual calibration complete");
        scan = 0;
    }
    repaint();
}

void SauceEditor::analyse() {
    int count = 0;
    std::array<float, 2> blockPeak{};
    const auto read = p.fifo.read(p.fifo.getNumReady());
    read.forEach([&](int index) {
        auto s = p.samples[static_cast<size_t>(index)];
        if (!std::isfinite(s.l)) s.l = 0;
        if (!std::isfinite(s.r)) s.r = 0;
        frame[static_cast<size_t>(frameWrite)] = s;
        frameWrite = (frameWrite + 1) % frameSize;
        blockPeak[0] = jmax(blockPeak[0], std::abs(s.l));
        blockPeak[1] = jmax(blockPeak[1], std::abs(s.r));
        ++count;
    });
    double ll = 0, rr = 0, lr = 0;
    for (int i = 0; i < frameSize; ++i) {
        const auto s = count ? frame[static_cast<size_t>((frameWrite + i) % frameSize)] : Sauce::Stereo{};
        window[static_cast<size_t>(i)] = s;
        frequency[static_cast<size_t>(i)] = (s.l + s.r) * .5f;
        ll += static_cast<double>(s.l) * s.l;
        rr += static_cast<double>(s.r) * s.r;
        lr += static_cast<double>(s.l) * s.r;
    }
    correlation = ll * rr > 0 ? static_cast<float>(lr / std::sqrt(ll * rr)) : 0.f;
    const float energies[]{static_cast<float>(std::sqrt(ll / frameSize)), static_cast<float>(std::sqrt(rr / frameSize))};
    for (size_t i = 0; i < 2; ++i) {
        peak[i] = jmax(blockPeak[i], peak[i] * .84f);
        rms[i] = energies[i];
        vu[i] += (energies[i] - vu[i]) * .13f;
    }
    hann.multiplyWithWindowingTable(frequency.data(), frameSize);
    fft.performFrequencyOnlyForwardTransform(frequency.data());
    if (displayMode() == 4) {
        spectro.moveImageSection(0, 0, 1, 0, spectro.getWidth() - 1, spectro.getHeight());
        for (int y = 0; y < spectro.getHeight(); ++y) {
            const auto k = static_cast<size_t>(jlimit(1, 511, roundToInt(std::pow(512.f, 1.f - y / 100.f))));
            const float level = jlimit(0.f, 1.f, (Decibels::gainToDecibels(frequency[k] / 256.f, -90.f) + 90.f) / 90.f);
            spectro.setPixelAt(spectro.getWidth() - 1, y, Colours::black.interpolatedWith(skin.accent, level));
        }
    }
}

void SauceEditor::graph(Graphics& g, Rectangle<float> b, Colour accent, Colour ink, Colour bg) {
    const int mode = displayMode();
    const float sensitivity = setting("sensitivity", 100) / 100.f;
    g.setColour(bg.darker(.15f)); g.fillRoundedRectangle(b, 5);
    g.setColour(ink.withAlpha(.20f)); g.drawRoundedRectangle(b, 5, 1);
    for (int i = 1; i < 6; ++i) {
        const float x = b.getX() + b.getWidth() * i / 6;
        g.drawVerticalLine(roundToInt(x), b.getY(), b.getBottom());
        const float y = b.getY() + b.getHeight() * i / 6;
        g.drawHorizontalLine(roundToInt(y), b.getX(), b.getRight());
    }
    if (mode == 4) { g.drawImage(spectro, b.reduced(2)); return; }
    if (mode == 3 || (mode >= 5 && mode <= 8)) {
        const auto& level = mode == 7 ? vu : mode == 6 ? rms : peak;
        const int channels = mode == 8 ? 4 : (mode == 3 ? 1 : 2);
        for (int i = 0; i < channels; ++i) {
            auto bar = Rectangle<float>(b.getX() + 12, b.getY() + 23 + i * 31, b.getWidth() - 24, 9);
            const float db = Decibels::gainToDecibels(level[static_cast<size_t>(i % 2)], -60.f);
            const float fill = mode == 3 ? (correlation + 1) * .5f : jlimit(0.f, 1.f, (db + 60) / 60);
            g.setColour(accent.withAlpha(.16f)); g.fillRoundedRectangle(bar, 3);
            g.setColour(accent); g.fillRoundedRectangle(bar.withWidth(bar.getWidth() * fill), 3);
            text(g, mode == 3 ? String(correlation, 3) + " correlation" : String(i % 2 == 0 ? "L   " : "R   ") + String(db, 1) + " dB",
                 bar.translated(0, -16).withHeight(15), 10, ink);
        }
        return;
    }
    Path path;
    for (int i = 0; i < 225; ++i) {
        const float u = i / 224.f;
        float x = b.getX() + u * b.getWidth(), y = .5f;
        if (mode == 0) {
            const float hz = 20.f * std::pow(jmin(20000.f, p.sampleRate.load() * .5f) / 20.f, u);
            const auto k = static_cast<size_t>(jlimit(1, 511, roundToInt(hz * frameSize / p.sampleRate.load())));
            y = 1.f - (Decibels::gainToDecibels(frequency[k] * sensitivity / 256.f, -90.f) + 90.f) / 90.f;
        } else if (mode == 1) {
            y -= .48f * window[static_cast<size_t>(i * 4)].l * sensitivity;
        } else {
            const auto sample = window[static_cast<size_t>(i * 4)];
            x = b.getCentreX() + (sample.l - sample.r) * b.getHeight() * .23f * sensitivity;
            y -= (sample.l + sample.r) * .23f * sensitivity;
        }
        const Point<float> pt{jlimit(b.getX(), b.getRight(), x), b.getY() + b.getHeight() * jlimit(.02f, .98f, y)};
        if (i == 0) path.startNewSubPath(pt); else path.lineTo(pt);
    }
    g.setColour(accent.withAlpha(.18f)); g.strokePath(path, PathStrokeType(4));
    g.setColour(accent); g.strokePath(path, PathStrokeType(1.3f));
}
void SauceEditor::meters(Graphics& g, Rectangle<float> b, Colour accent, Colour ink) {
    for (int i = 0; i < 4; ++i) {
        const float y = b.getY() + i * 15;
        const auto channel = static_cast<size_t>(i % 2);
        const float db = Decibels::gainToDecibels(peak[channel], -60.f);
        text(g, String(i < 2 ? "IN " : "OUT ") + (channel == 0 ? "L" : "R"), {b.getX(),y,44,13}, 10, ink);
        const Rectangle<float> rail{b.getX() + 47, y + 5, 135, 4};
        g.setColour(ink.withAlpha(.25f)); g.fillRoundedRectangle(rail, 2);
        g.setColour(accent); g.fillRoundedRectangle(rail.withWidth(rail.getWidth() * jlimit(0.f, 1.f, (db + 60) / 60)), 2);
        text(g, db <= -60 ? "-inf" : String(db, 1) + " dB", {b.getX()+185,y,50,13}, 10, ink, Justification::centredRight);
    }
}
void SauceEditor::orb(Graphics& g, Point<float> c, Colour accent, const std::array<float,8>& k) {
    const int index = setting("preset");
    const float time = phase * (index == 25 ? -1.f : 1.f);
    const float master = k[1] / 100, smooth = k[2] / 100, shine = k[3] / 100;
    const float punch = k[4] / 100, tune = k[5] / 100, sauce = k[6] / 100;
    const float bass = jlimit(0.f, 1.f, (frequency[1] + frequency[2] + frequency[3]) / 110.f);
    const float sparkle = jlimit(0.f, .4f, frequency[120] * .1f);
    const float beatPosition = p.beat.load();
    const float beatPulse = index == 8 && !skin.bypassed ? std::pow(.5f + .5f * std::cos(MathConstants<float>::twoPi *
                                (beatPosition >= 0 ? beatPosition : time * p.bpm.load() / 120)), 12.f) : 0.f;
    const float drive = (master + smooth + shine + punch + tune + sauce) / 6.f;
    const float r = 123.f + 8.f * master + (4.f + 11.f * punch + (index == 10 ? 12.f : 0.f)) * bass + 7.f * beatPulse;
    const int toggleCount = BigInteger(setting("toggles")).countNumberOfSetBits();
    const float glow = jlimit(.08f, .76f, (index == 7 ? .13f : .29f) + .2f * shine + .16f * drive + .007f * toggleCount + (setting("gain") ? .09f : 0.f));
    const bool overload = std::all_of(k.begin()+1, k.begin()+7, [](float value) { return value >= 100; });
    if (overload && !skin.bypassed && presetArt::style(index).accent < 0) accent = Colour::fromHSV(phase * .18f - std::floor(phase * .18f), .55f, 1.f, 1.f);
    const auto ivory = accent.interpolatedWith(skin.tone(0xfffff8e8), .9f);
    const auto shadow = accent.interpolatedWith(skin.tone(0xff0f080d), .84f);
    Graphics::ScopedSaveState clip(g);
    g.reduceClipRegion(Rectangle<int>(282, 91, 554, 353));
    const Rectangle<float> aura{c.x - 256.f, c.y - 177.f, 512.f, 354.f};
    ColourGradient atmosphere(accent.withAlpha(glow), c.translated(0, 22), accent.withAlpha(0.f), c.translated(244, 0), true);
    atmosphere.addColour(.49, accent.withAlpha(glow * .35f));
    g.setGradientFill(atmosphere);
    g.fillEllipse(aura);

    const auto outerOrbit = [&](int count, bool foreground) {
        for (int i = 0; i < count; ++i) {
            const float radius = r + 26.f + i * 9.f;
            const float tilt = .30f + i * .026f;
            const float rotation = .33f * std::sin(time * (.26f + tune * .20f) + i * 1.87f);
            Path orbit;
            const float arcStart = foreground ? MathConstants<float>::halfPi : -MathConstants<float>::halfPi;
            orbit.addArc(-radius, -radius * tilt, 2 * radius, 2 * radius * tilt,
                         arcStart, arcStart + MathConstants<float>::pi, true);
            orbit.applyTransform(AffineTransform::rotation(rotation).translated(c.x, c.y));
            const auto edge = c.translated(radius, radius * tilt);
            ColourGradient ring(accent.withAlpha(0.f), c.translated(-radius, -radius * tilt),
                                accent.withAlpha(.10f), edge, false);
            ring.addColour(.33, accent.withAlpha(.24f + drive * .16f));
            ring.addColour(.58, ivory.withAlpha(.56f + drive * .36f));
            ring.addColour(.68, accent.withAlpha(.12f));
            g.setGradientFill(ring);
            g.strokePath(orbit, PathStrokeType(i % 3 == 0 ? 1.6f : .85f));
        }
    };

    const int rings = 4 + static_cast<int>(drive * 4.f) + setting("core") % 2;
    outerOrbit(rings, false);

    const float horizontalStretch = 1.29f;
    Path gold;
    for (int i = 0; i <= 144; ++i) {
        const float theta = i * MathConstants<float>::twoPi / 144.f;
        const float liquid = 1.f + .060f * std::sin(theta * 3.f + time * (.72f + tune * .48f))
                                 + (.047f - smooth * .025f) * std::sin(theta * 7.f - time * .74f);
        const float lower = jmax(0.f, std::sin(theta));
        const float drip = std::pow(lower, 4.f) * (5.f + 16.f * sauce) *
                           std::pow(.5f + .5f * std::cos(theta * 9.f - time * .68f), 4.f);
        const Point<float> point{c.x + std::cos(theta) * r * liquid * horizontalStretch,
                                 c.y + std::sin(theta) * r * liquid + drip};
        if (i == 0) gold.startNewSubPath(point); else gold.lineTo(point);
    }
    gold.closeSubPath();
    ColourGradient alloy(ivory, c.translated(-r * .62f, -r * .86f), shadow, c.translated(r * .58f, r * .97f), false);
    alloy.addColour(.20, accent.brighter(.22f));
    alloy.addColour(.45, shadow);
    alloy.addColour(.49, shadow.darker(.37f));
    alloy.addColour(.53, accent.darker(.28f));
    alloy.addColour(.56, accent.brighter(.32f));
    alloy.addColour(.71, ivory);
    alloy.addColour(.76, accent.brighter(.24f));
    alloy.addColour(.84, accent.darker(.45f));
    g.setGradientFill(alloy);
    g.fillPath(gold);

    {
        Graphics::ScopedSaveState surface(g);
        g.reduceClipRegion(gold);
        for (int band = 0; band < 13; ++band) {
            Path ribbon;
            const float spread = 2.5f + (band % 4) * 1.65f;
            const auto yAt = [&](float x) {
                return c.y - r * 1.33f + band * r * .23f
                       + std::sin(x * 4.f + time * (.69f + drive) + band * .43f) * (15.f + 19.f * drive)
                       + std::cos(x * (3.1f + tune) - band * .28f - time * .56f) * 24.f;
            };
            for (int sample = 0; sample <= 56; ++sample) {
                const float u = sample / 56.f;
                const Point<float> pt{c.x - r * 1.23f * horizontalStretch + u * r * 2.46f * horizontalStretch, yAt(u)};
                if (sample == 0) ribbon.startNewSubPath(pt); else ribbon.lineTo(pt);
            }
            for (int sample = 56; sample >= 0; --sample) {
                const float u = sample / 56.f;
                ribbon.lineTo(c.x - r * 1.23f * horizontalStretch + u * r * 2.46f * horizontalStretch, yAt(u) + spread * (1.f + .8f * std::sin(u * 6.f + time)));
            }
            ribbon.closeSubPath();
            ColourGradient light(shadow.withAlpha(.12f), c.translated(-r, -r),
                                 shadow.withAlpha(.78f), c.translated(r, r), false);
            light.addColour(.33, ivory.withAlpha(.56f + shine * .29f));
            light.addColour(.44, accent.withAlpha(.8f));
            light.addColour(.57, shadow.withAlpha(.84f));
            light.addColour(.77, ivory.withAlpha(.62f));
            g.setGradientFill(light);
            g.fillPath(ribbon);
        }
        const auto glare = c.translated(-r * .32f + std::sin(time * .58f) * 20.f, -r * .55f);
        g.setGradientFill(ColourGradient(ivory.withAlpha(.76f + shine * .19f), glare, ivory.withAlpha(0.f), glare.translated(80.f, 0), true));
        g.fillEllipse(Rectangle<float>(160.f, 140.f).withCentre(glare));
    }
    g.setColour(accent.withAlpha(.13f));
    g.strokePath(gold, PathStrokeType(5.5f));
    g.setGradientFill(ColourGradient(ivory.withAlpha(.85f), c.translated(-r, -r),
                                    accent.withAlpha(.44f), c.translated(r, r), false));
    g.strokePath(gold, PathStrokeType(1.4f));
    outerOrbit(rings, true);

    const int particles = 38 + static_cast<int>(drive * 85.f) + setting("animation", 1) * 7;
    for (int i = 0; i < particles; ++i) {
        const float angle = i * 2.39996f + time * (.21f + drive * .34f + (i % 7) * .033f);
        const float distance = r + 15.f + (i * 17 % 117) + 8.f * bass;
        const auto pt = c.translated(std::cos(angle) * distance + (index == 28 ? std::sin(time * 2.f) * 23.f : 0.f),
                                     std::sin(angle) * distance * .63f);
        const float pulse = std::pow(.5f + .5f * std::sin(i * 1.88f + time * (1.9f + drive)), 4.f);
        const float opacity = jlimit(.05f, 1.f, .12f + pulse * (.50f + drive * .24f) + sparkle * .28f);
        if (i % 6 == 0)
            drawSpark(g, pt, 2.f + (3.f + drive * 7.f) * pulse, accent, opacity);
        else {
            const float size = .8f + i % 4 * .48f;
            g.setColour(ivory.withAlpha(opacity));
            g.fillEllipse(Rectangle<float>(size, size).withCentre(pt));
        }
        if (index == 23) {
            g.setColour(accent.withAlpha(opacity * .2f));
            g.fillEllipse(Rectangle<float>(5.f, 5.f).withCentre(pt.translated(-6.f, 3.f)));
        }
    }
    for (int i = 0; i < 4; ++i) {
        const float progress = time * .20f + i * .241f;
        const float cycle = progress - std::floor(progress);
        const float radius = (3.8f + sauce * 2.4f) * std::sin(cycle * MathConstants<float>::pi);
        const auto drop = c.translated(-45.f + i * 28.f + std::sin(time + i) * 5.f,
                                        r * .88f + cycle * (33.f + 14.f * drive));
        const auto bounds = Rectangle<float>(2.f * radius, 2.8f * radius).withCentre(drop);
        g.setGradientFill(ColourGradient(ivory, bounds.getTopLeft(), shadow, bounds.getBottomRight(), false));
        g.fillEllipse(bounds);
    }
    if (scan) {
        const auto progress = jlimit(0.f, 1.f, static_cast<float>((Time::getMillisecondCounterHiRes() - scanStart) / 2900.0));
        g.setColour(accent.withAlpha(.28f)); g.fillRect(395.f, 375.f, 330.f, 3.f);
        g.setColour(accent); g.fillRect(395.f, 375.f, 330.f * progress, 3.f);
    }
}

AudioProcessorEditor* Sauce::createEditor() { return new SauceEditor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Sauce; }

String SauceEditor::status() const {
    if (skin.bypassed) return "Bypassed";
    if (scan) return scan == 1 ? "Updating visual settings..." : "Calibrating visuals...";
    if (Time::getMillisecondCounterHiRes() < statusUntil) return message;
    return {};
}
void SauceEditor::beginScan(int kind) {
    if (settingBypass()) return;
    scan = kind;
    scanStart = Time::getMillisecondCounterHiRes();
}
void SauceEditor::randomize(int mode) {
    auto k = knobValues();
    for (size_t i = 1; i <= 6; ++i) {
        const float range = mode == 1 ? 18.f : 45.f;
        k[i] = mode == 3 ? static_cast<float>(rng.nextInt(101)) : jlimit(0.f,100.f,k[i]+(rng.nextFloat()*2-1)*range);
    }
    applyKnobs(k);
    set("toggles", mode == 1 ? setting("toggles") ^ (1 << rng.nextInt(16)) : rng.nextInt(65536));
    set("display", rng.nextInt(real.size()));
}
void SauceEditor::selectPreset(int index) {
    set("preset", index);
    Random fixed(381983 + index * 7937);
    std::array<float,8> k{};
    if (index) for (size_t i = 1; i <= 6; ++i) k[i] = static_cast<float>(fixed.nextInt(101));
    applyKnobs(k);
    const int originalAccent = index <= 7 ? index : fixed.nextInt(8);
    const int themedAccent = presetArt::style(index).accent;
    set("accent", themedAccent >= 0 ? themedAccent : originalAccent);
    presetSeconds = 0.f;
    set("display", index == 0 ? 0 : fixed.nextInt(real.size()));
    set("core", index ? fixed.nextInt(9) : 0);
    set("toggles", index ? fixed.nextInt(65536) : 0);
    set("model", index ? fixed.nextInt(models.size()) : 0);
}
void SauceEditor::stepPreset(int direction) {
    const int selected = setting("preset");
    const int current = isPositiveAndBelow(selected, presets.size()) ? selected : direction > 0 ? -1 : 0;
    selectPreset((current + direction + presets.size()) % presets.size());
}
void SauceEditor::browser() {
    PopupMenu menu;
    entries(menu, presets, 1, setting("preset"));
    show(menu, preset, [this](int id) { if (id > 0) selectPreset(id - 1); });
}

void SauceEditor::advancedMenu() {
    PopupMenu m,q,o,t,a;
    entries(q,quality,100,setting("quality"));
    entries(o,oversampling,200,setting("oversampling"));
    entries(a,models,400,setting("model"));
    for (int i = 0; i < switches.size(); ++i) t.addItem(300+i,switches[i],true,(setting("toggles") & (1 << i)) != 0);
    m.addSubMenu("Rendering quality",q); m.addSubMenu("Orb detail",o);
    m.addSubMenu("Lighting layers",t); m.addSubMenu("Material",a);
    show(m,advanced,[this](int id) {
        if (!id) return;
        if (id >= 400) { set("model",id-400); set("accent",(id-399)%8); set("core",id-400); }
        else if (id >= 300) set("toggles",setting("toggles") ^ (1 << (id-300)));
        else if (id >= 200) { set("oversampling",id-200); set("core",id-200); }
        else { set("quality",id-100); set("animation",(id-100)%3); }
    });
}
void SauceEditor::settingsMenu() {
    PopupMenu m, colors,scales,sensitivity,refresh,animation;
    const StringArray accents{"Champagne","Amethyst","Ice Blue","Crimson","Emerald","Rose","Platinum","Slate","Vermilion","Aquamarine","Crimson Velvet","Mint","Antique Gold","Light Orange"};
    entries(colors,accents,100,setting("accent"));
    for (int value : {75,100,125,150,175,200}) scales.addItem(300+value,String(value)+"%",true,setting("scale",100)==value);
    for (int value : {50,100,150,200}) sensitivity.addItem(500+value,String(value)+"%",true,setting("sensitivity",100)==value);
    for (int value : {15,30,60}) refresh.addItem(700+value,String(value)+" Hz",true,setting("refresh",30)==value);
    entries(animation,{"Economy","Balanced","High"},800,setting("animation",1));
    m.addItem(1,"Light theme",true,setting("light")!=0);
    m.addSubMenu("Accent",colors); m.addSubMenu("Scale",scales);
    m.addSubMenu("Visualizer sensitivity",sensitivity); m.addSubMenu("Visualizer refresh",refresh);
    m.addSubMenu("Animation quality",animation);
    show(m,settings,[this](int id) {
        if (id == 1) set("light",!setting("light"));
        if (id >= 800) set("animation",id-800);
        else if (id >= 700) set("refresh",id-700);
        else if (id >= 550) set("sensitivity",id-500);
        else if (id >= 375) { set("scale",id-300); selectScale(id-300); }
        else if (id >= 100) set("accent",id-100);
    });
}





