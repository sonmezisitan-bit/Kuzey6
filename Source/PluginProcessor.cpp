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
    if (unit == "ms")  return juce::String (juce::roundToInt (v)) + " ms";
    if (unit == "bpm") return juce::String (v, 1) + " BPM";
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
                const auto choices = juce::StringArray::fromTokens (U (d.choices), "|", "");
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
    for (auto& s : stepData) s.store (kz::packStep ({}));
    applyPattern (0);
}

bool Kuzey6Processor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void Kuzey6Processor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
    gen.prepare (sampleRate);
    scratch.setSize (1, juce::jmax (samplesPerBlock, 4096));
    genMidi.ensureSize (8192);
    keyboardState.reset();
}

void Kuzey6Processor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    keyboardState.processNextMidiBuffer (midi, 0, n, true);

    for (size_t i = 0; i < raw.size(); ++i) vals[i] = raw[i]->load();
    kz::writeParams (engine.p, vals.data());
    kz::writeSeqParams (gen.s, vals.data());
    for (int i = 0; i < kz::kMaxSteps; ++i) gen.steps[(size_t) i] = kz::unpackStep (stepData[(size_t) i].load());

    kz::HostTime ht;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            ht.playing = pos->getIsPlaying();
            if (auto b = pos->getBpm()) ht.bpm = *b;
            if (auto q = pos->getPpqPosition()) ht.ppq = *q; else ht.playing = false;
        }

    // Gelen MIDI: notalar nota uretecine, digerleri dogrudan motora
    genMidi.clear();
    int nIn = 0;
    bool panic = false;
    for (const auto meta : midi)
    {
        const auto m = meta.getMessage();
        const int at = juce::jlimit (0, juce::jmax (0, n - 1), meta.samplePosition);
        if ((m.isNoteOn() || m.isNoteOff()) && nIn < (int) inOff.size())
        {
            inOff[(size_t) nIn] = at; inNote[(size_t) nIn] = m.getNoteNumber();
            inVel[(size_t) nIn] = m.isNoteOn() ? juce::jmax (0.01f, m.getFloatVelocity()) : 0.0f;
            ++nIn;
        }
        else if (m.isAllNotesOff() || m.isAllSoundOff()) panic = true;
        else genMidi.addEvent (m, at);
    }

    auto sink = [this] (int off, int note, float vel, bool on)
    {
        if (on) genMidi.addEvent (juce::MidiMessage::noteOn (1, note, juce::jlimit (0.01f, 1.0f, vel)), off);
        else    genMidi.addEvent (juce::MidiMessage::noteOff (1, note), off);
    };
    if (panic) { gen.panic (sink); engine.allNotesOff(); }
    gen.process (n, inOff.data(), inNote.data(), inVel.data(), nIn, ht, sink);
    playStep.store (gen.s.mode == 0 ? -1 : gen.currentStep());

    if (scratch.getNumSamples() < n) scratch.setSize (1, n, false, false, true);
    float* L = buffer.getWritePointer (0);
    float* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : scratch.getWritePointer (0);

    int pos = 0;
    for (const auto meta : genMidi)
    {
        const int at = juce::jlimit (0, n, meta.samplePosition);
        if (at > pos) { engine.render (L + pos, R + pos, at - pos); pos = at; }
        const auto m = meta.getMessage();
        if (m.isNoteOn())                       engine.noteOn (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff())                 engine.noteOff (m.getNoteNumber());
        else if (m.isSustainPedalOn())          engine.setSustain (true);
        else if (m.isSustainPedalOff())         engine.setSustain (false);
        else if (m.isPitchWheel())              engine.setPitchBend ((float) (m.getPitchWheelValue() - 8192) / 8192.0f);
        else if (m.isControllerOfType (1))      engine.setModWheel ((float) m.getControllerValue() / 127.0f);
    }
    if (pos < n) engine.render (L + pos, R + pos, n - pos);

    if (buffer.getNumChannels() == 1)
        for (int i = 0; i < n; ++i) L[i] = 0.5f * (L[i] + R[i]);
    for (int c = 2; c < buffer.getNumChannels(); ++c) buffer.clear (c, 0, n);
}

//==============================================================================
void Kuzey6Processor::setParamValue (const char* id, float realValue)
{
    if (auto* prm = apvts.getParameter (id))
    {
        const float norm = prm->convertTo0to1 (realValue);
        if (std::abs (prm->getValue() - norm) < 1.0e-6f) return;
        prm->beginChangeGesture();
        prm->setValueNotifyingHost (norm);
        prm->endChangeGesture();
    }
}

void Kuzey6Processor::applyValues (const std::vector<float>& v)
{
    const auto& defs = kz::paramDefs();
    for (size_t i = 0; i < defs.size() && i < v.size(); ++i) setParamValue (defs[i].id, v[i]);
}

void Kuzey6Processor::loadFactoryPreset (int index)
{
    const auto& presets = kz::factoryPresets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size())) return;
    const auto& pr = presets[(size_t) index];
    applyValues (kz::presetValues (pr));
    if (pr.pattern >= 0) applyPattern (pr.pattern);
    setPresetName (U (pr.name));
}

juce::File Kuzey6Processor::userPresetFolder()
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Kuzey 6").getChildFile ("Presets");
}

juce::Array<juce::File> Kuzey6Processor::getUserPresets() const
{
    auto files = userPresetFolder().findChildFiles (juce::File::findFiles, false, "*.k6p");
    files.sort();
    return files;
}

bool Kuzey6Processor::saveUserPreset (const juce::String& name)
{
    const auto clean = juce::File::createLegalFileName (name.trim());
    if (clean.isEmpty()) return false;
    auto folder = userPresetFolder();
    if (! folder.createDirectory()) return false;
    auto state = apvts.copyState();
    state.setProperty ("seq", stepsToString(), nullptr);
    state.setProperty ("presetName", clean, nullptr);
    auto xml = state.createXml();
    if (xml == nullptr || ! xml->writeTo (folder.getChildFile (clean + ".k6p"))) return false;
    setPresetName (clean);
    return true;
}

bool Kuzey6Processor::loadUserPreset (const juce::File& file)
{
    auto xml = juce::XmlDocument::parse (file);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType())) return false;
    auto tree = juce::ValueTree::fromXml (*xml);
    std::vector<float> v;
    for (const auto& d : kz::paramDefs())
    {
        float val = d.def;
        for (int c = 0; c < tree.getNumChildren(); ++c)
        {
            auto ch = tree.getChild (c);
            if (ch.getProperty ("id").toString() == d.id) { val = (float) ch.getProperty ("value", d.def); break; }
        }
        v.push_back (val);
    }
    applyValues (v);
    if (tree.hasProperty ("seq")) stepsFromString (tree.getProperty ("seq").toString());
    setPresetName (file.getFileNameWithoutExtension());
    return true;
}

//==============================================================================
void Kuzey6Processor::applyPattern (int idx)
{
    std::array<kz::SeqStep, kz::kMaxSteps> st;
    kz::applyPattern (idx, st);
    for (int i = 0; i < kz::kMaxSteps; ++i) setStep (i, st[(size_t) i]);
}

void Kuzey6Processor::randomizePattern()
{
    static const int notes[] = { 0, 0, 0, 3, 5, 7, 10, 12, 12, -5 };
    auto& r = juce::Random::getSystemRandom();
    for (int i = 0; i < kz::kMaxSteps; ++i)
    {
        kz::SeqStep s;
        s.on = r.nextFloat() < 0.72f;
        s.note = notes[r.nextInt (10)];
        s.accent = r.nextFloat() < 0.25f;
        s.tie = r.nextFloat() < 0.08f;
        setStep (i, s);
    }
}

void Kuzey6Processor::clearPattern()
{
    for (int i = 0; i < kz::kMaxSteps; ++i) setStep (i, {});
}

juce::String Kuzey6Processor::stepsToString() const
{
    juce::StringArray a;
    for (int i = 0; i < kz::kMaxSteps; ++i) a.add (juce::String::toHexString ((int) stepData[(size_t) i].load()));
    return a.joinIntoString (",");
}

void Kuzey6Processor::stepsFromString (const juce::String& s)
{
    const auto a = juce::StringArray::fromTokens (s, ",", "");
    for (int i = 0; i < kz::kMaxSteps && i < a.size(); ++i)
        stepData[(size_t) i].store ((uint32_t) a[i].getHexValue32());
}

void Kuzey6Processor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("seq", stepsToString(), nullptr);
    state.setProperty ("presetName", getPresetName(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void Kuzey6Processor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            if (tree.hasProperty ("seq")) stepsFromString (tree.getProperty ("seq").toString());
            setPresetName (tree.getProperty ("presetName", "Init").toString());
            apvts.replaceState (tree);
        }
}

juce::AudioProcessorEditor* Kuzey6Processor::createEditor() { return new Kuzey6Editor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Kuzey6Processor(); }
