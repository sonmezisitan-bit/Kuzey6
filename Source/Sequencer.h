// Kuzey 6 - arpej, adim sequencer ve harmonizer (JUCE'den bagimsiz, ses thread'inde bellek ayirmaz)
#pragma once
#include <array>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <limits>

namespace kz
{
constexpr int kMaxSteps = 32;

struct SeqStep { bool on = true; int note = 0; bool accent = false; bool tie = false; };

inline uint32_t packStep (const SeqStep& s)
{
    return (s.on ? 1u : 0u) | (s.accent ? 2u : 0u) | (s.tie ? 4u : 0u) | ((uint32_t) (std::clamp (s.note, -48, 48) + 64) << 8);
}
inline SeqStep unpackStep (uint32_t v)
{
    SeqStep s; s.on = (v & 1u) != 0; s.accent = (v & 2u) != 0; s.tie = (v & 4u) != 0; s.note = (int) ((v >> 8) & 0xFFu) - 64;
    return s;
}

struct SeqSettings
{
    int mode = 0;          // 0 kapali, 1 arpej, 2 step sequencer
    int arpPattern = 0;    // 0 yukari, 1 asagi, 2 yukari-asagi, 3 asagi-yukari, 4 rastgele, 5 calinan sira, 6 akor
    int octaves = 1;       // 1..4
    int rate = 3;          // 0 1/4, 1 1/8, 2 1/8T, 3 1/16, 4 1/16T, 5 1/32
    float gate = 0.6f, swing = 0.0f, accent = 0.3f, bpm = 120.0f;
    bool latch = false;
    int length = 16, direction = 0;     // 0 ileri, 1 geri, 2 ping-pong, 3 rastgele
    int harmMode = 0;      // 0 kapali, 1 akor, 2 diyatonik
    int chord = 3, key = 0, scale = 0, voices = 3;
    bool spread = false;
    float strumMs = 0.0f;
};

inline double rateBeats (int r)
{
    static const double v[6] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125 };
    return v[std::clamp (r, 0, 5)];
}

//==============================================================================
// Harmonizer
inline int chordNotes (int idx, int* out)
{
    static const int t[14][5] = {
        { 0, 12 }, { 0, 7 }, { 0, 7, 12 }, { 0, 4, 7 }, { 0, 3, 7 }, { 0, 2, 7 }, { 0, 5, 7 },
        { 0, 4, 7, 11 }, { 0, 3, 7, 10 }, { 0, 4, 7, 10 }, { 0, 4, 7, 14 }, { 0, 3, 7, 10, 14 }, { 0, 3, 6 }, { 0, 4, 8 } };
    static const int n[14] = { 2, 2, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 3, 3 };
    idx = std::clamp (idx, 0, 13);
    for (int i = 0; i < n[idx]; ++i) out[i] = t[idx][i];
    return n[idx];
}

inline int scaleNotes (int idx, const int*& tones)
{
    static const int s[10][7] = {
        { 0, 2, 4, 5, 7, 9, 11 }, { 0, 2, 3, 5, 7, 8, 10 }, { 0, 2, 3, 5, 7, 9, 10 }, { 0, 1, 3, 5, 7, 8, 10 },
        { 0, 2, 4, 6, 7, 9, 11 }, { 0, 2, 4, 5, 7, 9, 10 }, { 0, 2, 3, 5, 7, 8, 11 }, { 0, 1, 4, 5, 7, 8, 10 },
        { 0, 2, 4, 7, 9 }, { 0, 3, 5, 7, 10 } };
    static const int n[10] = { 7, 7, 7, 7, 7, 7, 7, 7, 5, 5 };
    idx = std::clamp (idx, 0, 9);
    tones = s[idx];
    return n[idx];
}

// Notayi diziye oturtur; derece ve oktavi dondurur
inline int quantizeToScale (int note, int key, int scale, int* degreeOut = nullptr, int* octOut = nullptr)
{
    const int* tones; const int n = scaleNotes (scale, tones);
    const int rel = note - key;
    const int oct = (int) std::floor (rel / 12.0);
    const int pc = rel - oct * 12;
    int deg = 0;
    for (int i = 0; i < n; ++i) if (tones[i] <= pc) deg = i;
    // en yakin dereceye yuvarla (yukaridaki daha yakinsa onu sec)
    const int down = tones[deg];
    const int upTone = deg + 1 < n ? tones[deg + 1] : 12;
    int o = oct;
    if (upTone - pc < pc - down) { deg = deg + 1; if (deg >= n) { deg = 0; ++o; } }
    if (degreeOut) *degreeOut = deg;
    if (octOut) *octOut = o;
    return key + o * 12 + tones[deg];
}

// Bir notayi ayarlara gore 1-6 notaya cevirir
inline int harmonize (int note, const SeqSettings& s, int* out)
{
    int count = 0;
    if (s.harmMode == 1)
    {
        int iv[5]; const int n = chordNotes (s.chord, iv);
        for (int i = 0; i < n; ++i) out[count++] = note + iv[i];
    }
    else if (s.harmMode == 2)
    {
        const int* tones; const int sn = scaleNotes (s.scale, tones);
        int deg = 0, oct = 0;
        quantizeToScale (note, s.key, s.scale, &deg, &oct);
        const int v = std::clamp (s.voices, 1, 4);
        for (int i = 0; i < v; ++i)
        {
            const int d = deg + 2 * i;
            out[count++] = s.key + (oct + d / sn) * 12 + tones[d % sn];
        }
    }
    else out[count++] = note;

    if (s.spread && count >= 3) out[1] += 12;
    int k = 0;
    for (int i = 0; i < count; ++i) if (out[i] >= 0 && out[i] <= 127) out[k++] = out[i];
    std::sort (out, out + k);
    return k;
}

//==============================================================================
struct HostTime { bool playing = false; double bpm = 120.0, ppq = 0.0; };

class NoteGen
{
public:
    SeqSettings s;
    std::array<SeqStep, kMaxSteps> steps {};

    void prepare (double sampleRate) { fs = sampleRate; panicState(); }
    int currentStep() const { return playStep; }

    // in: nota olaylari (offset sirali). out(offset, note, vel, isOn)
    template <class Out>
    void process (int n, const int* inOffset, const int* inNote, const float* inVel, int nIn, const HostTime& ht, Out&& out)
    {
        if (s.mode != lastMode)
        {
            releaseAll (0, out);
            for (int i = 0; i < 128; ++i) { physical[(size_t) i] = false; }
            nHeld = 0; nPhysical = 0; running = false; playStep = -1; lastMode = s.mode;
        }
        if (s.mode != 0 && ! s.latch && nPhysical == 0 && nHeld > 0) stop (0, out);

        const bool hostSync = ht.playing && ht.bpm > 1.0;
        const double bpm = hostSync ? ht.bpm : (double) std::clamp (s.bpm, 20.0f, 400.0f);
        const double ppqPerSample = bpm / 60.0 / fs;
        const double stepLen = rateBeats (s.rate);

        if (running && s.mode != 0)
        {
            if (hostSync)
            {
                if (! wasHost || std::abs (ht.ppq - expectedPpq) > 0.02) alignTo (ht.ppq, stepLen);
            }
            else if (wasHost) { freePpq = 0.0; stepIndex = 0; nextStepPpq = 0.0; }
        }
        wasHost = hostSync;

        int ei = 0;
        for (int i = 0; i < n; ++i)
        {
            // 1) zamani gelen nota kapanislari
            for (int a = 0; a < nAct;)
            {
                if (act[(size_t) a].offAt <= clock) { out (i, act[(size_t) a].note, 0.0f, false); act[(size_t) a] = act[(size_t) --nAct]; }
                else ++a;
            }
            // 2) giris olaylari
            while (ei < nIn && inOffset[ei] <= i)
            {
                handleInput (i, inNote[ei], inVel[ei], hostSync, ht, ppqPerSample, stepLen, out);
                ++ei;
            }
            // 3) sequencer adimi
            if (running && s.mode != 0)
            {
                const double ppq = hostSync ? ht.ppq + i * ppqPerSample : freePpq;
                if (ppq + 1e-9 >= nextStepPpq)
                {
                    fireStep (i, stepLen / ppqPerSample, out);
                    ++stepIndex;
                    nextStepPpq = stepPpq (stepIndex, stepLen);
                    if (nextStepPpq <= ppq) { stepIndex = (int64_t) std::floor (ppq / stepLen) + 1; nextStepPpq = stepPpq (stepIndex, stepLen); }
                }
                if (! hostSync) freePpq += ppqPerSample;
            }
            // 4) strum ile geciktirilen notalar
            for (int p = 0; p < nPend;)
            {
                if (pend[(size_t) p].at <= clock)
                {
                    const auto pe = pend[(size_t) p];
                    pend[(size_t) p] = pend[(size_t) --nPend];
                    out (i, pe.note, pe.vel, true);
                    addAct (pe.note, pe.len < 0 ? kForever : clock + pe.len);
                }
                else ++p;
            }
            ++clock;
        }
        while (ei < nIn) { handleInput (n - 1, inNote[ei], inVel[ei], hostSync, ht, ppqPerSample, stepLen, out); ++ei; }
        expectedPpq = ht.ppq + n * ppqPerSample;
    }

    template <class Out>
    void panic (Out&& out)
    {
        releaseAll (0, out);
        for (auto& p : physical) p = false;
        nHeld = 0; nPhysical = 0; running = false; playStep = -1;
    }

private:
    static constexpr int64_t kForever = std::numeric_limits<int64_t>::max() / 2;
    struct Held { int note; float vel; uint32_t order; };
    struct Act { int note; int64_t offAt; };
    struct Pend { int note; float vel; int64_t at; int64_t len; };

    double fs = 48000.0;
    std::array<Held, 32> held {}; int nHeld = 0, nPhysical = 0;
    std::array<bool, 128> physical {};
    std::array<std::array<int, 6>, 128> map {}; std::array<int, 128> mapN {};
    std::array<Act, 96> act {}; int nAct = 0;
    std::array<Pend, 96> pend {}; int nPend = 0;
    int64_t clock = 0, stepIndex = 0;
    double freePpq = 0.0, nextStepPpq = 0.0, expectedPpq = 0.0;
    bool running = false, wasHost = false;
    int arpCounter = 0, playStep = -1, lastMode = -1, pingDir = 1;
    uint32_t order = 0, rng = 0x12345678u;

    uint32_t rand32() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

    void panicState() { nHeld = 0; nPhysical = 0; nAct = 0; nPend = 0; running = false; playStep = -1; for (auto& p : physical) p = false; for (auto& m : mapN) m = 0; }

    double stepPpq (int64_t idx, double stepLen) const
    {
        double p = (double) idx * stepLen;
        if (idx & 1) p += s.swing * stepLen * 0.5;
        return p;
    }
    void alignTo (double ppq, double stepLen)
    {
        stepIndex = (int64_t) std::ceil (ppq / stepLen - 1e-6);
        nextStepPpq = stepPpq (stepIndex, stepLen);
        if (nextStepPpq < ppq - 1e-9) { ++stepIndex; nextStepPpq = stepPpq (stepIndex, stepLen); }
    }

    void addAct (int note, int64_t offAt)
    {
        for (int a = 0; a < nAct; ++a) if (act[(size_t) a].note == note) { act[(size_t) a].offAt = offAt; return; }
        if (nAct < (int) act.size()) act[(size_t) nAct++] = { note, offAt };
    }

    template <class Out>
    void releaseAll (int off, Out&& out)
    {
        for (int a = 0; a < nAct; ++a) out (off, act[(size_t) a].note, 0.0f, false);
        nAct = 0; nPend = 0;
        for (int i = 0; i < 128; ++i) mapN[(size_t) i] = 0;
    }

    template <class Out>
    void stop (int off, Out&& out)
    {
        releaseAll (off, out);
        nHeld = 0; running = false; playStep = -1;
    }

    template <class Out>
    void emit (int off, const int* notes, int count, float vel, int64_t len, Out&& out)
    {
        const int64_t strum = (int64_t) (s.strumMs * 0.001 * fs);
        for (int k = 0; k < count; ++k)
        {
            if (k == 0 || strum <= 0)
            {
                out (off, notes[k], vel, true);
                addAct (notes[k], len < 0 ? kForever : clock + len);
            }
            else if (nPend < (int) pend.size())
                pend[(size_t) nPend++] = { notes[k], vel, clock + strum * k, len };
        }
    }

    template <class Out>
    void handleInput (int off, int note, float vel, bool hostSync, const HostTime& ht, double ppqPerSample, double stepLen, Out&& out)
    {
        note = std::clamp (note, 0, 127);
        const bool on = vel > 0.0f;

        if (s.mode == 0)   // dogrudan calma (harmonizer ile)
        {
            if (on)
            {
                if (mapN[(size_t) note] > 0)
                {
                    for (int k = 0; k < mapN[(size_t) note]; ++k) out (off, map[(size_t) note][(size_t) k], 0.0f, false);
                    mapN[(size_t) note] = 0;
                }
                int notes[6]; const int c = harmonize (note, s, notes);
                for (int k = 0; k < c; ++k) map[(size_t) note][(size_t) k] = notes[k];
                mapN[(size_t) note] = c;
                emit (off, notes, c, vel, -1, out);
            }
            else
            {
                for (int k = 0; k < mapN[(size_t) note]; ++k)
                {
                    const int g = map[(size_t) note][(size_t) k];
                    out (off, g, 0.0f, false);
                    for (int a = 0; a < nAct;) { if (act[(size_t) a].note == g) act[(size_t) a] = act[(size_t) --nAct]; else ++a; }
                    for (int p = 0; p < nPend;) { if (pend[(size_t) p].note == g) pend[(size_t) p] = pend[(size_t) --nPend]; else ++p; }
                }
                mapN[(size_t) note] = 0;
            }
            return;
        }

        // arpej / sequencer
        if (on)
        {
            if (s.latch && nPhysical == 0) nHeld = 0;   // latch: yeni cumle
            if (! physical[(size_t) note]) { physical[(size_t) note] = true; ++nPhysical; }
            bool found = false;
            for (int h = 0; h < nHeld; ++h) if (held[(size_t) h].note == note) { held[(size_t) h].vel = vel; held[(size_t) h].order = ++order; found = true; }
            if (! found && nHeld < (int) held.size()) held[(size_t) nHeld++] = { note, vel, ++order };
            if (! running)
            {
                running = true; arpCounter = 0; pingDir = 1;
                if (hostSync) alignTo (ht.ppq + off * ppqPerSample, stepLen);
                else { freePpq = 0.0; stepIndex = 0; nextStepPpq = 0.0; }
            }
        }
        else
        {
            if (physical[(size_t) note]) { physical[(size_t) note] = false; --nPhysical; }
            if (! s.latch)
            {
                for (int h = 0; h < nHeld; ++h) if (held[(size_t) h].note == note) { held[(size_t) h] = held[(size_t) --nHeld]; break; }
                if (nHeld == 0) stop (off, out);
            }
        }
    }

    int stepPosition (int64_t idx)
    {
        const int L = std::clamp (s.length, 1, kMaxSteps);
        switch (s.direction)
        {
            case 1:  return L - 1 - (int) (idx % L);
            case 2:  { const int period = std::max (1, 2 * L - 2); const int p = (int) (idx % period); return p < L ? p : period - p; }
            case 3:  return (int) (rand32() % (uint32_t) L);
            default: return (int) (idx % L);
        }
    }

    template <class Out>
    void fireStep (int off, double stepSamples, Out&& out)
    {
        if (nHeld == 0) return;
        const int pos = stepPosition (stepIndex);
        playStep = pos;
        const SeqStep st = steps[(size_t) pos];
        const int64_t len = std::max<int64_t> (1, (int64_t) (stepSamples * std::clamp (s.gate, 0.02f, 1.0f)));

        if (! st.on) return;
        if (st.tie && nAct > 0)
        {
            for (int a = 0; a < nAct; ++a) act[(size_t) a].offAt = clock + len;
            return;
        }

        // son basilan nota = kok
        int last = 0; float vel = 0.8f; uint32_t best = 0;
        for (int h = 0; h < nHeld; ++h) if (held[(size_t) h].order >= best) { best = held[(size_t) h].order; last = held[(size_t) h].note; vel = held[(size_t) h].vel; }
        vel = st.accent ? std::min (1.0f, vel + s.accent) : vel * (1.0f - s.accent * 0.4f);

        int notes[24]; int count = 0;
        if (s.mode == 2)
        {
            int root = last + st.note;
            if (s.harmMode == 2) root = quantizeToScale (root, s.key, s.scale);
            count = harmonize (std::clamp (root, 0, 127), s, notes);
        }
        else
        {
            int pool[24]; int np = 0;
            // sirali (calinis sirasina gore veya perdeye gore) havuz
            Held hs[32]; for (int h = 0; h < nHeld; ++h) hs[h] = held[(size_t) h];
            if (s.arpPattern == 5) std::sort (hs, hs + nHeld, [] (const Held& a, const Held& b) { return a.order < b.order; });
            else std::sort (hs, hs + nHeld, [] (const Held& a, const Held& b) { return a.note < b.note; });
            const int oct = std::clamp (s.octaves, 1, 4);
            for (int o = 0; o < oct && np < 24; ++o)
                for (int h = 0; h < nHeld && np < 24; ++h)
                {
                    int hn[6]; const int c = harmonize (hs[h].note, s, hn);
                    for (int k = 0; k < c && np < 24; ++k)
                    {
                        const int v = hn[k] + 12 * o;
                        if (v > 127) continue;
                        bool dup = false; for (int q = 0; q < np; ++q) if (pool[q] == v) dup = true;
                        if (! dup) pool[np++] = v;
                    }
                }
            if (s.arpPattern != 5) std::sort (pool, pool + np);
            if (np == 0) return;

            if (s.arpPattern == 6) { count = std::min (np, 6); for (int k = 0; k < count; ++k) notes[k] = pool[k]; }
            else
            {
                const int c = arpCounter++;
                int idx;
                switch (s.arpPattern)
                {
                    case 1:  idx = np - 1 - c % np; break;
                    case 2:  { const int per = std::max (1, 2 * np - 2); const int p = c % per; idx = p < np ? p : per - p; break; }
                    case 3:  { const int per = std::max (1, 2 * np - 2); const int p = c % per; idx = np - 1 - (p < np ? p : per - p); break; }
                    case 4:  idx = (int) (rand32() % (uint32_t) np); break;
                    default: idx = c % np; break;
                }
                notes[0] = pool[std::clamp (idx, 0, np - 1)]; count = 1;
            }
        }

        // onceki notalari kapat, yenileri cal
        for (int a = 0; a < nAct; ++a) out (off, act[(size_t) a].note, 0.0f, false);
        nAct = 0; nPend = 0;
        emit (off, notes, count, vel, len, out);
    }
};

//==============================================================================
struct SeqPattern { const char* name; int notes[16]; uint8_t on[16]; uint8_t acc[16]; uint8_t tie[16]; };

inline const SeqPattern* seqPatterns (int& count)
{
    static const SeqPattern p[] = {
        { "Düz 16'lık",     { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 },      { 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1 }, { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, {} },
        { "Acid 1",         { 0,0,12,0, 0,3,0,15, 0,0,12,10, 0,7,0,5 },  { 1,0,1,1, 0,1,1,1, 1,0,1,1, 0,1,1,1 }, { 1,0,0,0, 0,1,0,1, 0,0,1,0, 0,1,0,0 }, { 0,0,0,1, 0,0,0,0, 0,0,0,1, 0,0,0,0 } },
        { "Acid 2",         { 0,12,0,0, 7,0,10,12, 0,0,3,0, 5,7,0,-2 },  { 1,1,0,1, 1,0,1,1, 1,0,1,0, 1,1,0,1 }, { 0,1,0,0, 1,0,0,1, 1,0,0,0, 0,1,0,0 }, { 0,0,0,0, 0,0,1,0, 0,0,0,0, 1,0,0,0 } },
        { "Oktav Zıplama",  { 0,12,0,12, 0,12,0,12, 0,12,0,12, 0,12,0,12 }, { 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1 }, { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, {} },
        { "Offbeat",        { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 },      { 0,0,1,0, 0,0,1,0, 0,0,1,0, 0,0,1,0 }, { 0,0,1,0, 0,0,0,0, 0,0,1,0, 0,0,0,0 }, {} },
        { "Arp 1-3-5-8",    { 0,4,7,12, 7,4,0,4, 7,12,16,12, 7,4,0,-5 }, { 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1 }, { 1,0,0,0, 0,0,0,0, 1,0,0,0, 0,0,0,0 }, {} },
        { "Trance Gate",    { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 },      { 1,1,0,1, 1,0,1,1, 1,1,0,1, 1,0,1,0 }, { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, {} },
        { "Breakbeat",      { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 },      { 1,0,0,1, 0,0,1,0, 0,1,0,0, 1,0,1,0 }, { 1,0,0,0, 0,0,1,0, 0,0,0,0, 1,0,0,0 }, {} },
        { "Minör Melodi",   { 0,3,7,10, 12,10,7,3, 0,-2,3,7, 5,3,2,-2 }, { 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1 }, { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, {} },
        { "Dörtlük",        { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 },      { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, { 1,0,0,0, 0,0,0,0, 1,0,0,0, 0,0,0,0 }, {} },
        { "Bas Yürüyüşü",   { 0,0,7,0, 5,0,3,0, 0,0,7,0, 10,0,12,0 },    { 1,0,1,0, 1,0,1,0, 1,0,1,0, 1,0,1,0 }, { 1,0,0,0, 0,0,0,0, 1,0,0,0, 0,0,0,0 }, {} },
        { "Hicaz Motif",    { 0,1,4,5, 7,5,4,1, 0,1,4,7, 8,7,5,4 },      { 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1 }, { 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0 }, { 0,0,0,0, 0,0,0,1, 0,0,0,0, 0,0,0,1 } },
    };
    count = (int) (sizeof (p) / sizeof (p[0]));
    return p;
}

inline void applyPattern (int idx, std::array<SeqStep, kMaxSteps>& st)
{
    int n; const SeqPattern* p = seqPatterns (n);
    idx = std::clamp (idx, 0, n - 1);
    for (int i = 0; i < kMaxSteps; ++i)
    {
        const int j = i % 16;
        st[(size_t) i] = { p[idx].on[j] != 0, p[idx].notes[j], p[idx].acc[j] != 0, p[idx].tie[j] != 0 };
    }
}
} // namespace kz
