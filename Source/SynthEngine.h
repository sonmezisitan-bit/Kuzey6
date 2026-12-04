// Kuzey 6 - polifonik analog tarzi synth motoru
// JUCE'den bagimsizdir: sadece standart C++ kullanir.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <array>
#include <vector>
#include <algorithm>

namespace kz
{
constexpr float kPi = 3.14159265358979f;
inline float clampf (float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
inline float softClip (float x) { x = clampf (x, -3.0f, 3.0f); const float x2 = x * x; return x * (27.0f + x2) / (27.0f + 9.0f * x2); }
inline float midiToHz (float m) { return 440.0f * std::exp2 ((m - 69.0f) / 12.0f); }

//==============================================================================
struct Params
{
    // Osilator 1
    float o1Shape = 0.5f, o1PW = 0.5f; int o1Oct = 0;
    // Osilator 2
    float o2Shape = 0.5f, o2PW = 0.5f; int o2Oct = 0; float o2Semi = 0.0f, o2Fine = 6.0f;
    bool o2Lo = false, o2KeyTrk = true, sync = false;
    // Mikser
    float o1Lvl = 0.8f, o2Lvl = 0.7f, subLvl = 0.0f, noise = 0.0f;
    // X-Mod
    float xmFenv = 0.0f, xmOsc2 = 0.0f; bool xmFreq1 = true, xmShape1 = false, xmCut = false;
    // Filtre
    float cutoff = 2500.0f, res = 0.25f, mode = 0.0f; bool bp = false;
    float fEnvAmt = 0.35f, keyTrk = 0.5f, fVel = 0.3f;
    float fA = 0.005f, fD = 0.45f, fS = 0.3f, fR = 0.35f;
    // Amfi
    float aA = 0.005f, aD = 0.4f, aS = 0.85f, aR = 0.35f, aVel = 0.4f;
    // LFO
    float lfoRate = 4.0f; int lfoShape = 0; float lfoAmt = 0.0f;
    bool lfoFreq = false, lfoPW = false, lfoCut = true, lfoAmp = false;
    // Genel
    float glide = 0.0f; bool unison = false; float uniDetune = 0.25f, vintage = 0.3f, master = 0.7f, bendRange = 2.0f;
    // Efektler
    float chorus = 0.0f, dTime = 0.35f, dFb = 0.35f, dMix = 0.0f, rSize = 0.6f, rMix = 0.15f;
};

//==============================================================================
struct Rng
{
    uint32_t s = 0x9E3779B9u;
    float next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float) (s & 0xFFFFFF) / 8388608.0f - 1.0f; } // -1..1
};

inline float polyBlep (float t, float dt)
{
    if (t < dt)        { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

// Surekli degisken dalga formu: 0 = ucgen, 0.5 = testere, 1 = pals
struct Osc
{
    float ph = 0.0f;

    float render (float dt, float shape, float pw) const
    {
        const float t = ph;
        float saw = 2.0f * t - 1.0f - polyBlep (t, dt);
        float tri = 1.0f - 4.0f * std::fabs (t - 0.5f);
        float t2 = t - pw; if (t2 < 0.0f) t2 += 1.0f;
        float pul = (t < pw ? 1.0f : -1.0f) + polyBlep (t, dt) - polyBlep (t2, dt) - (2.0f * pw - 1.0f);
        if (shape < 0.5f) { const float m = shape * 2.0f; return tri + (saw - tri) * m; }
        const float m = (shape - 0.5f) * 2.0f;
        return saw + (pul - saw) * m;
    }

    // true donerse faz bu ornekte basa sardi; frac: sarmadan sonra gecen kesir (sync icin)
    bool advance (float dt, float& frac)
    {
        ph += dt;
        if (ph >= 1.0f) { ph -= 1.0f; if (ph >= 1.0f) ph = 0.0f; frac = ph / dt; return true; }
        return false;
    }
};

// 2 kutuplu durum degiskenli filtre (TPT / Cytomic) - SEM tarzi LP / Notch / HP / BP
struct SVF
{
    float ic1 = 0.0f, ic2 = 0.0f;
    void reset() { ic1 = ic2 = 0.0f; }
    void process (float x, float g, float k, float& lp, float& bp, float& hp)
    {
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1, a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        ic1 = softClip (ic1 * 0.6f) / 0.6f; // OTA doygunlugu: yuksek rezonansta sicak ve kararli
        lp = v2; bp = v1; hp = x - k * v1 - v2;
    }
};

struct Env
{
    enum Stage { Idle, Attack, Decay, Release };
    Stage st = Idle; float v = 0.0f;
    float aCoef = 0, aBase = 0, dCoef = 0, rCoef = 0, sus = 0;

    void set (float a, float d, float s, float r, float fs)
    {
        const float ov = 0.3f; // analog tarzi asim hedefi
        aCoef = std::exp (-std::log ((1.0f + ov) / ov) / (std::max (a, 0.0005f) * fs));
        aBase = (1.0f + ov) * (1.0f - aCoef);
        dCoef = std::exp (-4.6f / (std::max (d, 0.001f) * fs));
        rCoef = std::exp (-4.6f / (std::max (r, 0.001f) * fs));
        sus = s;
    }
    void gateOn()  { st = Attack; }
    void gateOff() { if (st != Idle) st = Release; }
    float tick()
    {
        switch (st)
        {
            case Attack:  v = aBase + v * aCoef; if (v >= 1.0f) { v = 1.0f; st = Decay; } break;
            case Decay:   v = sus + (v - sus) * dCoef; break;
            case Release: v *= rCoef; if (v < 1.0e-5f) { v = 0.0f; st = Idle; } break;
            case Idle:    break;
        }
        return v;
    }
};

//==============================================================================
struct Voice
{
    int note = -1; float vel = 0.0f; bool gate = false, sustained = false; uint64_t age = 0;
    float curPitch = 60.0f, tgtPitch = 60.0f, uniOffset = 0.0f, pan = 0.0f;
    Osc o1, o2; bool sub = false; float o2prev = 0.0f;
    SVF filt; Env fenv, aenv;
    float drift1 = 0, drift2 = 0, cutDrift = 0, slow1 = 0, slow2 = 0;
    Rng rng;

    bool active() const { return aenv.st != Env::Idle; }

    void start (int n, float velocity, bool glideFrom, bool retrigger)
    {
        if (! active() || ! glideFrom) curPitch = (float) n + uniOffset;
        note = n; vel = velocity; gate = true; sustained = false; tgtPitch = (float) n + uniOffset;
        if (retrigger || ! active())
        {
            if (! active()) { o1.ph = (rng.next() + 1.0f) * 0.5f; o2.ph = (rng.next() + 1.0f) * 0.5f; filt.reset(); }
            fenv.gateOn(); aenv.gateOn();
        }
    }
    void release() { gate = false; fenv.gateOff(); aenv.gateOff(); }

    void render (float* L, float* R, int n, const Params& p, const float* lfo, float bend, float fs, float glideCoef, float noiseSeedMix)
    {
        if (! active()) return;
        fenv.set (p.fA, p.fD, p.fS, p.fR, fs);
        aenv.set (p.aA, p.aD, p.aS, p.aR, fs);

        const float velAmp = 1.0f - p.aVel + p.aVel * vel;
        const float velFlt = 1.0f - p.fVel + p.fVel * vel;
        const float baseCut = std::log2 (p.cutoff) + cutDrift;
        const float gl = 1.0f - pan * 0.9f, gr = 1.0f + pan * 0.9f;
        const float nyq = fs * 0.45f;
        const float kRes = 2.0f - 1.96f * clampf (p.res, 0.0f, 1.0f);
        (void) noiseSeedMix;

        // vintage: yavas analog kaymasi
        slow1 += (rng.next() * p.vintage * 0.12f - slow1) * 0.002f;
        slow2 += (rng.next() * p.vintage * 0.12f - slow2) * 0.002f;

        for (int i = 0; i < n; ++i)
        {
            curPitch += (tgtPitch - curPitch) * glideCoef;
            const float fe = fenv.tick();
            const float ae = aenv.tick();
            const float lv = lfo[i];
            if (! active()) { note = -1; break; }

            // --- Osilator 2 (X-Mod kaynagi) ---
            float p2 = (p.o2KeyTrk ? curPitch : 60.0f + uniOffset) + (float) p.o2Oct * 12.0f + p.o2Semi + p.o2Fine * 0.01f + drift2 + slow2 + bend;
            if (p.lfoFreq) p2 += lv * 12.0f;
            float f2 = midiToHz (p2); if (p.o2Lo) f2 *= 0.01f;
            const float dt2 = clampf (f2 / fs, 1.0e-7f, 0.45f);

            // --- Osilator 1 ---
            float p1 = curPitch + (float) p.o1Oct * 12.0f + drift1 + slow1 + bend;
            if (p.lfoFreq) p1 += lv * 12.0f;
            const float xm = p.xmFenv * fe + p.xmOsc2 * o2prev;
            if (p.xmFreq1) p1 += xm * 36.0f;
            const float dt1 = clampf (midiToHz (p1) / fs, 1.0e-6f, 0.45f);

            float sh1 = p.o1Shape; if (p.xmShape1) sh1 = clampf (sh1 + xm * 0.5f, 0.0f, 1.0f);
            float pw1 = p.o1PW, pw2 = p.o2PW;
            if (p.lfoPW) { pw1 += lv * 0.45f; pw2 += lv * 0.45f; }
            pw1 = clampf (pw1, 0.04f, 0.96f); pw2 = clampf (pw2, 0.04f, 0.96f);

            const float s1 = o1.render (dt1, sh1, pw1);
            const float s2 = o2.render (dt2, p.o2Shape, pw2);
            const float sb = sub ? 1.0f : -1.0f;
            o2prev = s2;

            // Hard sync: OSC 1, OSC 2'ye senkronlanir (X-Mod ile klasik sync supurmesi)
            float frac = 0.0f, frac2 = 0.0f;
            const bool w2 = o2.advance (dt2, frac2);
            if (o1.advance (dt1, frac)) sub = ! sub;
            if (p.sync && w2) o1.ph = frac2 * dt1;

            float mix = s1 * p.o1Lvl + s2 * p.o2Lvl + sb * p.subLvl + rng.next() * p.noise;

            // --- Filtre ---
            float lc = baseCut + p.fEnvAmt * fe * velFlt * 8.0f + p.keyTrk * (curPitch - 60.0f) / 12.0f;
            if (p.lfoCut) lc += lv * 4.0f;
            if (p.xmCut) lc += xm * 3.0f;
            const float fc = clampf (std::exp2 (lc), 16.0f, nyq);
            const float g = std::tan (kPi * fc / fs);

            float lp, bp, hp;
            filt.process (softClip (mix * 0.45f), g, kRes, lp, bp, hp);
            float y;
            if (p.bp) y = bp;
            else
            {
                const float notch = lp + hp;
                y = p.mode < 0.5f ? lp + (notch - lp) * (p.mode * 2.0f)
                                  : notch + (hp - notch) * ((p.mode - 0.5f) * 2.0f);
            }

            float amp = ae * velAmp;
            if (p.lfoAmp) amp *= 1.0f + lv * 0.5f;
            y *= amp;
            L[i] += y * gl;
            R[i] += y * gr;
        }
    }
};

//==============================================================================
// Efektler: koro, ping-pong gecikme, Freeverb tarzi yanki
struct DelayLine
{
    std::vector<float> buf; int w = 0;
    void init (int size) { buf.assign ((size_t) size, 0.0f); w = 0; }
    void push (float x) { buf[(size_t) w] = x; if (++w >= (int) buf.size()) w = 0; }
    float readFrac (float d) const
    {
        float r = (float) w - d; const float sz = (float) buf.size();
        while (r < 0.0f) r += sz;
        const int i0 = (int) r; const float f = r - (float) i0;
        const int i1 = (i0 + 1) % (int) buf.size();
        return buf[(size_t) i0] + (buf[(size_t) i1] - buf[(size_t) i0]) * f;
    }
};

struct Comb
{
    std::vector<float> b; int i = 0; float store = 0;
    void init (int n) { b.assign ((size_t) n, 0.0f); i = 0; store = 0; }
    float process (float x, float fb, float damp)
    {
        const float y = b[(size_t) i];
        store = y * (1.0f - damp) + store * damp;
        b[(size_t) i] = x + store * fb;
        if (++i >= (int) b.size()) i = 0;
        return y;
    }
};
struct AllPass
{
    std::vector<float> b; int i = 0;
    void init (int n) { b.assign ((size_t) n, 0.0f); i = 0; }
    float process (float x)
    {
        const float bo = b[(size_t) i];
        b[(size_t) i] = x + bo * 0.5f;
        if (++i >= (int) b.size()) i = 0;
        return bo - x;
    }
};

struct Reverb
{
    std::array<Comb, 8> cl, cr; std::array<AllPass, 4> al, ar;
    void init (float fs)
    {
        static const int ct[8] = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        static const int at[4] = { 556, 441, 341, 225 };
        const float s = fs / 44100.0f;
        for (int k = 0; k < 8; ++k) { cl[(size_t) k].init ((int) (ct[k] * s)); cr[(size_t) k].init ((int) ((ct[k] + 23) * s)); }
        for (int k = 0; k < 4; ++k) { al[(size_t) k].init ((int) (at[k] * s)); ar[(size_t) k].init ((int) ((at[k] + 23) * s)); }
    }
    void process (float inL, float inR, float size, float& oL, float& oR)
    {
        const float fb = 0.7f + size * 0.28f, damp = 0.25f;
        const float in = (inL + inR) * 0.015f;
        float l = 0, r = 0;
        for (auto& c : cl) l += c.process (in, fb, damp);
        for (auto& c : cr) r += c.process (in, fb, damp);
        for (auto& a : al) l = a.process (l);
        for (auto& a : ar) r = a.process (r);
        oL = l; oR = r;
    }
};

//==============================================================================
class Engine
{
public:
    static constexpr int kVoices = 6;

    void prepare (double sampleRate, int maxBlock)
    {
        fs = (float) sampleRate;
        lfoBuf.assign ((size_t) std::clamp (maxBlock, 64, 1024), 0.0f);
        (void) maxBlock;
        chorusL.init ((int) (fs * 0.05f)); chorusR.init ((int) (fs * 0.05f));
        delL.init ((int) (fs * 2.1f)); delR.init ((int) (fs * 2.1f));
        rev.init (fs);
        for (int i = 0; i < kVoices; ++i)
        {
            auto& v = voices[(size_t) i];
            v.rng.s = 0x1234567u + 7919u * (uint32_t) i;
            v.pan = ((float) i / (kVoices - 1) - 0.5f) * 0.4f;
        }
        reseedVintage (0.3f);
        dcL = dcR = dcxL = dcxR = 0;
    }

    Params p;

    void noteOn (int note, float vel)
    {
        applyVintage();
        if (p.unison)
        {
            const bool legato = ! stack.empty();
            removeFromStack (note); stack.push_back (note);
            for (int i = 0; i < kVoices; ++i)
            {
                auto& v = voices[(size_t) i];
                v.uniOffset = ((float) i / (kVoices - 1) - 0.5f) * p.uniDetune * 0.6f;
                v.pan = ((float) i / (kVoices - 1) - 0.5f) * 1.0f;
                v.start (note, vel, legato || p.glide > 0.0f, ! legato);
                v.age = ++counter;
            }
            return;
        }
        for (int i = 0; i < kVoices; ++i) { voices[(size_t) i].uniOffset = 0.0f; voices[(size_t) i].pan = ((float) i / (kVoices - 1) - 0.5f) * 0.4f; }

        Voice* target = nullptr;
        for (auto& v : voices) if (v.note == note && v.active()) { target = &v; break; }
        if (! target) { uint64_t best = UINT64_MAX; for (auto& v : voices) if (! v.active() && v.age < best) { best = v.age; target = &v; } }
        if (! target) { uint64_t best = UINT64_MAX; for (auto& v : voices) if (! v.gate && v.age < best) { best = v.age; target = &v; } }
        if (! target) { uint64_t best = UINT64_MAX; for (auto& v : voices) if (v.age < best) { best = v.age; target = &v; } }

        // poli glide: yeni nota son calinan perdeden kayar
        if (p.glide > 0.0f && lastPitch >= 0.0f) { target->curPitch = lastPitch; target->start (note, vel, true, true); }
        else target->start (note, vel, false, true);
        target->age = ++counter;
        lastPitch = (float) note;
    }

    void noteOff (int note)
    {
        if (p.unison)
        {
            removeFromStack (note);
            if (stack.empty()) { for (auto& v : voices) { if (sustain) v.sustained = true; else v.release(); } }
            else for (auto& v : voices) v.tgtPitch = (float) stack.back() + v.uniOffset;
            return;
        }
        for (auto& v : voices)
            if (v.note == note && v.gate) { if (sustain) v.sustained = true; else v.release(); }
    }

    void setSustain (bool on)
    {
        sustain = on;
        if (! on) for (auto& v : voices) if (v.sustained) { v.sustained = false; v.release(); }
    }
    void setPitchBend (float norm) { bendNorm = norm; }          // -1..1
    void setModWheel (float m) { modWheel = m; }                  // 0..1
    void allNotesOff() { stack.clear(); for (auto& v : voices) v.release(); }

    // Ses thread'inde bellek ayirmamak icin blogu sabit boyutlu parcalara boler
    void render (float* L, float* R, int n)
    {
        const int maxChunk = (int) lfoBuf.size();
        while (n > 0)
        {
            const int c = std::min (n, maxChunk);
            renderChunk (L, R, c);
            L += c; R += c; n -= c;
        }
    }

private:
    void renderChunk (float* L, float* R, int n)
    {
        std::fill (L, L + n, 0.0f); std::fill (R, R + n, 0.0f);

        // global LFO
        const float amt = clampf (p.lfoAmt + modWheel * 0.5f, 0.0f, 1.0f);
        const float amtScaled = amt * amt;
        const float dt = p.lfoRate / fs;
        for (int i = 0; i < n; ++i)
        {
            lfoPh += dt;
            if (lfoPh >= 1.0f) { lfoPh -= 1.0f; shVal = shRng.next(); }
            float v;
            switch (p.lfoShape)
            {
                case 1:  v = 1.0f - 4.0f * std::fabs (lfoPh - 0.5f); break;    // ucgen
                case 2:  v = 2.0f * lfoPh - 1.0f; break;                          // testere
                case 3:  v = 1.0f - 2.0f * lfoPh; break;                          // ters testere
                case 4:  v = lfoPh < 0.5f ? 1.0f : -1.0f; break;                  // kare
                case 5:  v = shVal; break;                                        // ornekle-tut
                default: v = std::sin (2.0f * kPi * lfoPh); break;                // sinus
            }
            lfoSmooth += (v - lfoSmooth) * 0.05f;
            lfoBuf[(size_t) i] = lfoSmooth * amtScaled;
        }

        const float glideCoef = p.glide > 0.0005f ? 1.0f - std::exp (-1.0f / (p.glide * 0.35f * fs)) : 1.0f;
        const float bend = bendNorm * p.bendRange;
        for (auto& v : voices) v.render (L, R, n, p, lfoBuf.data(), bend, fs, glideCoef, 0.0f);

        const float uniGain = p.unison ? 0.45f : 1.0f;
        const float chorusDepth = fs * 0.0025f, chorusBase = fs * 0.008f;
        const float dSamples = clampf (p.dTime, 0.02f, 2.0f) * fs;

        for (int i = 0; i < n; ++i)
        {
            float l = L[i] * 0.32f * uniGain, r = R[i] * 0.32f * uniGain;

            // DC engelleyici
            float yl = l - dcxL + 0.995f * dcL; dcxL = l; dcL = yl; l = yl;
            float yr = r - dcxR + 0.995f * dcR; dcxR = r; dcR = yr; r = yr;

            // Koro
            if (p.chorus > 0.001f)
            {
                chPh += 0.6f / fs; if (chPh >= 1.0f) chPh -= 1.0f;
                chorusL.push (l); chorusR.push (r);
                const float wl = chorusL.readFrac (chorusBase + chorusDepth * std::sin (2.0f * kPi * chPh));
                const float wr = chorusR.readFrac (chorusBase + chorusDepth * std::cos (2.0f * kPi * chPh));
                const float m = p.chorus * 0.5f;
                l = l * (1.0f - m) + wl * m; r = r * (1.0f - m) + wr * m;
            }

            // Ping-pong gecikme
            {
                const float dl = delL.readFrac (dSamples), dr = delR.readFrac (dSamples);
                dlpL += (dl - dlpL) * 0.35f; dlpR += (dr - dlpR) * 0.35f;
                delL.push (l + dlpR * p.dFb);
                delR.push (dlpL * p.dFb);
                l += dl * p.dMix; r += dr * p.dMix;
            }

            // Yanki
            if (p.rMix > 0.001f)
            {
                float rl, rr; rev.process (l, r, p.rSize, rl, rr);
                l += rl * p.rMix * 3.0f; r += rr * p.rMix * 3.0f;
            }

            L[i] = softClip (l * p.master * 1.4f);
            R[i] = softClip (r * p.master * 1.4f);
        }
    }

public:
    void reseedVintage (float amount) { vintageSeeded = amount; applyVintage (true); }

private:
    void applyVintage (bool force = false)
    {
        if (! force && std::fabs (vintageSeeded - p.vintage) < 1.0e-4f) return;
        vintageSeeded = p.vintage;
        Rng r; r.s = 0xC0FFEEu;
        for (auto& v : voices)
        {
            v.drift1 = r.next() * p.vintage * 0.15f;
            v.drift2 = r.next() * p.vintage * 0.15f;
            v.cutDrift = r.next() * p.vintage * 0.12f;
        }
    }
    void removeFromStack (int note) { stack.erase (std::remove (stack.begin(), stack.end(), note), stack.end()); }

    float fs = 48000.0f;
    std::array<Voice, kVoices> voices;
    std::vector<float> lfoBuf;
    std::vector<int> stack;
    uint64_t counter = 0;
    float lastPitch = -1.0f, bendNorm = 0.0f, modWheel = 0.0f, vintageSeeded = -1.0f;
    bool sustain = false;
    float lfoPh = 0, shVal = 0, lfoSmooth = 0; Rng shRng;
    DelayLine chorusL, chorusR, delL, delR; float chPh = 0, dlpL = 0, dlpR = 0;
    Reverb rev;
    float dcL = 0, dcR = 0, dcxL = 0, dcxR = 0;
};
} // namespace kz
