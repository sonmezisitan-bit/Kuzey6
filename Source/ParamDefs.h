// Kuzey 6 - parametre tablosu ve fabrika preset'leri (JUCE'den bagimsiz)
#pragma once
#include "SynthEngine.h"
#include "Sequencer.h"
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
    const char* choices = nullptr;   // PType::Choice icin "A|B|C"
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
        { "lfoShape", "LFO Dalga",       PType::Choice, 0, 5, 0, 0, "", "Sinüs|Üçgen|Testere|Ters Testere|Kare|Rastgele" },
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
        // --- Sequencer / Arpej ---
        { "seqMode",  "Seq Modu",        PType::Choice, 0, 2, 0, 0, "", "Kapalı|Arpej|Step Sequencer" },
        { "arpPat",   "Arpej Deseni",    PType::Choice, 0, 6, 0, 0, "", "Yukarı|Aşağı|Yukarı-Aşağı|Aşağı-Yukarı|Rastgele|Çalınan Sıra|Akor" },
        { "arpOct",   "Arpej Oktav",     PType::Int, 1, 4, 1, 0, "" },
        { "seqRate",  "Seq Hızı",        PType::Choice, 0, 5, 3, 0, "", "1/4|1/8|1/8T|1/16|1/16T|1/32" },
        { "seqGate",  "Seq Gate",        PType::Float, 0.05f, 1, 0.6f, 0, "" },
        { "seqSwing", "Seq Swing",       PType::Float, 0, 0.75f, 0, 0, "" },
        { "seqAccent","Seq Aksan",       PType::Float, 0, 1, 0.3f, 0, "" },
        { "seqBpm",   "Seq Tempo",       PType::Float, 40, 240, 120, 0, "bpm" },
        { "seqLatch", "Seq Latch",       PType::Bool, 0, 1, 0, 0, "" },
        { "seqLen",   "Seq Uzunluk",     PType::Int, 1, 32, 16, 0, "" },
        { "seqDir",   "Seq Yön",         PType::Choice, 0, 3, 0, 0, "", "İleri|Geri|Ping-Pong|Rastgele" },
        // --- Harmonizer ---
        { "harmMode", "Harmoni Modu",    PType::Choice, 0, 2, 0, 0, "", "Kapalı|Akor|Diyatonik" },
        { "harmChord","Akor Tipi",       PType::Choice, 0, 13, 3, 0, "", "Oktav|Beşli|Beşli+Oktav|Majör|Minör|Sus2|Sus4|Maj7|Min7|Dom7|Add9|Min9|Dim|Aug" },
        { "harmKey",  "Ton",             PType::Choice, 0, 11, 0, 0, "", "C|C#|D|D#|E|F|F#|G|G#|A|A#|B" },
        { "harmScale","Dizi",            PType::Choice, 0, 9, 0, 0, "", "Majör|Minör|Dorian|Frigyen|Lidyen|Miksolidyen|Harmonik Minör|Hicaz|Pentatonik Majör|Pentatonik Minör" },
        { "harmVoices","Harmoni Ses",    PType::Int, 1, 4, 3, 0, "" },
        { "harmSpread","Açık Voicing",   PType::Bool, 0, 1, 0, 0, "" },
        { "harmStrum","Strum",           PType::Float, 0, 200, 0, 0, "ms" },
    };
    return d;
}

inline const int kSynthParamCount = 55;   // writeParams'in okudugu ilk parametre sayisi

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

// Sequencer/harmonizer parametreleri (values[] ayni dizi, kSynthParamCount'tan sonrasi)
inline void writeSeqParams (SeqSettings& q, const float* v)
{
    int i = kSynthParamCount;
    auto f = [&] { return v[i++]; };
    auto n = [&] { return (int) std::lround (v[i++]); };
    auto b = [&] { return v[i++] > 0.5f; };
    q.mode = n(); q.arpPattern = n(); q.octaves = n(); q.rate = n(); q.gate = f(); q.swing = f(); q.accent = f(); q.bpm = f();
    q.latch = b(); q.length = n(); q.direction = n();
    q.harmMode = n(); q.chord = n(); q.key = n(); q.scale = n(); q.voices = n(); q.spread = b(); q.strumMs = f();
}

inline int paramIndex (const char* id)
{
    const auto& d = paramDefs();
    for (size_t i = 0; i < d.size(); ++i) if (std::strcmp (d[i].id, id) == 0) return (int) i;
    return -1;
}

//==============================================================================
struct Preset
{
    const char* name;
    const char* category;
    std::vector<std::pair<const char*, float>> values;
    int pattern = -1;   // >=0 ise adim desenini de yukler
};

inline const std::vector<Preset>& factoryPresets()
{
    static const std::vector<Preset> p = {
        { "Init", "Temel", {} },

        // ---------------- BAS ----------------
        { "Kalın Bas", "Bas", { {"o1Oct", -1}, {"o2Oct", -1}, {"o2Shape", 0.75f}, {"o2Fine", 4}, {"subLvl", 0.6f}, {"cutoff", 380}, {"res", 0.35f},
                                {"fEnvAmt", 0.5f}, {"fD", 0.3f}, {"fS", 0.2f}, {"aS", 1.0f}, {"aR", 0.1f}, {"rMix", 0.0f}, {"vintage", 0.15f} } },
        { "Acid Bas", "Bas", { {"o1Oct", -1}, {"o2Lvl", 0.0f}, {"cutoff", 280}, {"res", 0.78f}, {"fEnvAmt", 0.6f}, {"fA", 0.001f}, {"fD", 0.25f}, {"fS", 0.0f},
                               {"aS", 1.0f}, {"aR", 0.08f}, {"glide", 0.06f}, {"rMix", 0.0f}, {"vintage", 0.1f}, {"fVel", 0.6f} } },
        { "Sub Bas", "Bas", { {"o1Shape", 0.0f}, {"o1Oct", -1}, {"o2Lvl", 0.0f}, {"subLvl", 0.5f}, {"cutoff", 900}, {"res", 0.0f}, {"fEnvAmt", 0.0f},
                              {"aS", 1.0f}, {"aR", 0.15f}, {"rMix", 0.0f}, {"vintage", 0.05f} } },
        { "Reese Bas", "Bas", { {"unison", 1}, {"uniDetune", 0.5f}, {"o1Oct", -1}, {"o2Oct", -1}, {"o2Fine", 15}, {"cutoff", 700}, {"res", 0.2f},
                                {"fEnvAmt", 0.1f}, {"aS", 1.0f}, {"aR", 0.2f}, {"lfoCut", 1}, {"lfoAmt", 0.2f}, {"lfoRate", 0.2f}, {"rMix", 0.0f} } },
        { "Pals Bas", "Bas", { {"o1Shape", 1.0f}, {"o1PW", 0.3f}, {"o2Shape", 1.0f}, {"o2PW", 0.6f}, {"o1Oct", -1}, {"o2Oct", -1}, {"cutoff", 500},
                               {"res", 0.3f}, {"fEnvAmt", 0.45f}, {"fD", 0.35f}, {"fS", 0.25f}, {"aS", 1.0f}, {"aR", 0.12f},
                               {"lfoPW", 1}, {"lfoCut", 0}, {"lfoAmt", 0.25f}, {"lfoRate", 0.6f}, {"rMix", 0.0f} } },
        { "Sync Bas", "Bas", { {"sync", 1}, {"xmFenv", 0.3f}, {"fA", 0.001f}, {"fD", 0.25f}, {"fS", 0.0f}, {"o1Oct", -1}, {"o2Oct", -1},
                               {"cutoff", 1500}, {"fEnvAmt", 0.2f}, {"aS", 1.0f}, {"aR", 0.1f}, {"rMix", 0.0f} } },
        { "Notch Bas", "Bas", { {"o1Oct", -1}, {"o2Oct", -1}, {"mode", 0.35f}, {"res", 0.55f}, {"cutoff", 450}, {"fEnvAmt", 0.45f}, {"fD", 0.3f},
                                {"fS", 0.15f}, {"aS", 1.0f}, {"aR", 0.1f}, {"rMix", 0.0f} } },

        // ---------------- LEAD ----------------
        { "Unison Lead", "Lead", { {"unison", 1}, {"uniDetune", 0.35f}, {"glide", 0.08f}, {"o2Fine", 0}, {"cutoff", 2600}, {"res", 0.3f}, {"fEnvAmt", 0.3f},
                                   {"fD", 0.6f}, {"fS", 0.5f}, {"aS", 1.0f}, {"aR", 0.25f}, {"dMix", 0.25f}, {"dTime", 0.33f}, {"dFb", 0.4f},
                                   {"lfoFreq", 1}, {"lfoCut", 0}, {"lfoRate", 5.5f}, {"rMix", 0.12f} } },
        { "Sync Lead", "Lead", { {"sync", 1}, {"o2Lvl", 0.25f}, {"xmFenv", 0.45f}, {"xmFreq1", 1}, {"fEnvAmt", 0.0f}, {"fA", 0.001f}, {"fD", 0.7f}, {"fS", 0.0f},
                                 {"cutoff", 4500}, {"res", 0.2f}, {"glide", 0.05f}, {"aS", 1.0f}, {"aR", 0.2f}, {"dMix", 0.2f}, {"dTime", 0.3f} } },
        { "Kare Lead", "Lead", { {"o1Shape", 1.0f}, {"o2Shape", 1.0f}, {"o2Fine", 8}, {"cutoff", 3000}, {"res", 0.25f}, {"fEnvAmt", 0.2f}, {"glide", 0.05f},
                                 {"aS", 1.0f}, {"aR", 0.25f}, {"dMix", 0.25f}, {"dTime", 0.375f}, {"dFb", 0.35f},
                                 {"lfoFreq", 1}, {"lfoCut", 0}, {"lfoRate", 5.5f} } },
        { "Glide Lead", "Lead", { {"unison", 1}, {"uniDetune", 0.15f}, {"glide", 0.2f}, {"cutoff", 2000}, {"res", 0.4f}, {"fEnvAmt", 0.35f},
                                  {"fD", 0.4f}, {"fS", 0.4f}, {"aS", 1.0f}, {"dMix", 0.3f} } },
        { "Notch Lead", "Lead", { {"mode", 0.5f}, {"res", 0.65f}, {"cutoff", 1400}, {"fEnvAmt", 0.5f}, {"fD", 0.5f}, {"fS", 0.3f}, {"o2Fine", 10},
                                  {"aS", 1.0f}, {"aR", 0.3f}, {"dMix", 0.2f} } },
        { "X-Mod Lead", "Lead", { {"xmOsc2", 0.2f}, {"xmFreq1", 1}, {"o2Semi", 7}, {"cutoff", 2500}, {"res", 0.3f}, {"fEnvAmt", 0.3f},
                                  {"aS", 1.0f}, {"glide", 0.03f}, {"dMix", 0.2f} } },

        // ---------------- PAD ----------------
        { "Bulut Pad", "Pad", { {"o2Fine", 9}, {"cutoff", 900}, {"res", 0.2f}, {"fEnvAmt", 0.3f}, {"fA", 1.2f}, {"fD", 2.0f}, {"fS", 0.5f}, {"fR", 1.6f},
                                {"aA", 0.9f}, {"aD", 1.0f}, {"aS", 0.9f}, {"aR", 1.8f}, {"chorus", 0.6f}, {"rMix", 0.35f}, {"rSize", 0.85f},
                                {"vintage", 0.5f}, {"lfoAmt", 0.18f}, {"lfoRate", 0.3f}, {"lfoCut", 1} } },
        { "Notch Süpürme", "Pad", { {"mode", 0.5f}, {"res", 0.72f}, {"cutoff", 800}, {"fEnvAmt", 0.1f}, {"lfoCut", 1}, {"lfoAmt", 0.5f}, {"lfoRate", 0.25f},
                                    {"lfoShape", 1}, {"aA", 0.5f}, {"aR", 1.5f}, {"chorus", 0.4f}, {"rMix", 0.3f}, {"o2Fine", 8} } },
        { "Gece Pad", "Pad", { {"o1Shape", 0.25f}, {"o2Shape", 0.25f}, {"o2Fine", 12}, {"cutoff", 600}, {"res", 0.3f}, {"fEnvAmt", 0.25f},
                               {"fA", 2.0f}, {"fD", 3.0f}, {"fS", 0.6f}, {"fR", 3.0f}, {"aA", 1.5f}, {"aS", 1.0f}, {"aR", 3.0f}, {"chorus", 0.7f},
                               {"rMix", 0.5f}, {"rSize", 0.9f}, {"vintage", 0.6f}, {"lfoCut", 1}, {"lfoAmt", 0.2f}, {"lfoRate", 0.15f}, {"lfoShape", 1} } },
        { "Sıcak Pad", "Pad", { {"cutoff", 1200}, {"res", 0.1f}, {"o2Fine", 7}, {"aA", 0.6f}, {"aR", 2.0f}, {"fA", 0.8f}, {"fEnvAmt", 0.2f},
                                {"chorus", 0.5f}, {"rMix", 0.3f}, {"vintage", 0.5f}, {"keyTrk", 0.3f} } },
        { "HP Pad", "Pad", { {"mode", 1.0f}, {"cutoff", 300}, {"res", 0.3f}, {"aA", 1.0f}, {"aR", 2.5f}, {"chorus", 0.6f}, {"rMix", 0.45f},
                             {"o2Fine", 9}, {"fEnvAmt", 0.3f}, {"fA", 1.5f} } },
        { "Pals Pad", "Pad", { {"o1Shape", 1.0f}, {"o2Shape", 1.0f}, {"o1PW", 0.3f}, {"o2PW", 0.4f}, {"lfoPW", 1}, {"lfoCut", 0}, {"lfoAmt", 0.35f},
                               {"lfoRate", 0.3f}, {"cutoff", 1500}, {"aA", 0.8f}, {"aR", 2.0f}, {"chorus", 0.5f}, {"rMix", 0.35f} } },

        // ---------------- KEYS ----------------
        { "Poly Keys", "Keys", { {"o2Shape", 0.8f}, {"cutoff", 1800}, {"res", 0.1f}, {"fEnvAmt", 0.35f}, {"fD", 0.6f}, {"fS", 0.2f},
                                 {"aA", 0.003f}, {"aD", 1.2f}, {"aS", 0.4f}, {"aR", 0.4f}, {"fVel", 0.6f}, {"aVel", 0.6f}, {"chorus", 0.3f}, {"rMix", 0.2f} } },
        { "Klav", "Keys", { {"o1Shape", 1.0f}, {"o1PW", 0.2f}, {"o2Lvl", 0.4f}, {"o2Shape", 1.0f}, {"o2PW", 0.1f}, {"cutoff", 2500}, {"res", 0.2f},
                            {"fEnvAmt", 0.4f}, {"fD", 0.2f}, {"fS", 0.0f}, {"aD", 0.5f}, {"aS", 0.2f}, {"aR", 0.15f}, {"aVel", 0.7f}, {"rMix", 0.1f} } },
        { "Elektrik Piyano", "Keys", { {"o1Shape", 0.0f}, {"o2Shape", 0.0f}, {"o2Oct", 1}, {"o2Lvl", 0.35f}, {"xmOsc2", 0.08f}, {"cutoff", 3000},
                                       {"fEnvAmt", 0.1f}, {"aA", 0.002f}, {"aD", 1.8f}, {"aS", 0.15f}, {"aR", 0.5f}, {"chorus", 0.4f}, {"rMix", 0.2f},
                                       {"aVel", 0.7f}, {"lfoAmp", 1}, {"lfoCut", 0}, {"lfoAmt", 0.2f}, {"lfoRate", 4.5f} } },
        { "Org", "Keys", { {"o1Shape", 0.0f}, {"o2Shape", 0.0f}, {"o2Oct", 1}, {"o2Lvl", 0.6f}, {"subLvl", 0.4f}, {"cutoff", 6000}, {"fEnvAmt", 0.0f},
                           {"aA", 0.005f}, {"aS", 1.0f}, {"aR", 0.08f}, {"chorus", 0.5f}, {"rMix", 0.2f} } },

        // ---------------- PIRINC & YAYLI ----------------
        { "Pirinç", "Pirinç & Yaylı", { {"o2Fine", 5}, {"cutoff", 550}, {"res", 0.15f}, {"fEnvAmt", 0.55f}, {"fA", 0.09f}, {"fD", 0.7f}, {"fS", 0.45f}, {"fR", 0.3f},
                                       {"aA", 0.04f}, {"aS", 0.9f}, {"aR", 0.3f}, {"fVel", 0.5f}, {"chorus", 0.25f}, {"rMix", 0.18f} } },
        { "Pirinç Stab", "Pirinç & Yaylı", { {"fA", 0.02f}, {"fD", 0.3f}, {"fS", 0.2f}, {"fEnvAmt", 0.6f}, {"cutoff", 450}, {"aA", 0.01f}, {"aD", 0.4f},
                                            {"aS", 0.5f}, {"aR", 0.2f}, {"o2Fine", 6}, {"rMix", 0.2f}, {"fVel", 0.6f} } },
        { "Pirinç Duvarı", "Pirinç & Yaylı", { {"unison", 1}, {"uniDetune", 0.3f}, {"cutoff", 500}, {"fEnvAmt", 0.6f}, {"fA", 0.1f}, {"fD", 0.8f},
                                              {"fS", 0.5f}, {"aA", 0.05f}, {"aS", 1.0f}, {"aR", 0.4f}, {"rMix", 0.2f} } },
        { "Yaylılar", "Pirinç & Yaylı", { {"o2Fine", 10}, {"cutoff", 2200}, {"res", 0.05f}, {"fEnvAmt", 0.1f}, {"aA", 0.5f}, {"aS", 0.9f}, {"aR", 1.2f},
                                         {"chorus", 0.8f}, {"rMix", 0.4f}, {"lfoFreq", 1}, {"lfoCut", 0}, {"lfoAmt", 0.08f}, {"lfoRate", 5.0f}, {"vintage", 0.5f} } },

        // ---------------- PLUCK ----------------
        { "Pluck", "Pluck", { {"cutoff", 600}, {"res", 0.3f}, {"fEnvAmt", 0.7f}, {"fA", 0.001f}, {"fD", 0.18f}, {"fS", 0.0f}, {"aA", 0.001f},
                              {"aD", 0.35f}, {"aS", 0.0f}, {"aR", 0.3f}, {"rMix", 0.3f}, {"dMix", 0.25f}, {"dTime", 0.375f} } },
        { "Cam Pluck", "Pluck", { {"o1Shape", 0.0f}, {"o2Shape", 1.0f}, {"o2Oct", 1}, {"cutoff", 1500}, {"res", 0.5f}, {"fEnvAmt", 0.5f}, {"fD", 0.12f},
                                  {"fS", 0.0f}, {"aD", 0.5f}, {"aS", 0.0f}, {"aR", 0.4f}, {"rMix", 0.4f}, {"dMix", 0.3f} } },
        { "X-Mod Çan", "Pluck", { {"xmOsc2", 0.35f}, {"xmFreq1", 1}, {"o1Shape", 0.0f}, {"o2Shape", 0.0f}, {"o2Oct", 1}, {"o2Semi", 7}, {"o2Fine", 0}, {"o2Lvl", 0.0f},
                                  {"cutoff", 6000}, {"fEnvAmt", 0.0f}, {"aA", 0.002f}, {"aD", 1.6f}, {"aS", 0.0f}, {"aR", 1.3f}, {"rMix", 0.35f}, {"keyTrk", 1.0f} } },
        { "Kalimba", "Pluck", { {"o1Shape", 0.0f}, {"o2Shape", 0.0f}, {"o2Oct", 2}, {"o2Lvl", 0.2f}, {"xmOsc2", 0.12f}, {"cutoff", 4000}, {"fEnvAmt", 0.2f},
                                {"fD", 0.1f}, {"aA", 0.001f}, {"aD", 0.6f}, {"aS", 0.0f}, {"aR", 0.5f}, {"rMix", 0.25f} } },

        // ---------------- ARPEJ & SEQ ----------------
        { "Acid Hat", "Arpej & Seq", { {"o1Oct", -1}, {"o2Lvl", 0.0f}, {"cutoff", 260}, {"res", 0.8f}, {"fEnvAmt", 0.6f}, {"fA", 0.001f}, {"fD", 0.22f},
                                      {"fS", 0.0f}, {"aS", 1.0f}, {"aR", 0.06f}, {"rMix", 0.0f}, {"dMix", 0.15f}, {"dTime", 0.375f},
                                      {"seqMode", 2}, {"seqRate", 3}, {"seqGate", 0.5f}, {"seqAccent", 0.5f} }, 1 },
        { "Arp Kristal", "Arpej & Seq", { {"cutoff", 900}, {"res", 0.35f}, {"fEnvAmt", 0.6f}, {"fD", 0.2f}, {"fS", 0.0f}, {"aD", 0.4f}, {"aS", 0.0f},
                                         {"aR", 0.3f}, {"rMix", 0.35f}, {"dMix", 0.3f}, {"dTime", 0.375f},
                                         {"seqMode", 1}, {"arpPat", 0}, {"arpOct", 2}, {"seqRate", 3}, {"harmMode", 1}, {"harmChord", 7} } },
        { "Trance Gate Pad", "Arpej & Seq", { {"o2Fine", 9}, {"cutoff", 1600}, {"res", 0.2f}, {"fEnvAmt", 0.1f}, {"aA", 0.005f}, {"aS", 1.0f}, {"aR", 0.05f},
                                             {"chorus", 0.5f}, {"rMix", 0.3f}, {"seqMode", 2}, {"seqRate", 3}, {"seqGate", 0.8f},
                                             {"harmMode", 1}, {"harmChord", 4} }, 6 },
        { "Oktav Bas Seq", "Arpej & Seq", { {"o1Oct", -1}, {"o2Oct", -1}, {"subLvl", 0.4f}, {"cutoff", 500}, {"res", 0.3f}, {"fEnvAmt", 0.5f}, {"fD", 0.15f},
                                           {"fS", 0.1f}, {"aS", 1.0f}, {"aR", 0.05f}, {"rMix", 0.0f}, {"seqMode", 2}, {"seqRate", 3}, {"seqGate", 0.55f} }, 3 },
        { "Arp Yukarı-Aşağı", "Arpej & Seq", { {"o2Shape", 0.8f}, {"cutoff", 2000}, {"fEnvAmt", 0.35f}, {"fD", 0.3f}, {"fS", 0.2f}, {"aD", 0.5f}, {"aS", 0.3f},
                                              {"aR", 0.3f}, {"rMix", 0.25f}, {"dMix", 0.2f}, {"seqMode", 1}, {"arpPat", 2}, {"arpOct", 3}, {"seqRate", 4} } },
        { "Hicaz Arp", "Arpej & Seq", { {"cutoff", 1200}, {"res", 0.35f}, {"fEnvAmt", 0.55f}, {"fD", 0.2f}, {"fS", 0.0f}, {"aD", 0.45f}, {"aS", 0.0f},
                                       {"aR", 0.35f}, {"rMix", 0.35f}, {"dMix", 0.25f}, {"seqMode", 1}, {"arpPat", 2}, {"arpOct", 2}, {"seqRate", 3},
                                       {"harmMode", 2}, {"harmScale", 7}, {"harmKey", 2}, {"harmVoices", 3} } },
        { "Hicaz Seq", "Arpej & Seq", { {"o1Shape", 0.7f}, {"cutoff", 1500}, {"res", 0.3f}, {"fEnvAmt", 0.4f}, {"fD", 0.25f}, {"fS", 0.1f}, {"aS", 0.8f},
                                       {"aR", 0.2f}, {"rMix", 0.3f}, {"dMix", 0.2f}, {"seqMode", 2}, {"seqRate", 3}, {"harmMode", 2}, {"harmScale", 7},
                                       {"harmKey", 2}, {"harmVoices", 1} }, 11 },
        { "Akor Stab Seq", "Arpej & Seq", { {"fA", 0.02f}, {"fD", 0.3f}, {"fS", 0.2f}, {"fEnvAmt", 0.6f}, {"cutoff", 600}, {"aA", 0.005f}, {"aS", 0.8f},
                                           {"aR", 0.15f}, {"rMix", 0.25f}, {"dMix", 0.25f}, {"dTime", 0.375f}, {"seqMode", 2}, {"seqRate", 3},
                                           {"seqGate", 0.4f}, {"harmMode", 1}, {"harmChord", 8} }, 4 },
        { "Strum Gitar", "Arpej & Seq", { {"o1Shape", 0.6f}, {"cutoff", 1800}, {"fEnvAmt", 0.4f}, {"fD", 0.2f}, {"fS", 0.1f}, {"aD", 0.8f}, {"aS", 0.1f},
                                         {"aR", 0.5f}, {"rMix", 0.3f}, {"harmMode", 2}, {"harmVoices", 4}, {"harmSpread", 1}, {"harmStrum", 35} } },

        // ---------------- FX ----------------
        { "BP Vokal", "FX", { {"bp", 1}, {"cutoff", 1100}, {"res", 0.6f}, {"lfoCut", 1}, {"lfoAmt", 0.25f}, {"lfoRate", 2.0f}, {"fEnvAmt", 0.2f},
                              {"aA", 0.08f}, {"aR", 0.6f}, {"chorus", 0.3f}, {"rMix", 0.25f} } },
        { "Rüzgar", "FX", { {"noise", 1.0f}, {"o1Lvl", 0.0f}, {"o2Lvl", 0.0f}, {"bp", 1}, {"cutoff", 1200}, {"res", 0.7f}, {"lfoCut", 1}, {"lfoAmt", 0.5f},
                            {"lfoRate", 0.1f}, {"aA", 1.5f}, {"aR", 2.5f}, {"rMix", 0.5f}, {"fEnvAmt", 0.0f} } },
        { "Siren", "FX", { {"lfoFreq", 1}, {"lfoAmt", 0.7f}, {"lfoRate", 0.5f}, {"lfoShape", 1}, {"lfoCut", 0}, {"cutoff", 4000}, {"aS", 1.0f},
                           {"dMix", 0.3f}, {"rMix", 0.3f} } },
        { "Rastgele Bloklar", "FX", { {"lfoShape", 5}, {"lfoCut", 1}, {"lfoAmt", 0.6f}, {"lfoRate", 6.0f}, {"res", 0.7f}, {"cutoff", 900}, {"aS", 1.0f},
                                      {"dMix", 0.35f} } },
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
