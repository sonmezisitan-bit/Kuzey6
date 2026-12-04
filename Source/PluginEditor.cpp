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
const juce::Colour cTie     { 0xff6fb7ff };

constexpr int kKnobW = 66, kToggleW = 104, kComboW = 178, kPad = 12, kRowH = 164, kHeaderH = 58, kKeysH = 74, kGap = 10;

// Yazi tipleri bir kez olusturulur (her cizimde yeniden olusturmak Windows'ta yavaslatir)
const juce::Font& font (int which)
{
    static const juce::Font f[] = {
        juce::Font (juce::FontOptions (12.5f)),                       // 0 etiket
        juce::Font (juce::FontOptions (12.5f, juce::Font::bold)),     // 1 etiket kalin
        juce::Font (juce::FontOptions (13.5f)),                       // 2 menu
        juce::Font (juce::FontOptions (13.5f, juce::Font::bold)),     // 3 bolum basligi
        juce::Font (juce::FontOptions (28.0f, juce::Font::bold)),     // 4 logo
        juce::Font (juce::FontOptions (11.0f, juce::Font::bold)),     // 5 kucuk
        juce::Font (juce::FontOptions (14.0f)),                       // 6 popup
    };
    return f[which];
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
    setColour (juce::PopupMenu::headerTextColourId, cAccent);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, cAccent);
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::TextButton::buttonColourId, cCap);
    setColour (juce::TextButton::buttonOnColourId, cAccent);
    setColour (juce::TextButton::textColourOffId, cText);
    setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    setColour (juce::BubbleComponent::backgroundColourId, cSection);
    setColour (juce::BubbleComponent::outlineColourId, cAccent);
    setColour (juce::TooltipWindow::textColourId, cText);
    setColour (juce::Slider::textBoxTextColourId, cText);
    setColour (juce::AlertWindow::backgroundColourId, cSection);
    setColour (juce::AlertWindow::textColourId, cText);
    setColour (juce::TextEditor::backgroundColourId, cCap);
    setColour (juce::TextEditor::textColourId, cText);
    setColour (juce::TextEditor::outlineColourId, cEdge);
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
    g.setColour (cCap);
    g.fillEllipse (c.x - cr, c.y - cr, cr * 2.0f, cr * 2.0f);
    g.setColour (cCap.brighter (0.25f));
    g.drawEllipse (c.x - cr + 1.0f, c.y - cr + 1.0f, cr * 2.0f - 2.0f, cr * 2.0f - 2.0f, 1.0f);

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
    g.setFont (font (on ? 1 : 0));
    g.drawText (b.getButtonText(), r.withTrimmedLeft (22.0f), juce::Justification::centredLeft, true);
}

juce::Font KzLook::getComboBoxFont (juce::ComboBox&) { return font (2); }
juce::Font KzLook::getPopupMenuFont() { return font (6); }
juce::Font KzLook::getTextButtonFont (juce::TextButton&, int) { return font (1); }
juce::Label* KzLook::createSliderTextBox (juce::Slider& s)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (s);
    l->setFont (font (0));
    return l;
}

//==============================================================================
juce::Rectangle<float> StepGrid::cellBounds (int i) const
{
    const float W = (float) getWidth(), H = (float) getHeight();
    const float gap = 5.0f, rowGap = 12.0f;
    const float cw = (W - gap * 15.0f) / 16.0f;
    const float ch = (H - rowGap) / 2.0f;
    const int row = i / 16, col = i % 16;
    return { col * (cw + gap), row * (ch + rowGap), cw, ch };
}

int StepGrid::hitCell (juce::Point<float> p, Zone& z) const
{
    for (int i = 0; i < kz::kMaxSteps; ++i)
    {
        const auto c = cellBounds (i);
        if (! c.contains (p)) continue;
        const float ry = (p.y - c.getY()) / c.getHeight();
        if (ry < 0.42f) z = Pad;
        else if (ry < 0.76f) z = Note;
        else z = (p.x - c.getX()) < c.getWidth() * 0.5f ? Accent : Tie;
        return i;
    }
    z = None;
    return -1;
}

void StepGrid::paint (juce::Graphics& g)
{
    for (int i = 0; i < kz::kMaxSteps; ++i)
    {
        const auto c = cellBounds (i);
        const auto st = proc.getStep (i);
        const bool active = i < length;
        const float alpha = active ? 1.0f : 0.3f;

        g.setColour (cCap.withAlpha (alpha));
        g.fillRoundedRectangle (c, 5.0f);
        if (i == playStep) { g.setColour (cText.withAlpha (0.9f)); g.drawRoundedRectangle (c.reduced (0.5f), 5.0f, 2.0f); }

        auto pad = c.withHeight (c.getHeight() * 0.42f).reduced (4.0f);
        g.setColour ((st.on ? (st.accent ? cAccent : cAccent.withAlpha (0.6f)) : cEdge).withMultipliedAlpha (alpha));
        g.fillRoundedRectangle (pad, 4.0f);
        if (st.tie && st.on) { g.setColour (cTie.withAlpha (alpha)); g.fillRect (pad.withTop (pad.getBottom() - 4.0f)); }

        auto noteR = juce::Rectangle<float> (c.getX(), c.getY() + c.getHeight() * 0.42f, c.getWidth(), c.getHeight() * 0.34f);
        g.setColour (cText.withAlpha (alpha * (st.on ? 1.0f : 0.5f)));
        g.setFont (font (1));
        g.drawText ((st.note > 0 ? "+" : "") + juce::String (st.note), noteR, juce::Justification::centred);

        auto bottom = c.withTop (c.getY() + c.getHeight() * 0.76f).reduced (3.0f, 2.0f);
        auto aR = bottom.removeFromLeft (bottom.getWidth() * 0.5f).reduced (1.0f, 0.0f);
        auto tR = bottom.reduced (1.0f, 0.0f);
        g.setFont (font (5));
        g.setColour ((st.accent ? cAccent : cEdge).withMultipliedAlpha (alpha)); g.fillRoundedRectangle (aR, 3.0f);
        g.setColour ((st.tie ? cTie : cEdge).withMultipliedAlpha (alpha));    g.fillRoundedRectangle (tR, 3.0f);
        g.setColour (cText.withAlpha (alpha));
        g.drawText ("A", aR, juce::Justification::centred);
        g.drawText ("T", tR, juce::Justification::centred);

        g.setColour (cDim.withAlpha (alpha));
        g.drawText (juce::String (i + 1), pad, juce::Justification::centred);
    }
}

void StepGrid::mouseDown (const juce::MouseEvent& e)
{
    Zone z; const int i = hitCell (e.position, z);
    dragZone = z; dragCell = i;
    if (i < 0) return;
    auto st = proc.getStep (i);
    switch (z)
    {
        case Pad:    paintOn = ! st.on; st.on = paintOn; break;
        case Accent: st.accent = ! st.accent; break;
        case Tie:    st.tie = ! st.tie; break;
        case Note:   noteStart = st.note; yStart = e.position.y; break;
        case None:   break;
    }
    proc.setStep (i, st);
    repaint();
}

void StepGrid::mouseDrag (const juce::MouseEvent& e)
{
    if (dragZone == Note && dragCell >= 0)
    {
        auto st = proc.getStep (dragCell);
        st.note = juce::jlimit (-24, 24, noteStart + juce::roundToInt ((yStart - e.position.y) / 6.0f));
        proc.setStep (dragCell, st);
        repaint();
    }
    else if (dragZone == Pad)
    {
        Zone z; const int i = hitCell (e.position, z);
        if (i >= 0 && z == Pad) { auto st = proc.getStep (i); if (st.on != paintOn) { st.on = paintOn; proc.setStep (i, st); repaint(); } }
    }
}

void StepGrid::mouseUp (const juce::MouseEvent&) { dragZone = None; dragCell = -1; }

void StepGrid::mouseDoubleClick (const juce::MouseEvent& e)
{
    Zone z; const int i = hitCell (e.position, z);
    if (i >= 0 && z == Note) { auto st = proc.getStep (i); st.note = 0; proc.setStep (i, st); repaint(); }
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
    k.label->setFont (font (0));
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

int Kuzey6Editor::addCombo (const char* id, const char* label)
{
    Combo c;
    c.box = std::make_unique<juce::ComboBox>();
    if (auto* ch = dynamic_cast<juce::AudioParameterChoice*> (proc.apvts.getParameter (id)))
        c.box->addItemList (ch->choices, 1);
    addAndMakeVisible (*c.box);
    c.att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, id, *c.box);
    c.label = U (label);
    combos.push_back (std::move (c));
    return (int) combos.size() - 1;
}

Kuzey6Editor::Kuzey6Editor (Kuzey6Processor& p)
    : AudioProcessorEditor (&p), proc (p), grid (p),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&look);
    setOpaque (true);

    using KV = std::vector<std::pair<const char*, const char*>>;
    auto sec = [this] (const char* title, KV ks, KV ts, KV cs = {}, int pg = 0)
    {
        Section s; s.title = U (title); s.page = pg;
        for (auto& c : cs) s.combos.push_back (addCombo (c.first, c.second));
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
                    { {"lfoFreq","Frekans"}, {"lfoPW","Pals Gen."}, {"lfoCut","Cutoff"}, {"lfoAmp","Ses"} }, { {"lfoShape","Dalga"} }),
        sec ("GENEL", { {"glide","Glide"}, {"uniDetune","Uni. Detune"}, {"vintage","Vintage"}, {"bendRange","Bend"}, {"master","Ana Ses"} },
                      { {"unison","Unison"} }),
        sec ("EFEKTLER", { {"chorus","Koro"}, {"dTime","Gec. Süre"}, {"dFb","Gec. Geri B."}, {"dMix","Gec. Miks"}, {"rSize","Yankı Boy."}, {"rMix","Yankı Miks"} }, {}),
    });

    seqSections.push_back (sec ("SEQUENCER / ARPEJ",
        { {"arpOct","Arp Oktav"}, {"seqGate","Gate"}, {"seqSwing","Swing"}, {"seqAccent","Aksan"}, {"seqBpm","Tempo"}, {"seqLen","Uzunluk"} },
        { {"seqLatch","Latch"} },
        { {"seqMode","Mod"}, {"arpPat","Arpej"}, {"seqRate","Hız"}, {"seqDir","Yön"} }, 1));
    seqSections.push_back (sec ("HARMONİZER",
        { {"harmVoices","Ses Sayısı"}, {"harmStrum","Strum"} },
        { {"harmSpread","Açık Voicing"} },
        { {"harmMode","Mod"}, {"harmChord","Akor"}, {"harmKey","Ton"}, {"harmScale","Dizi"} }, 1));

    // Adim sayfasi kontrolleri
    int np; const auto* pats = kz::seqPatterns (np);
    for (int i = 0; i < np; ++i) patternBox.addItem (U (pats[i].name), i + 1);
    patternBox.setTextWhenNothingSelected (U ("Desen seç..."));
    patternBox.onChange = [this] { const int i = patternBox.getSelectedItemIndex(); if (i >= 0) { proc.applyPattern (i); grid.repaint(); } };
    randomBtn.onClick = [this] { proc.randomizePattern(); patternBox.setSelectedId (0, juce::dontSendNotification); grid.repaint(); };
    clearBtn.onClick = [this] { proc.clearPattern(); patternBox.setSelectedId (0, juce::dontSendNotification); grid.repaint(); };
    addChildComponent (grid); addChildComponent (patternBox); addChildComponent (randomBtn); addChildComponent (clearBtn);

    // Sekmeler
    for (auto* t : { &tabSynth, &tabSeq }) { t->setClickingTogglesState (false); addAndMakeVisible (*t); }
    tabSynth.onClick = [this] { showPage (0); };
    tabSeq.onClick = [this] { showPage (1); };

    // Preset'ler
    presetBox.onChange = [this]
    {
        const int id = presetBox.getSelectedId();
        if (id >= 1001) { const int u = id - 1001; if (u < userFiles.size()) proc.loadUserPreset (userFiles[u]); }
        else if (id >= 1) proc.loadFactoryPreset (id - 1);
    };
    addAndMakeVisible (presetBox);
    prevBtn.onClick = [this] { stepPreset (-1); };
    nextBtn.onClick = [this] { stepPreset (1); };
    saveBtn.onClick = [this] { askSavePreset(); };
    addAndMakeVisible (prevBtn); addAndMakeVisible (nextBtn); addAndMakeVisible (saveBtn);
    rebuildPresetMenu();

    keyboard.setAvailableRange (36, 96);
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, cAccent);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, cAccent.withAlpha (0.3f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId, juce::Colours::transparentBlack);
    keyboard.setWantsKeyboardFocus (false);
    addAndMakeVisible (keyboard);

    setSize (1240, kHeaderH + 3 * kRowH + 2 * kGap + kKeysH + 2 * kGap + 8);
    showPage (0);
    startTimerHz (30);
}

Kuzey6Editor::~Kuzey6Editor() { setLookAndFeel (nullptr); }

void Kuzey6Editor::showPage (int p)
{
    page = p;
    auto setVis = [] (Section& s, std::vector<Knob>& k, std::vector<Toggle>& t, std::vector<Combo>& c, bool v)
    {
        for (int i : s.knobs) { k[(size_t) i].slider->setVisible (v); k[(size_t) i].label->setVisible (v); }
        for (int i : s.toggles) t[(size_t) i].button->setVisible (v);
        for (int i : s.combos) c[(size_t) i].box->setVisible (v);
    };
    for (auto& row : rows) for (auto& s : row) setVis (s, knobs, toggles, combos, p == 0);
    for (auto& s : seqSections) setVis (s, knobs, toggles, combos, p == 1);
    for (juce::Component* c : { (juce::Component*) &grid, (juce::Component*) &patternBox, (juce::Component*) &randomBtn, (juce::Component*) &clearBtn })
        c->setVisible (p == 1);
    tabSynth.setToggleState (p == 0, juce::dontSendNotification);
    tabSeq.setToggleState (p == 1, juce::dontSendNotification);
    repaint();
}

void Kuzey6Editor::rebuildPresetMenu()
{
    presetBox.clear (juce::dontSendNotification);
    const auto& presets = kz::factoryPresets();
    juce::String lastCat;
    for (size_t i = 0; i < presets.size(); ++i)
    {
        const auto cat = U (presets[i].category);
        if (cat != lastCat) { presetBox.addSectionHeading (cat); lastCat = cat; }
        presetBox.addItem (U (presets[i].name), (int) i + 1);
    }
    userFiles = proc.getUserPresets();
    if (! userFiles.isEmpty())
    {
        presetBox.addSectionHeading (U ("Kullanıcı"));
        for (int i = 0; i < userFiles.size(); ++i) presetBox.addItem (userFiles[i].getFileNameWithoutExtension(), 1001 + i);
    }
    presetBox.setText (proc.getPresetName(), juce::dontSendNotification);
}

void Kuzey6Editor::stepPreset (int delta)
{
    const auto& presets = kz::factoryPresets();
    const auto name = proc.getPresetName();
    int cur = -1;
    for (size_t i = 0; i < presets.size(); ++i) if (U (presets[i].name) == name) cur = (int) i;
    const int n = (int) presets.size();
    const int next = cur < 0 ? (delta > 0 ? 0 : n - 1) : (cur + delta + n) % n;
    proc.loadFactoryPreset (next);
}

void Kuzey6Editor::askSavePreset()
{
    auto* aw = new juce::AlertWindow (U ("Preset kaydet"), U ("Preset adı:"), juce::MessageBoxIconType::NoIcon, this);
    aw->setLookAndFeel (&look);
    aw->addTextEditor ("name", proc.getPresetName());
    aw->addButton ("Kaydet", 1, juce::KeyPress (juce::KeyPress::returnKey));
    aw->addButton (U ("Vazgeç"), 0, juce::KeyPress (juce::KeyPress::escapeKey));
    juce::Component::SafePointer<Kuzey6Editor> safe (this);
    aw->enterModalState (true, juce::ModalCallbackFunction::create ([safe, aw] (int r)
    {
        if (r == 1 && safe != nullptr)
        {
            const auto name = aw->getTextEditorContents ("name");
            if (safe->proc.saveUserPreset (name)) safe->rebuildPresetMenu();
        }
    }), true);
}

void Kuzey6Editor::timerCallback()
{
    const int stamp = proc.presetChanged.load();
    if (stamp != lastPresetStamp) { lastPresetStamp = stamp; presetBox.setText (proc.getPresetName(), juce::dontSendNotification); }
    if (page == 1)
    {
        grid.setPlayStep (proc.getPlayStep());
        if (auto* len = proc.apvts.getRawParameterValue ("seqLen")) grid.setLength ((int) len->load());
    }
}

void Kuzey6Editor::paint (juce::Graphics& g)
{
    g.fillAll (cBg);

    auto head = getLocalBounds().removeFromTop (kHeaderH).reduced (kPad + 4, 0);
    g.setColour (cText);
    g.setFont (font (4));
    g.drawText ("KUZEY 6", head.removeFromLeft (150), juce::Justification::centredLeft);
    g.setColour (cAccent);
    g.fillRect (kPad + 4, kHeaderH - 6, 40, 3);

    auto drawSection = [&g] (const juce::Rectangle<int>& b, const juce::String& title)
    {
        const auto r = b.toFloat();
        g.setColour (cSection);
        g.fillRoundedRectangle (r, 10.0f);
        g.setColour (cEdge);
        g.drawRoundedRectangle (r.reduced (0.5f), 10.0f, 1.0f);
        g.setColour (cText);
        g.setFont (font (3));
        g.drawText (title, b.reduced (kPad, 0).withHeight (30), juce::Justification::centredLeft);
    };

    if (page == 0)
    {
        for (auto& row : rows) for (auto& s : row) drawSection (s.bounds, s.title);
    }
    else
    {
        for (auto& s : seqSections) drawSection (s.bounds, s.title);
        drawSection (gridSection, U ("ADIMLAR"));
        g.setColour (cDim);
        g.setFont (font (0));
        g.drawText (U ("Ped: aç/kapa (sürükleyerek boya)   Sayı: yukarı-aşağı sürükle = yarım ton, çift tık = 0   A: aksan   T: önceki notayı uzat (tie)"),
                    gridSection.reduced (kPad, 0).withHeight (30).withTrimmedLeft (90), juce::Justification::centredLeft);
        g.drawText (U ("DAW çalarken DAW temposuna, durunca Tempo knobuna kilitlenir"),
                    gridSection.reduced (kPad, 0).withTop (gridSection.getBottom() - 24).withHeight (20), juce::Justification::centredRight);
    }

    // Combo etiketleri
    g.setFont (font (0));
    g.setColour (cDim);
    auto drawLabels = [&] (Section& s) { for (int c : s.combos) g.drawText (combos[(size_t) c].label, combos[(size_t) c].labelBounds, juce::Justification::centredLeft); };
    if (page == 0) for (auto& row : rows) for (auto& s : row) drawLabels (s);
    else for (auto& s : seqSections) drawLabels (s);
}

void Kuzey6Editor::layoutSection (Section& s)
{
    auto inner = s.bounds.reduced (kPad, 0).withTrimmedTop (32).withTrimmedBottom (10);
    if (s.combos.size() > 1)   // birden fazla combo: solda sutun
    {
        auto col = inner.removeFromLeft (kComboW);
        inner.removeFromLeft (8);
        for (int c : s.combos)
        {
            auto r = col.removeFromTop (26); col.removeFromTop (4);
            combos[(size_t) c].labelBounds = r.removeFromLeft (48);
            combos[(size_t) c].box->setBounds (r);
        }
    }
    if (! s.toggles.empty() || s.combos.size() == 1)
    {
        auto col = inner.removeFromRight (kToggleW);
        inner.removeFromRight (6);
        if (s.combos.size() == 1)
            for (int c : s.combos) { combos[(size_t) c].labelBounds = {}; combos[(size_t) c].box->setBounds (col.removeFromTop (26)); col.removeFromTop (4); }
        const int nt = juce::jmax (1, (int) s.toggles.size());
        const int th = juce::jmin (26, (col.getHeight() - 3 * (nt - 1)) / nt);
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

void Kuzey6Editor::resized()
{
    auto area = getLocalBounds().reduced (kPad, 0);
    auto head = area.removeFromTop (kHeaderH).reduced (4, 12);
    head.removeFromLeft (160);
    tabSynth.setBounds (head.removeFromLeft (90));
    head.removeFromLeft (6);
    tabSeq.setBounds (head.removeFromLeft (140));
    auto pr = head.removeFromRight (440);
    saveBtn.setBounds (pr.removeFromRight (72));
    pr.removeFromRight (8);
    nextBtn.setBounds (pr.removeFromRight (34));
    pr.removeFromRight (6);
    presetBox.setBounds (pr.removeFromRight (250));
    pr.removeFromRight (6);
    prevBtn.setBounds (pr.removeFromRight (34));

    keyboard.setBounds (area.removeFromBottom (kKeysH + kGap).withTrimmedTop (kGap).withTrimmedBottom (8));
    keyboard.setKeyWidth ((float) keyboard.getWidth() / 36.0f);

    const auto content = area;

    // --- Sayfa 0: synth ---
    for (auto& row : rows)
    {
        auto rr = area.removeFromTop (kRowH);
        area.removeFromTop (kGap);
        std::vector<int> natural; int sum = 0;
        for (auto& s : row)
        {
            const bool side = ! s.toggles.empty() || ! s.combos.empty();
            const int w = 2 * kPad + (int) s.knobs.size() * kKnobW + (side ? kToggleW + 6 : 0);
            natural.push_back (w); sum += w;
        }
        const int avail = rr.getWidth() - kGap * ((int) row.size() - 1);
        int x = rr.getX();
        for (size_t i = 0; i < row.size(); ++i)
        {
            const int w = (i + 1 == row.size()) ? rr.getRight() - x : natural[i] * avail / sum;
            row[i].bounds = { x, rr.getY(), w, rr.getHeight() };
            x += w + kGap;
            layoutSection (row[i]);
        }
    }

    // --- Sayfa 1: seq & harmoni ---
    auto a2 = content;
    auto top = a2.removeFromTop (kRowH + 20);
    a2.removeFromTop (kGap);
    const int w0 = (top.getWidth() - kGap) * 60 / 100;
    seqSections[0].bounds = top.removeFromLeft (w0);
    top.removeFromLeft (kGap);
    seqSections[1].bounds = top;
    for (auto& s : seqSections) layoutSection (s);

    gridSection = a2;
    auto gi = a2.reduced (kPad, 0).withTrimmedTop (34).withTrimmedBottom (28);
    auto bar = gridSection.reduced (kPad, 0).withTop (gridSection.getBottom() - 26).withHeight (22);
    patternBox.setBounds (bar.removeFromLeft (200));
    bar.removeFromLeft (8);
    randomBtn.setBounds (bar.removeFromLeft (90));
    bar.removeFromLeft (6);
    clearBtn.setBounds (bar.removeFromLeft (80));
    grid.setBounds (gi);
}
