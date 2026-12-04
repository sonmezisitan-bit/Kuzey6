// Kuzey 6 - parametre tablosu ve fabrika preset'leri (JUCE'den bagimsiz)
#pragma once
#include "SynthEngine.h"
#include <cstring>
#include <vector>
#include <utility>

namespace kz
{
enum class PType { Float, Int, Bool, Choice };

struct ParamDef
{
    const char* id;
    const char* name;      // UTF-8
    PType type;
    float min, max, def;
    float centre;          // >0 ise logaritmik egri merkezi
    const char* unit;
};

// SIRA ONEMLI: writeParams() bu sirayi kullanir.
inline const std::vector<ParamDef>& paramDefs()
{
    static const std::vector<ParamDef> d = {
        { "o1Shape",  "OSC1 Dalga",      PType::Float, 0, 1, 0.5f, 0, "" },
        { "o1PW",     "OSC1 Pals Gen.",  PType::Float, 0.05f, 0.95f, 0.5f, 0, "" },
        { "o1Oct",    "OSC1 Oktav",      PType::Int,  -2, 2, 0, 0, "" },
        { "o2Shape",  "OSC2 Dalga",      PType::Float, 0, 1, 0.5f, 0, "" },
        { "o2PW",     "OSC2 Pals Gen.",  PType::Float, 0.05f, 0.95f, 0.5f, 0, "" },
        { "o2Oct",    "OSC2 Oktav",      PType::Int,  -2, 2, 0, 0, "" },
        { "o2Semi",   "OSC2 Yarım Ton",  PType::Int, -12, 12, 0, 0, "st" },
        { "o2Fine",   "OSC2 İnce",       PType::Float, -50, 50, 6, 0, "ct" },
        { "o2Lo",     "OSC2 Düşük Frek.",PType::Bool, 0, 1, 0, 0, "" },
        { "o2KeyTrk", "OSC2 Tuş Takibi", PType::Bool, 0, 1, 1, 0, "" },
        { "sync",     "Sync",            PType::Bool, 0, 1, 0, 0, "" },
        { "o1Lvl",    "OSC1 Seviye",     PType::Float, 0, 1, 0.8f, 0, "" },
        { "o2Lvl",    "OSC2 Seviye",     PType::Float, 0, 1, 0.7f, 0, "" },
        { "subLvl",   "Sub Seviye",      PType::Float, 0, 1, 0, 0, "" },
        { "noise",    "Gürültü",         PType::Float, 0, 1, 0, 0, "" },
        { "xmFenv",   "X-Mod F.Zarf",    PType::Float, 0, 1, 0, 0, "" },
        { "xmOsc2",   "X-Mod OSC2",      PType::Float, 0, 1, 0, 0, "" },
        { "xmFreq1",  "X-Mod > Frek1",   PType::Bool, 0, 1, 1, 0, "" },
        { "xmShape1", "X-Mod > Dalga1",  PType::Bool, 0, 1, 0, 0, "" },
        { "xmCut",    "X-Mod > Cutoff",  PType::Bool, 0, 1, 0, 0, "" },
        { "cutoff",   "Cutoff",          PType::Float, 20, 20000, 2500, 1000, "Hz" },
        { "res",      "Rezonans",        PType::Float, 0, 1, 0.25f, 0, "" },
        { "mode",     "Filtre Modu",     PType::Float, 0, 1, 0, 0, "" },
        { "bp",       "Band Geçiren",   PType::Bool, 0, 1, 0, 0, "" },
        { "fEnvAmt",  "Filtre Zarf Mik.",PType::Float, -1, 1, 0.35f, 0, "" },
        { "keyTrk",   "Filtre Tuş Tak.", PType::Float, 0, 1, 0.5f, 0, "" },
        { "fVel",     "Filtre Hız",      PType::Float, 0, 1, 0.3f, 0, "" },
        { "fA",       "F.Zarf Attack",   PType::Float, 0.001f, 10, 0.005f, 0.5f, "s" },
        { "fD",       "F.Zarf Decay",    PType::Float, 0.001f, 10, 0.45f, 0.5f, "s" },
        { "fS",       "F.Zarf Sustain",  PType::Float, 0, 1, 0.3f, 0, "" },
        { "fR",       "F.Zarf Release",  PType::Float, 0.001f, 10, 0.35f, 0.5f, "s" },
        { "aA",       "Amfi Attack",     PType::Float, 0.001f, 10, 0.005f, 0.5f, "s" },
        { "aD",       "Amfi Decay",      PType::Float, 0.001f, 10, 0.4f, 0.5f, "s" },
        { "aS",       "Amfi Sustain",    PType::Float, 0, 1, 0.85f, 0, "" },
        { "aR",       "Amfi Release",    PType::Float, 0.001f, 10, 0.35f, 0.5f, "s" },
        { "aVel",     "Amfi Hız",        PType::Float, 0, 1, 0.4f, 0, "" },
        { "lfoRate",  "LFO Hız",         PType::Float, 0.05f, 30, 4, 3, "Hz" },
        { "lfoShape", "LFO Dalga",       PType::Choice, 0, 5, 0, 0, "" },
        { "lfoAmt",   "LFO Miktar",      PType::Float, 0, 1, 0, 0, "" },
        { "lfoFreq",  "LFO > Frekans",   PType::Bool, 0, 1, 0, 0, "" },
        { "lfoPW",    "LFO > Pals Gen.", PType::Bool, 0, 1, 0, 0, "" },
        { "lfoCut",   "LFO > Cutoff",    PType::Bool, 0, 1, 1, 0, "" },
        { "lfoAmp",   "LFO > Ses",       PType::Bool, 0, 1, 0, 0, "" },
        { "glide",    "Glide",           PType::Float, 0, 2, 0, 0.3f, "s" },
        { "unison",   "Unison",          PType::Bool, 0, 1, 0, 0, "" },
        { "uniDetune","Unison Detune",   PType::Float, 0, 1, 0.25f, 0, "" },
        { "vintage",  "Vintage",         PType::Float, 0, 1, 0.3f, 0, "" },
        { "master",   "Ana Ses",         PType::Float, 0, 1, 0.7f, 0, "" },
        { "bendRange","Pitch Bend Aralığı", PType::Int, 1, 12, 2, 0, "st" },
        { "chorus",   "Koro",            PType::Float, 0, 1, 0, 0, "" },
        { "dTime",    "Gecikme Suresi",  PType::Float, 0.02f, 2, 0.35f, 0.4f, "s" },
        { "dFb",      "Gecikme Geri Bes.", PType::Float, 0, 0.95f, 0.35f, 0, "" },
        { "dMix",     "Gecikme Miks",    PType::Float, 0, 1, 0, 0, "" },
        { "rSize",    "Yankı Boyutu",    PType::Float, 0, 1, 0.6f, 0, "" },
        { "rMix",     "Yankı Miks",      PType::Float, 0, 1, 0.15f, 0, "" },
    };
    return d;
}

inline const char* const* lfoShapeNames()
{
    static const char* n[] = { "Sinüs", "Üçgen", "Testere", "Ters Testere", "Kare", "Rastgele" };
    return n;
}

// values[] paramDefs() sirasiyla gercek (normalize edilmemis) degerlerdir
inline void writeParams (Params& p, const float* v)
{
    int i = 0;
    auto f = [&] { return v[i++]; };
    auto n = [&] { return (int) std::lround (v[i++]); };
    auto b = [&] { return v[i++] > 0.5f; };
    p.o1Shape = f(); p.o1PW = f(); p.o1Oct = n();
    p.o2Shape = f(); p.o2PW = f(); p.o2Oct = n(); p.o2Semi = (float) n(); p.o2Fine = f();
    p.o2Lo = b(); p.o2KeyTrk = b(); p.sync = b();
    p.o1Lvl = f(); p.o2Lvl = f(); p.subLvl = f(); p.noise = f();
    p.xmFenv = f(); p.xmOsc2 = f(); p.xmFreq1 = b(); p.xmShape1 = b(); p.xmCut = b();
    p.cutoff = f(); p.res = f(); p.mode = f(); p.bp = b(); p.fEnvAmt = f(); p.keyTrk = f(); p.fVel = f();
    p.fA = f(); p.fD = f(); p.fS = f(); p.fR = f();
    p.aA = f(); p.aD = f(); p.aS = f(); p.aR = f(); p.aVel = f();
    p.lfoRate = f(); p.lfoShape = n(); p.lfoAmt = f();
    p.lfoFreq = b(); p.lfoPW = b(); p.lfoCut = b(); p.lfoAmp = b();
    p.glide = f(); p.unison = b(); p.uniDetune = f(); p.vintage = f(); p.master = f(); p.bendRange = (float) n();
    p.chorus = f(); p.dTime = f(); p.dFb = f(); p.dMix = f(); p.rSize = f(); p.rMix = f();
}

inline int paramIndex (const char* id)
{
    const auto& d = paramDefs();
    for (size_t i = 0; i < d.size(); ++i) if (std::strcmp (d[i].id, id) == 0) return (int) i;
    return -1;
}

//==============================================================================
struct Preset { const char* name; std::vector<std::pair<const char*, float>> values; };

inline const std::vector<Preset>& factoryPresets()
{
    static const std::vector<Preset> p = {
        { "Init", {} },
        { "Bulut Pad", { {"o2Fine", 9}, {"cutoff", 900}, {"res", 0.2f}, {"fEnvAmt", 0.3f}, {"fA", 1.2f}, {"fD", 2.0f}, {"fS", 0.5f}, {"fR", 1.6f},
                         {"aA", 0.9f}, {"aD", 1.0f}, {"aS", 0.9f}, {"aR", 1.8f}, {"chorus", 0.6f}, {"rMix", 0.35f}, {"rSize", 0.85f},
                         {"vintage", 0.5f}, {"lfoAmt", 0.18f}, {"lfoRate", 0.3f}, {"lfoCut", 1} } },
        { "Pirinç", { {"o2Fine", 5}, {"cutoff", 550}, {"res", 0.15f}, {"fEnvAmt", 0.55f}, {"fA", 0.09f}, {"fD", 0.7f}, {"fS", 0.45f}, {"fR", 0.3f},
                      {"aA", 0.04f}, {"aS", 0.9f}, {"aR", 0.3f}, {"fVel", 0.5f}, {"chorus", 0.25f}, {"rMix", 0.18f} } },
        { "Unison Lead", { {"unison", 1}, {"uniDetune", 0.35f}, {"glide", 0.08f}, {"o2Fine", 0}, {"cutoff", 2600}, {"res", 0.3f}, {"fEnvAmt", 0.3f},
                           {"fD", 0.6f}, {"fS", 0.5f}, {"aS", 1.0f}, {"aR", 0.25f}, {"dMix", 0.25f}, {"dTime", 0.33f}, {"dFb", 0.4f},
                           {"lfoFreq", 1}, {"lfoCut", 0}, {"lfoRate", 5.5f}, {"rMix", 0.12f} } },
        { "Sync Lead", { {"sync", 1}, {"o2Lvl", 0.25f}, {"xmFenv", 0.45f}, {"xmFreq1", 1}, {"fEnvAmt", 0.0f}, {"fA", 0.001f}, {"fD", 0.7f}, {"fS", 0.0f},
                         {"cutoff", 4500}, {"res", 0.2f}, {"glide", 0.05f}, {"aS", 1.0f}, {"aR", 0.2f}, {"dMix", 0.2f}, {"dTime", 0.3f} } },
        { "Notch Süpürme", { {"mode", 0.5f}, {"res", 0.72f}, {"cutoff", 800}, {"fEnvAmt", 0.1f}, {"lfoCut", 1}, {"lfoAmt", 0.5f}, {"lfoRate", 0.25f}, {"lfoShape", 1},
                             {"aA", 0.5f}, {"aR", 1.5f}, {"chorus", 0.4f}, {"rMix", 0.3f}, {"o2Fine", 8} } },
        { "Kalın Bas", { {"o1Oct", -1}, {"o2Oct", -1}, {"o2Shape", 0.75f}, {"o2Fine", 4}, {"subLvl", 0.6f}, {"cutoff", 380}, {"res", 0.35f},
                         {"fEnvAmt", 0.5f}, {"fD", 0.3f}, {"fS", 0.2f}, {"aS", 1.0f}, {"aR", 0.1f}, {"rMix", 0.0f}, {"vintage", 0.15f} } },
        { "X-Mod Çan", { {"xmOsc2", 0.35f}, {"xmFreq1", 1}, {"o1Shape", 0.0f}, {"o2Shape", 0.0f}, {"o2Oct", 1}, {"o2Semi", 7}, {"o2Fine", 0}, {"o2Lvl", 0.0f},
                         {"cutoff", 6000}, {"fEnvAmt", 0.0f}, {"aA", 0.002f}, {"aD", 1.6f}, {"aS", 0.0f}, {"aR", 1.3f}, {"rMix", 0.35f}, {"keyTrk", 1.0f} } },
        { "BP Vokal", { {"bp", 1}, {"cutoff", 1100}, {"res", 0.6f}, {"lfoCut", 1}, {"lfoAmt", 0.25f}, {"lfoRate", 2.0f}, {"fEnvAmt", 0.2f},
                        {"aA", 0.08f}, {"aR", 0.6f}, {"chorus", 0.3f}, {"rMix", 0.25f} } },
    };
    return p;
}

// Preset degerlerini (defaultlarin uzerine) gercek deger dizisine yazar
inline std::vector<float> presetValues (const Preset& pr)
{
    const auto& d = paramDefs();
    std::vector<float> v (d.size());
    for (size_t i = 0; i < d.size(); ++i) v[i] = d[i].def;
    for (auto& kv : pr.values) { const int i = paramIndex (kv.first); if (i >= 0) v[(size_t) i] = kv.second; }
    return v;
}
} // namespace kz
