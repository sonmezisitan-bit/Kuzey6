#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::String U (const char* s) { return juce::String::fromUTF8 (s); }

static juce::String formatValue (const kz::ParamDef& d, float v)
{
    const juce::String id (d.id), unit (d.unit);
    if (id == "mode")
    {
        if (v < 0.05f) return "LP";
        if (std::abs (v - 0.5f) < 0.05f) return "Notch";
        if (v > 0.95f) return "HP";
        return v < 0.5f ? "LP > Notch " + juce::String (juce::roundToInt (v * 200)) + "%"
                        : "Notch > HP " + juce::String (juce::roundToInt ((v - 0.5f) * 200)) + "%";
    }
    if (id == "o1Shape" || id == "o2Shape")
    {
        if (v < 0.05f) return U ("Üçgen");
        if (std::abs (v - 0.5f) < 0.05f) return "Testere";
        if (v > 0.95f) return "Pals";
        return v < 0.5f ? U ("Üçgen > Testere") : "Testere > Pals";
    }
    if (unit == "Hz")  return v < 1000.0f ? juce::String (v, v < 10.0f ? 2 : 0) + " Hz" : juce::String (v / 1000.0f, 2) + " kHz";
    if (unit == "s")   return v < 1.0f ? juce::String (juce::roundToInt (v * 1000.0f)) + " ms" : juce::String (v, 2) + " s";
    if (unit == "ct")  return (v > 0 ? "+" : "") + juce::String (v, 1) + " ct";
    if (unit == "st")  return (v > 0 ? "+" : "") + juce::String (juce::roundToInt (v)) + " st";
    if (d.type == kz::PType::Int) return (v > 0 && d.min < 0 ? "+" : "") + juce::String (juce::roundToInt (v));
    if (d.min < 0) return (v > 0 ? "+" : "") + juce::String (juce::roundToInt (v * 100.0f)) + "%";
    if (d.max <= 1.0f) return juce::String (juce::roundToInt ((v - d.min) / (d.max - d.min) * 100.0f)) + "%";
    return juce::String (v, 2);
}

juce::AudioProcessorValueTreeState::ParameterLayout Kuzey6Processor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& d : kz::paramDefs())
    {
        const juce::ParameterID pid { d.id, 1 };
        const auto name = U (d.name);
        switch (d.type)
        {
            case kz::PType::Float:
            {
                juce::NormalisableRange<float> r (d.min, d.max);
                if (d.centre > 0.0f) r.setSkewForCentre (d.centre);
                const kz::ParamDef def = d;
                layout.add (std::make_unique<juce::AudioParameterFloat> (pid, name, r, d.def,
                    juce::AudioParameterFloatAttributes()
                        .withStringFromValueFunction ([def] (float v, int) { return formatValue (def, v); })));
                break;
            }
            case kz::PType::Int:
            {
                const kz::ParamDef def = d;
                layout.add (std::make_unique<juce::AudioParameterInt> (pid, name, (int) d.min, (int) d.max, (int) d.def,
                    juce::AudioParameterIntAttributes()
                        .withStringFromValueFunction ([def] (int v, int) { return formatValue (def, (float) v); })));
                break;
            }
            case kz::PType::Bool:
                layout.add (std::make_unique<juce::AudioParameterBool> (pid, name, d.def > 0.5f));
                break;
            case kz::PType::Choice:
            {
                juce::StringArray choices;
                for (int i = 0; i <= (int) d.max; ++i) choices.add (U (kz::lfoShapeNames()[i]));
                layout.add (std::make_unique<juce::AudioParameterChoice> (pid, name, choices, (int) d.def));
                break;
            }
        }
    }
    return layout;
}

Kuzey6Processor::Kuzey6Processor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    for (const auto& d : kz::paramDefs())
        raw.push_back (apvts.getRawParameterValue (d.id));
    vals.resize (raw.size());
}

bool Kuzey6Processor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void Kuzey6Processor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
    scratch.setSize (1, juce::jmax (samplesPerBlock, 16));
    keyboardState.reset();
}

void Kuzey6Processor::handleMidi (const juce::MidiMessage& m)
{
    if (m.isNoteOn())                       engine.noteOn (m.getNoteNumber(), m.getFloatVelocity());
    else if (m.isNoteOff())                 engine.noteOff (m.getNoteNumber());
    else if (m.isSustainPedalOn())          engine.setSustain (true);
    else if (m.isSustainPedalOff())         engine.setSustain (false);
    else if (m.isPitchWheel())              engine.setPitchBend ((float) (m.getPitchWheelValue() - 8192) / 8192.0f);
    else if (m.isControllerOfType (1))      engine.setModWheel ((float) m.getControllerValue() / 127.0f);
    else if (m.isAllNotesOff() || m.isAllSoundOff()) engine.allNotesOff();
}

void Kuzey6Processor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    keyboardState.processNextMidiBuffer (midi, 0, n, true);

    for (size_t i = 0; i < raw.size(); ++i) vals[i] = raw[i]->load();
    kz::writeParams (engine.p, vals.data());

    if (scratch.getNumSamples() < n) scratch.setSize (1, n, false, false, true);
    float* L = buffer.getWritePointer (0);
    float* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : scratch.getWritePointer (0);

    int pos = 0;
    for (const auto meta : midi)
    {
        const int at = juce::jlimit (0, n, meta.samplePosition);
        if (at > pos) { engine.render (L + pos, R + pos, at - pos); pos = at; }
        handleMidi (meta.getMessage());
    }
    if (pos < n) engine.render (L + pos, R + pos, n - pos);

    if (buffer.getNumChannels() == 1)
        for (int i = 0; i < n; ++i) L[i] = 0.5f * (L[i] + R[i]);
    for (int c = 2; c < buffer.getNumChannels(); ++c) buffer.clear (c, 0, n);
}

int Kuzey6Processor::getNumPrograms() { return (int) kz::factoryPresets().size(); }

const juce::String Kuzey6Processor::getProgramName (int index)
{
    const auto& p = kz::factoryPresets();
    return juce::isPositiveAndBelow (index, (int) p.size()) ? U (p[(size_t) index].name) : juce::String();
}

void Kuzey6Processor::setCurrentProgram (int index)
{
    const auto& presets = kz::factoryPresets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size())) return;
    currentProgram = index;
    const auto v = kz::presetValues (presets[(size_t) index]);
    const auto& defs = kz::paramDefs();
    for (size_t i = 0; i < defs.size(); ++i)
        if (auto* prm = apvts.getParameter (defs[i].id))
            prm->setValueNotifyingHost (prm->convertTo0to1 (v[i]));
    ++programChanged;
}

void Kuzey6Processor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("program", currentProgram, nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void Kuzey6Processor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            currentProgram = tree.getProperty ("program", 0);
            apvts.replaceState (tree);
            ++programChanged;
        }
}

juce::AudioProcessorEditor* Kuzey6Processor::createEditor() { return new Kuzey6Editor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Kuzey6Processor(); }
