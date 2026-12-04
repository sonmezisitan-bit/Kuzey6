#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include "ParamDefs.h"

class Kuzey6Processor : public juce::AudioProcessor
{
public:
    Kuzey6Processor();
    ~Kuzey6Processor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Kuzey 6"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    // Preset'ler eklentinin kendi menusunden yonetilir. Host'un program sistemine
    // tek program bildirilir; boylece DAW'lar preset degisimine karismaz.
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Kuzey 6"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    // --- Preset'ler ---
    void loadFactoryPreset (int index);
    juce::Array<juce::File> getUserPresets() const;
    bool saveUserPreset (const juce::String& name);
    bool loadUserPreset (const juce::File& file);
    static juce::File userPresetFolder();
    juce::String getPresetName() const { const juce::ScopedLock sl (nameLock); return presetName; }
    std::atomic<int> presetChanged { 0 };

    // --- Adim sequencer verisi (GUI <-> ses thread'i, kilitsiz) ---
    kz::SeqStep getStep (int i) const { return kz::unpackStep (stepData[(size_t) i].load()); }
    void setStep (int i, const kz::SeqStep& s) { stepData[(size_t) i].store (kz::packStep (s)); }
    void applyPattern (int idx);
    void randomizePattern();
    void clearPattern();
    int getPlayStep() const { return playStep.load(); }

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

private:
    void setParamValue (const char* id, float realValue);
    void applyValues (const std::vector<float>& v);
    juce::String stepsToString() const;
    void stepsFromString (const juce::String& s);
    void setPresetName (const juce::String& n) { { const juce::ScopedLock sl (nameLock); presetName = n; } ++presetChanged; }

    kz::Engine engine;
    kz::NoteGen gen;
    std::vector<std::atomic<float>*> raw;
    std::vector<float> vals;
    juce::AudioBuffer<float> scratch;
    juce::MidiBuffer genMidi;
    std::array<std::atomic<uint32_t>, kz::kMaxSteps> stepData;
    std::atomic<int> playStep { -1 };
    std::array<int, 512> inOff {}, inNote {};
    std::array<float, 512> inVel {};

    juce::CriticalSection nameLock;
    juce::String presetName { "Init" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Kuzey6Processor)
};
