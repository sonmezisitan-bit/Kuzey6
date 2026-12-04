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
    juce::Label* createSliderTextBox (juce::Slider&) override;
};

class Kuzey6Editor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit Kuzey6Editor (Kuzey6Processor&);
    ~Kuzey6Editor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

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
    struct Section
    {
        juce::String title;
        std::vector<int> knobs, toggles;
        bool hasCombo = false;
        juce::Rectangle<int> bounds;
    };

    void timerCallback() override;
    int addKnob (const char* id, const char* label);
    int addToggle (const char* id, const char* label);
    void refreshPresetBox();

    Kuzey6Processor& proc;
    KzLook look;
    std::vector<Knob> knobs;
    std::vector<Toggle> toggles;
    std::vector<std::vector<Section>> rows;

    juce::ComboBox lfoShape;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> lfoShapeAtt;
    juce::ComboBox presetBox;
    juce::TextButton prevBtn { "<" }, nextBtn { ">" };
    juce::MidiKeyboardComponent keyboard;
    int lastProgramStamp = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Kuzey6Editor)
};
