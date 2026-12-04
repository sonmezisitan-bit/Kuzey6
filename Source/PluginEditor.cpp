#include "PluginEditor.h"

namespace
{
juce::String U (const char* s) { return juce::String::fromUTF8 (s); }

const juce::Colour cBg      { 0xff17181c };
const juce::Colour cSection { 0xff222429 };
const juce::Colour cEdge    { 0xff30333b };
const juce::Colour cText    { 0xffece8e0 };
const juce::Colour cDim     { 0xff9b9ca6 };
const juce::Colour cAccent  { 0xffff6b57 };
const juce::Colour cCap     { 0xff34373f };

constexpr int kKnobW = 66, kToggleW = 104, kPad = 12, kRowH = 164, kHeaderH = 58, kKeysH = 74, kGap = 10;

juce::Font font (float size, bool bold = false)
{
    return juce::Font (juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain));
}
} // namespace

//==============================================================================
KzLook::KzLook()
{
    setColour (juce::ComboBox::backgroundColourId, cCap);
    setColour (juce::ComboBox::outlineColourId, cEdge);
    setColour (juce::ComboBox::textColourId, cText);
    setColour (juce::ComboBox::arrowColourId, cAccent);
    setColour (juce::PopupMenu::backgroundColourId, cSection);
    setColour (juce::PopupMenu::textColourId, cText);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, cAccent);
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::TextButton::buttonColourId, cCap);
    setColour (juce::TextButton::textColourOffId, cText);
    setColour (juce::BubbleComponent::backgroundColourId, cSection);
    setColour (juce::BubbleComponent::outlineColourId, cAccent);
    setColour (juce::TooltipWindow::textColourId, cText);
    setColour (juce::Slider::textBoxTextColourId, cText);
}

void KzLook::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s)
{
    const auto b = juce::Rectangle<int> (x, y, w, h).toFloat().reduced (3.0f);
    const float r = juce::jmin (b.getWidth(), b.getHeight()) * 0.5f;
    const auto c = b.getCentre();
    const float ang = a0 + pos * (a1 - a0);
    const bool bipolar = s.getMinimum() < 0.0 && s.getMaximum() > 0.0;

    juce::Path track; track.addCentredArc (c.x, c.y, r - 2.0f, r - 2.0f, 0.0f, a0, a1, true);
    g.setColour (cEdge);
    g.strokePath (track, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float from = bipolar ? (a0 + a1) * 0.5f : a0;
    juce::Path val; val.addCentredArc (c.x, c.y, r - 2.0f, r - 2.0f, 0.0f, juce::jmin (from, ang), juce::jmax (from, ang), true);
    g.setColour (s.isEnabled() ? cAccent : cDim);
    g.strokePath (val, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float cr = r - 8.0f;
    g.setGradientFill (juce::ColourGradient (cCap.brighter (0.35f), c.x - cr * 0.5f, c.y - cr, cCap.darker (0.5f), c.x + cr * 0.4f, c.y + cr, false));
    g.fillEllipse (c.x - cr, c.y - cr, cr * 2.0f, cr * 2.0f);
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.drawEllipse (c.x - cr, c.y - cr, cr * 2.0f, cr * 2.0f, 1.0f);

    juce::Path ptr; ptr.addRoundedRectangle (-1.6f, -cr + 3.0f, 3.2f, cr * 0.55f, 1.6f);
    g.setColour (cText);
    g.fillPath (ptr, juce::AffineTransform::rotation (ang).translated (c.x, c.y));
}

void KzLook::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool hover, bool)
{
    const auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool on = b.getToggleState();
    g.setColour (on ? cAccent.withAlpha (0.18f) : (hover ? cCap.brighter (0.1f) : cCap));
    g.fillRoundedRectangle (r, 6.0f);
    g.setColour (on ? cAccent : cEdge);
    g.drawRoundedRectangle (r, 6.0f, 1.0f);
    const float d = 8.0f;
    g.setColour (on ? cAccent : juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (r.getX() + 8.0f, r.getCentreY() - d * 0.5f, d, d);
    g.setColour (on ? juce::Colours::white : cDim);
    g.setFont (font (12.5f, on));
    g.drawText (b.getButtonText(), r.withTrimmedLeft (22.0f), juce::Justification::centredLeft, true);
}

juce::Font KzLook::getComboBoxFont (juce::ComboBox&) { return font (13.5f); }
juce::Font KzLook::getPopupMenuFont() { return font (14.0f); }
juce::Label* KzLook::createSliderTextBox (juce::Slider& s)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (s);
    l->setFont (font (12.5f));
    return l;
}

//==============================================================================
int Kuzey6Editor::addKnob (const char* id, const char* label)
{
    Knob k;
    k.slider = std::make_unique<juce::Slider> (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox);
    k.slider->setRotaryParameters (juce::degreesToRadians (225.0f), juce::degreesToRadians (495.0f), true);
    k.slider->setPopupDisplayEnabled (true, true, this, 1200);
    k.slider->setMouseDragSensitivity (220);
    k.slider->setVelocityModeParameters (0.6, 1, 0.0, true, juce::ModifierKeys::shiftModifier);
    addAndMakeVisible (*k.slider);
    k.att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, *k.slider);
    if (auto* prm = proc.apvts.getParameter (id))
        k.slider->setDoubleClickReturnValue (true, prm->convertFrom0to1 (prm->getDefaultValue()));
    k.label = std::make_unique<juce::Label> (juce::String(), U (label));
    k.label->setJustificationType (juce::Justification::centred);
    k.label->setFont (font (12.5f));
    k.label->setColour (juce::Label::textColourId, cDim);
    k.label->setInterceptsMouseClicks (false, false);
    addAndMakeVisible (*k.label);
    knobs.push_back (std::move (k));
    return (int) knobs.size() - 1;
}

int Kuzey6Editor::addToggle (const char* id, const char* label)
{
    Toggle t;
    t.button = std::make_unique<juce::ToggleButton> (U (label));
    addAndMakeVisible (*t.button);
    t.att = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, id, *t.button);
    toggles.push_back (std::move (t));
    return (int) toggles.size() - 1;
}

Kuzey6Editor::Kuzey6Editor (Kuzey6Processor& p)
    : AudioProcessorEditor (&p), proc (p),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&look);

    auto sec = [this] (const char* title, std::vector<std::pair<const char*, const char*>> ks,
                       std::vector<std::pair<const char*, const char*>> ts, bool combo = false)
    {
        Section s; s.title = U (title); s.hasCombo = combo;
        for (auto& k : ks) s.knobs.push_back (addKnob (k.first, k.second));
        for (auto& t : ts) s.toggles.push_back (addToggle (t.first, t.second));
        return s;
    };

    rows.push_back ({
        sec ("OSC 1", { {"o1Shape","Dalga"}, {"o1PW","Pals Gen."}, {"o1Oct","Oktav"} }, {}),
        sec ("OSC 2", { {"o2Shape","Dalga"}, {"o2PW","Pals Gen."}, {"o2Oct","Oktav"}, {"o2Semi","Yarım Ton"}, {"o2Fine","İnce"} },
                      { {"sync","Sync 1>2"}, {"o2Lo","Düşük Frek."}, {"o2KeyTrk","Tuş Takibi"} }),
        sec ("MİKSER", { {"o1Lvl","OSC 1"}, {"o2Lvl","OSC 2"}, {"subLvl","Sub"}, {"noise","Gürültü"} }, {}),
        sec ("X-MOD", { {"xmFenv","Filtre Zarfı"}, {"xmOsc2","OSC 2"} },
                      { {"xmFreq1","Frek. 1"}, {"xmShape1","Dalga 1"}, {"xmCut","Cutoff"} }),
    });
    rows.push_back ({
        sec ("FİLTRE", { {"cutoff","Cutoff"}, {"res","Rezonans"}, {"mode","LP-N-HP"}, {"fEnvAmt","Zarf Mik."}, {"keyTrk","Tuş Takibi"}, {"fVel","Hız"} },
                       { {"bp","Band Pass"} }),
        sec ("FİLTRE ZARFI", { {"fA","Attack"}, {"fD","Decay"}, {"fS","Sustain"}, {"fR","Release"} }, {}),
        sec ("AMFİ ZARFI", { {"aA","Attack"}, {"aD","Decay"}, {"aS","Sustain"}, {"aR","Release"}, {"aVel","Hız"} }, {}),
    });
    rows.push_back ({
        sec ("LFO", { {"lfoRate","Hız"}, {"lfoAmt","Miktar"} },
                    { {"lfoFreq","Frekans"}, {"lfoPW","Pals Gen."}, {"lfoCut","Cutoff"}, {"lfoAmp","Ses"} }, true),
        sec ("GENEL", { {"glide","Glide"}, {"uniDetune","Uni. Detune"}, {"vintage","Vintage"}, {"bendRange","Bend"}, {"master","Ana Ses"} },
                      { {"unison","Unison"} }),
        sec ("EFEKTLER", { {"chorus","Koro"}, {"dTime","Gec. Süre"}, {"dFb","Gec. Geri B."}, {"dMix","Gec. Miks"}, {"rSize","Yankı Boy."}, {"rMix","Yankı Miks"} }, {}),
    });

    for (int i = 0; i < 6; ++i) lfoShape.addItem (U (kz::lfoShapeNames()[i]), i + 1);
    addAndMakeVisible (lfoShape);
    lfoShapeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, "lfoShape", lfoShape);

    const auto& presets = kz::factoryPresets();
    for (size_t i = 0; i < presets.size(); ++i) presetBox.addItem (U (presets[i].name), (int) i + 1);
    presetBox.onChange = [this] { const int i = presetBox.getSelectedItemIndex(); if (i >= 0 && i != proc.getCurrentProgram()) proc.setCurrentProgram (i); };
    addAndMakeVisible (presetBox);
    prevBtn.onClick = [this] { const int n = proc.getNumPrograms(); proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); };
    nextBtn.onClick = [this] { const int n = proc.getNumPrograms(); proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % n); };
    addAndMakeVisible (prevBtn); addAndMakeVisible (nextBtn);

    keyboard.setAvailableRange (36, 96);
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, cAccent);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, cAccent.withAlpha (0.3f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId, juce::Colours::transparentBlack);
    keyboard.setWantsKeyboardFocus (false);
    addAndMakeVisible (keyboard);

    refreshPresetBox();
    setSize (1240, kHeaderH + 3 * kRowH + 2 * kGap + kKeysH + 2 * kGap + 8);
    startTimerHz (10);
}

Kuzey6Editor::~Kuzey6Editor() { setLookAndFeel (nullptr); }

void Kuzey6Editor::refreshPresetBox()
{
    presetBox.setSelectedItemIndex (proc.getCurrentProgram(), juce::dontSendNotification);
}

void Kuzey6Editor::timerCallback()
{
    const int stamp = proc.programChanged.load();
    if (stamp != lastProgramStamp) { lastProgramStamp = stamp; refreshPresetBox(); }
}

void Kuzey6Editor::paint (juce::Graphics& g)
{
    g.fillAll (cBg);

    // Baslik
    auto head = getLocalBounds().removeFromTop (kHeaderH).reduced (kPad + 4, 0);
    g.setColour (cText);
    g.setFont (font (28.0f, true));
    g.drawText ("KUZEY 6", head.removeFromLeft (150), juce::Justification::centredLeft);
    g.setColour (cDim);
    g.setFont (font (13.5f));
    g.drawText (U ("6 sesli polifonik analog tarzı synth"), head.removeFromLeft (300), juce::Justification::centredLeft);
    g.setColour (cAccent);
    g.fillRect (kPad + 4, kHeaderH - 6, 40, 3);

    for (auto& row : rows)
        for (auto& s : row)
        {
            const auto r = s.bounds.toFloat();
            g.setColour (cSection);
            g.fillRoundedRectangle (r, 10.0f);
            g.setColour (cEdge);
            g.drawRoundedRectangle (r.reduced (0.5f), 10.0f, 1.0f);
            g.setColour (cText);
            g.setFont (font (13.5f, true));
            g.drawText (s.title, s.bounds.reduced (kPad, 0).withHeight (30), juce::Justification::centredLeft);
        }
}

void Kuzey6Editor::resized()
{
    auto area = getLocalBounds().reduced (kPad, 0);
    auto head = area.removeFromTop (kHeaderH).reduced (4, 12);
    auto pr = head.removeFromRight (360);
    nextBtn.setBounds (pr.removeFromRight (34));
    pr.removeFromRight (6);
    presetBox.setBounds (pr.removeFromRight (250));
    pr.removeFromRight (6);
    prevBtn.setBounds (pr.removeFromRight (34));

    keyboard.setBounds (area.removeFromBottom (kKeysH + kGap).withTrimmedTop (kGap).withTrimmedBottom (8));
    keyboard.setKeyWidth ((float) keyboard.getWidth() / 36.0f);

    for (auto& row : rows)
    {
        auto rr = area.removeFromTop (kRowH);
        area.removeFromTop (kGap);

        std::vector<int> natural;
        int sum = 0;
        for (auto& s : row)
        {
            const int w = 2 * kPad + (int) s.knobs.size() * kKnobW + ((s.toggles.empty() && ! s.hasCombo) ? 0 : kToggleW + 6);
            natural.push_back (w); sum += w;
        }
        const int avail = rr.getWidth() - kGap * ((int) row.size() - 1);
        int x = rr.getX();
        for (size_t i = 0; i < row.size(); ++i)
        {
            auto& s = row[i];
            const int w = (i + 1 == row.size()) ? rr.getRight() - x : natural[i] * avail / sum;
            s.bounds = { x, rr.getY(), w, rr.getHeight() };
            x += w + kGap;

            auto inner = s.bounds.reduced (kPad, 0).withTrimmedTop (32).withTrimmedBottom (10);
            if (! s.toggles.empty() || s.hasCombo)
            {
                auto col = inner.removeFromRight (kToggleW);
                inner.removeFromRight (6);
                if (s.hasCombo) { lfoShape.setBounds (col.removeFromTop (26)); col.removeFromTop (4); }
                const int th = juce::jmin (26, (col.getHeight() - 3 * ((int) s.toggles.size() - 1)) / juce::jmax (1, (int) s.toggles.size()));
                for (int t : s.toggles) { toggles[(size_t) t].button->setBounds (col.removeFromTop (th)); col.removeFromTop (3); }
            }
            const int nk = (int) s.knobs.size();
            for (int k = 0; k < nk; ++k)
            {
                const int cw = inner.getWidth() / nk;
                auto cell = juce::Rectangle<int> (inner.getX() + k * cw, inner.getY(), cw, inner.getHeight());
                auto& kn = knobs[(size_t) s.knobs[(size_t) k]];
                const int ks = juce::jmin (60, cw - 4);
                kn.slider->setBounds (cell.getCentreX() - ks / 2, cell.getY() + 10, ks, ks);
                kn.label->setBounds (cell.getX() - 4, cell.getY() + 14 + ks, cw + 8, 18);
            }
        }
    }
}
