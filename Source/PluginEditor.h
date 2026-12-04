#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class KzLook : public juce::LookAndFeel_V4
{
public:
    KzLook();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool hover, bool down) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override;
    juce::Label* createSliderTextBox (juce::Slider&) override;
};

// 32 adimlik sequencer izgarasi
class StepGrid : public juce::Component
{
public:
    explicit StepGrid (Kuzey6Processor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void setPlayStep (int s) { if (s != playStep) { playStep = s; repaint(); } }
    void setLength (int l) { if (l != length) { length = l; repaint(); } }

private:
    enum Zone { None, Pad, Note, Accent, Tie };
    juce::Rectangle<float> cellBounds (int i) const;
    int hitCell (juce::Point<float> p, Zone& z) const;

    Kuzey6Processor& proc;
    int playStep = -1, length = 16;
    Zone dragZone = None; int dragCell = -1; bool paintOn = true; int noteStart = 0; float yStart = 0;
};

class Kuzey6Editor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit Kuzey6Editor (Kuzey6Processor&);
    ~Kuzey6Editor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void showPage (int p);

private:
    struct Knob
    {
        std::unique_ptr<juce::Slider> slider;
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
    };
    struct Toggle
    {
        std::unique_ptr<juce::ToggleButton> button;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> att;
    };
    struct Combo
    {
        std::unique_ptr<juce::ComboBox> box;
        juce::String label;
        juce::Rectangle<int> labelBounds;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> att;
    };
    struct Section
    {
        juce::String title;
        int page = 0;
        std::vector<int> knobs, toggles, combos;
        juce::Rectangle<int> bounds;
    };

    void timerCallback() override;
    int addKnob (const char* id, const char* label);
    int addToggle (const char* id, const char* label);
    int addCombo (const char* id, const char* label);
    void layoutSection (Section& s);
    void rebuildPresetMenu();
    void stepPreset (int delta);
    void askSavePreset();

    Kuzey6Processor& proc;
    KzLook look;
    std::vector<Knob> knobs;
    std::vector<Toggle> toggles;
    std::vector<Combo> combos;
    std::vector<std::vector<Section>> rows;     // sayfa 0 (synth)
    std::vector<Section> seqSections;           // sayfa 1 (seq & harmoni)
    int page = 0;

    juce::TextButton tabSynth { "SYNTH" }, tabSeq { juce::String::fromUTF8 ("SEQ & HARMONİ") };
    juce::ComboBox presetBox;
    juce::TextButton prevBtn { "<" }, nextBtn { ">" }, saveBtn { "Kaydet" };
    juce::Array<juce::File> userFiles;

    // Adim sayfasi
    StepGrid grid;
    juce::ComboBox patternBox;
    juce::TextButton randomBtn { "Rastgele" }, clearBtn { "Temizle" };
    juce::Rectangle<int> gridSection;

    juce::MidiKeyboardComponent keyboard;
    int lastPresetStamp = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Kuzey6Editor)
};
