#pragma once
#include <juce_dsp/juce_dsp.h>
#include "Params.h"

namespace vs
{
// Línea de retardo circular con lectura fraccional. Solo reserva memoria en prepare().
struct Line
{
    std::vector<float> b; int w = 0, mask = 0;
    void prepare (int minSize) { int n = juce::nextPowerOfTwo (minSize + 4); b.assign ((size_t) n, 0.f); mask = n - 1; w = 0; }
    void clear() { std::fill (b.begin(), b.end(), 0.f); }
    void push (float x) { w = (w + 1) & mask; b[(size_t) w] = x; }
    float read (float d) const
    {
        d = juce::jlimit (0.f, (float) (mask - 2), d);
        const int i = (int) d; const float f = d - (float) i;
        const float a = b[(size_t) ((w - i) & mask)], c = b[(size_t) ((w - i - 1) & mask)];
        return a + f * (c - a);
    }
};

struct LowPass
{
    float z = 0, a = 1;
    void set (float hz, double sr) { a = 1.f - std::exp (-juce::MathConstants<float>::twoPi * juce::jmin (hz, (float) sr * 0.45f) / (float) sr); }
    float operator() (float x) { z += a * (x - z); return z; }
};

// Reverb FDN de 8 líneas: tiempo (RT60), tamaño, predelay, difusión y damping reales.
struct Reverb
{
    static constexpr int N = 8;
    Line pre, ap[4], d[N]; LowPass damp[N];
    float len[N] {}, g[N] {}, apLen[4] {}, preLen = 0, preS = 0, diff = 0.5f; double sr = 44100;
    void prepare (double s)
    {
        sr = s; pre.prepare ((int) (s * 0.5));
        for (auto& a : ap) a.prepare ((int) (s * 0.02));
        for (auto& l : d) l.prepare ((int) (s * 0.2));
        preS = 0;
    }
    void set (float rt60, float size, float preMs, float diffusion, float damping)
    {
        static const float ms[N] = {29.7f, 37.1f, 41.1f, 43.7f, 53.3f, 61.9f, 71.3f, 79.9f};
        static const float apMs[4] = {4.7f, 3.6f, 12.7f, 9.3f};
        const float scale = 0.4f + 1.2f * size;
        for (int i = 0; i < N; ++i)
        {
            len[i] = ms[i] * scale * 0.001f * (float) sr;
            g[i] = std::pow (10.f, -3.f * len[i] / (juce::jmax (0.1f, rt60) * (float) sr));
            damp[i].set (16000.f * std::pow (0.08f, damping), sr);
        }
        for (int i = 0; i < 4; ++i) apLen[i] = apMs[i] * 0.001f * (float) sr;
        preLen = preMs * 0.001f * (float) sr; diff = 0.75f * diffusion;
    }
    void process (float in, float& l, float& r)
    {
        pre.push (in); preS += 0.001f * (preLen - preS);
        float x = pre.read (preS);
        for (int i = 0; i < 4; ++i)
        {
            const float z = ap[i].read (apLen[i] - 1), v = x + diff * z;
            ap[i].push (v); x = z - diff * v;
        }
        float o[N], sum = 0;
        for (int i = 0; i < N; ++i) { o[i] = damp[i] (d[i].read (len[i] - 1)) * g[i]; sum += o[i]; }
        sum *= 2.f / N; // matriz de Householder (sin pérdidas)
        for (int i = 0; i < N; ++i) d[i].push (x * 0.35f + o[i] - sum);
        l = (o[0] - o[2] + o[4] - o[6]) * 0.6f;
        r = (o[1] - o[3] + o[5] - o[7]) * 0.6f;
    }
};

// Cada modo cambia el ENRUTADO y el carácter de la cadena, no solo valores.
struct ModeCfg
{
    bool delayToReverb, modToReverb, modBeforeDelay;
    float wetHP, wetLP, rtScale, detune, layerGain, earlyRef, glue;
};
inline const ModeCfg modeCfg[numModes] = {
//  dl>rv  md>rv  md>dl   HP    LP     RT   detune layers early glue
    {false, true,  true,  220, 9000,  1.0f, 1.4f,  0.9f,  0.2f, 0.8f},  // Flotante
    {true,  false, false,  90, 4500,  1.3f, 0.6f,  1.0f,  1.0f, 1.0f},  // Profundidad Total
    {false, true,  true,  180, 8000,  1.1f, 1.8f,  1.0f,  0.3f, 1.0f},  // Textura Etérea
    {true,  true,  false, 250, 10000, 2.0f, 1.0f,  0.9f,  0.0f, 0.8f},  // Espacio Infinito
    {false, false, false, 150, 6000,  0.8f, 0.8f,  1.2f,  0.5f, 1.4f},  // Subliminal Avanzado
    {false, true,  false, 130, 9000,  0.9f, 1.2f,  1.45f, 0.4f, 1.3f},  // Multicapa
    {false, false, true,   70, 5500,  0.6f, 1.0f,  1.35f, 0.8f, 1.8f},  // Densa
    {false, false, false, 350, 16000, 0.7f, 0.4f,  0.7f,  0.2f, 0.6f},  // Cristalina
    {true,  true,  true,  200, 7000,  1.7f, 2.2f,  1.0f,  0.0f, 1.0f}   // Ambiente Astral
};

class Engine
{
public:
    static constexpr int block = 32;
    static constexpr float ceiling = 0.966f; // -0.3 dBFS

    void prepare (double s)
    {
        sr = s;
        for (auto& l : src) l.prepare ((int) (s * 0.35));
        revSrc.prepare ((int) (s * 0.35));
        for (int c = 0; c < 2; ++c)
        {
            tex[c].prepare ((int) (s * 0.1)); cho[c].prepare ((int) (s * 0.1)); fla[c].prepare ((int) (s * 0.05));
            dly[c].prepare ((int) (s * 2.6)); eco[c].prepare ((int) (s * 6.6)); early[c].prepare ((int) (s * 0.1));
            for (auto& f : eq[c]) { f.coefficients = new juce::dsp::IIR::Coefficients<float> (1,0,0,1,0,0); f.reset(); }
        }
        for (auto& r : revBuf) r.assign ((size_t) (s * 1.6) + 4, 0.f);
        verb.prepare (s); reset();
    }
    void reset()
    {
        for (auto& l : src) l.clear();
        revSrc.clear(); for (auto& b : revBuf) std::fill (b.begin(), b.end(), 0.f);
        for (int c = 0; c < 2; ++c) { tex[c].clear(); cho[c].clear(); fla[c].clear(); dly[c].clear(); eco[c].clear(); early[c].clear();
                                      for (auto& f : eq[c]) f.reset(); }
        verb.prepare (sr); first = true; env = 0; limGain = 1; flFbState[0] = flFbState[1] = 0; revPos = 0; revW = 0;
    }

    // p: valores objetivo. Devuelve true si el limitador tuvo que actuar.
    template <typename Get>
    bool process (float* L, float* R, int n, Get&& p, double bpm)
    {
        bool limited = false;
        for (int start = 0; start < n; start += block)
            limited |= chunk (L + start, R + start, juce::jmin (block, n - start), p, bpm);
        return limited;
    }

private:
    // Parámetros suavizados por bloque; dentro del bloque las ganancias se interpolan por muestra.
    struct Ramp { float cur = 0, old = 0; float at (float t) const { return old + (cur - old) * t; } };
    enum { rVol, rInt, rDep, rSpa, rTex, rCla, rRv, rDl, rEc, rCh, rFl, rBal, rOut, rMix, rByp, rMono, rCount };

    template <typename Get>
    bool chunk (float* L, float* R, int n, Get&& p, double bpm)
    {
        using juce::jlimit; using juce::jmax;
        const float k = first ? 1.f : 1.f - std::exp (-(float) n / (0.03f * (float) sr));
        const float target[rCount] = {
            p ("volume") * .01f, p ("intensity") * .01f, p ("depth") * .01f, p ("space") * .01f, p ("texture") * .01f,
            p ("clarity") * .01f, p ("reverb") * .01f, p ("delay") * .01f, p ("echo") * .01f, p ("chorus") * .01f,
            p ("flanger") * .01f, p ("balance") * .01f, juce::Decibels::decibelsToGain (p ("outGain"), -60.f),
            p ("mix") * .01f, p ("bypass"), p ("mono") };
        for (int i = 0; i < rCount; ++i)
        {
            r[i].old = first ? target[i] : r[i].cur;
            r[i].cur = first ? target[i] : r[i].cur + k * (target[i] - r[i].cur);
        }
        const auto& m = modeCfg[jlimit (0, numModes - 1, (int) p ("mode"))];
        const float fs = (float) sr, ms = fs * 0.001f;

        // ---- ajustes de bloque ----
        verb.set (p ("rvTime") * m.rtScale, p ("rvSize") * .01f, p ("rvPre"), p ("rvDiff") * .01f, p ("rvDamp") * .01f);
        hp.set (m.wetHP, sr);
        for (int c = 0; c < 2; ++c) lp[c].set (m.wetLP * (1.f - 0.5f * r[rDep].cur), sr);
        sideHP.set (180, sr);

        float dlMs = p ("dlTime");
        if (p ("dlSync") > .5f)
        {
            static const float beats[6] = {1, .5f, .75f, 1.f / 3.f, .25f, 2};
            dlMs = (float) (60000.0 / jmax (20.0, bpm)) * beats[jlimit (0, 5, (int) p ("dlDiv"))];
        }
        dlMs = jlimit (1.f, 2000.f, dlMs);
        const float dlFb = p ("dlFb") * .01f, spread = p ("dlSpread") * .01f;
        const int reps = jlimit (1, 8, juce::roundToInt (p ("ecReps")));
        const float ecT = p ("ecTime") * ms, ecFb = p ("ecFb") * .01f, ecSp = p ("ecSpace") * .01f;
        for (int c = 0; c < 2; ++c) for (int t = 0; t < 8; ++t) ecoLP[c][t].set (p ("ecFilter") / (1.f + 0.18f * (float) t), sr);
        float ecNorm = 0; for (int t = 0; t < reps; ++t) ecNorm += std::pow (ecFb, (float) t);

        const float density = p ("density") * .01f, integ = p ("integration") * .01f;
        struct Ly { bool on; float gl, gr, delay, rev, mod, sign, cut; } ly[numLayers];
        for (int l = 0; l < numLayers; ++l)
        {
            auto v = [&] (int key) { return p (ids.layer[l][key]); };
            const float pan = v (3) * .01f;
            float vol = v (1) * .01f;
            // Capas secundarias: dependen de intensidad, densidad y del modo
            if (l > 0) vol *= r[rInt].cur * (0.35f + 0.9f * density) * m.layerGain;
            const float cut = l == 0 ? v (4) : v (4) * (1.f - 0.45f * integ);
            lyLP[l].set (cut, sr); if (l == 0) mainLP.set (cut, sr);
            // La copia invertida nunca baja de 8 ms para no cancelar la voz principal
            const float dms = (l == 2 && v (7) > .5f) ? jmax (8.f, v (2)) : v (2);
            ly[l] = { v (0) > .5f, vol * juce::jmin (1.f, 1.f - pan), vol * juce::jmin (1.f, 1.f + pan),
                      dms * ms, v (5) * .01f, v (6) * .01f, v (7) > .5f ? -1.f : 1.f, cut };
            if (first) { lySm[l][0] = ly[l].gl * ly[l].sign; lySm[l][1] = ly[l].gr * ly[l].sign; lyD[l] = ly[l].delay;
                         if (! ly[l].on) lySm[l][0] = lySm[l][1] = 0; }
        }

        for (int b = 0; b < numBands; ++b)
        {
            auto& s = bandS[b];
            const float on = p (ids.band[b][0]), f = jlimit (20.f, fs * 0.45f, p (ids.band[b][1])),
                        g = on > .5f ? p (ids.band[b][2]) : 0.f, q = p (ids.band[b][3]);
            if (first) { s[0] = f; s[1] = g; s[2] = q; }
            else { s[0] += k * (f - s[0]); s[1] += k * (g - s[1]); s[2] += k * (q - s[2]); }
            using AC = juce::dsp::IIR::ArrayCoefficients<float>;
            const float lin = juce::Decibels::decibelsToGain (s[1]);
            const auto c = b == 0 ? AC::makeLowShelf (sr, s[0], s[2], lin)
                         : b == numBands - 1 ? AC::makeHighShelf (sr, s[0], s[2], lin)
                         : AC::makePeakFilter (sr, s[0], s[2], lin);
            for (int ch = 0; ch < 2; ++ch) *eq[ch][b].coefficients = c; // sin reservas de memoria
        }
        presHP.set (2500, sr); presHP2.set (2500, sr);

        const float chR = p ("chRate"), chD = p ("chDepth") * .01f, chW = p ("chWidth") * .01f;
        const float flR = p ("flRate"), flD = p ("flDepth") * .01f, flFb = p ("flFb") * .01f;
        const float presence = p ("presence") * .01f, comp = jmax (0.f, p ("comp") * .01f);
        const bool reverse = p ("reverse") > .5f;
        const int revN = jlimit (64, (int) revBuf[0].size() - 1, (int) (p ("revLen") * ms));
        const float twoPi = juce::MathConstants<float>::twoPi;
        bool limited = false;

        for (int i = 0; i < n; ++i)
        {
            const float t = (float) (i + 1) / (float) n;
            const float vol = r[rVol].at (t), dep = r[rDep].at (t), spa = r[rSpa].at (t),
                        txt = r[rTex].at (t), cla = r[rCla].at (t);
            const float dryL = L[i], dryR = R[i];
            const float inL = dryL * vol, inR = dryR * vol, mono = 0.5f * (inL + inR);
            src[0].push (inL); src[1].push (inR);

            // ---- inversión temporal opcional (solo alimenta capas 2-4) ----
            float backwards = 0;
            if (revPos >= revN) { revPos = 0; revW ^= 1; }
            revBuf[revW][(size_t) revPos] = mono;
            if (reverse)
            {
                const float fade = jlimit (0.f, 1.f, (float) juce::jmin (revPos, revN - 1 - revPos) / (10.f * ms));
                backwards = revBuf[revW ^ 1][(size_t) (revN - 1 - revPos)] * fade;
            }
            ++revPos;
            revSrc.push (backwards);

            // ---- motor multicapa ----
            float mainL = 0, mainR = 0, bedL = 0, bedR = 0, send = 0;
            for (int l = 0; l < numLayers; ++l)
            {
                auto& y = ly[l];
                lySm[l][0] += 0.002f * ((y.on ? y.gl * y.sign : 0.f) - lySm[l][0]);
                lySm[l][1] += 0.002f * ((y.on ? y.gr * y.sign : 0.f) - lySm[l][1]);
                lyD[l] += 0.0008f * (y.delay - lyD[l]);
                lyPh[l] += (0.17f + 0.13f * (float) l) / fs; lyPh[l] -= std::floor (lyPh[l]);
                const float wob = y.mod * (1.f + std::sin (twoPi * lyPh[l])) * 2.5f * ms;
                float a, b;
                if (l == 0)       { a = src[0].read (lyD[0] + wob); b = src[1].read (lyD[0] + wob); }
                else if (reverse) { a = b = revSrc.read (lyD[l] + wob); }
                else              { a = b = 0.5f * (src[0].read (lyD[l] + wob) + src[1].read (lyD[l] + wob)); }
                if (l == 0 && y.cut < 19999.f) { a = lyLP[0] (a); b = mainLP (b); }
                if (l == 0) { mainL = a * lySm[0][0]; mainR = b * lySm[0][1]; send += 0.5f * (mainL + mainR) * y.rev; }
                else
                {
                    const float f = lyLP[l] (a);
                    bedL += f * lySm[l][0]; bedR += f * lySm[l][1];
                    send += f * 0.5f * (std::abs (lySm[l][0]) + std::abs (lySm[l][1])) * y.rev;
                }
            }

            // ---- textura etérea: microvariaciones de tono ----
            texPh[0] += 0.31f / fs; texPh[1] += 0.47f / fs;
            for (auto& ph : texPh) ph -= std::floor (ph);
            const float seed = mono + 0.5f * (bedL + bedR);
            float fx[2];
            for (int c = 0; c < 2; ++c)
            {
                tex[c].push (seed);
                const float d = (13.f + 7.f * (float) c + m.detune * 2.2f * std::sin (twoPi * texPh[c])) * ms;
                fx[c] = tex[c].read (d) * txt * 0.45f;
            }

            // ---- chorus y flanger ----
            chPh += chR / fs; chPh -= std::floor (chPh);
            flPh += flR / fs; flPh -= std::floor (flPh);
            float mod[2];
            for (int c = 0; c < 2; ++c)
            {
                const float off = (float) c * 0.25f * chW;
                cho[c].push (seed);
                const float cd = (15.f + 6.f * chD * std::sin (twoPi * (chPh + off))) * ms;
                fla[c].push (seed + flFbState[c] * flFb);
                const float fd = (1.2f + 3.f * flD * (1.f + std::sin (twoPi * (flPh + 0.2f * (float) c)))) * ms;
                flFbState[c] = fla[c].read (fd);
                mod[c] = cho[c].read (cd) * r[rCh].at (t) * 0.6f + flFbState[c] * r[rFl].at (t) * 0.5f * (1.f - 0.6f * std::abs (flFb));
            }

            // ---- delay estéreo ----
            dlS[0] += 0.0004f * (dlMs * ms - dlS[0]);
            dlS[1] += 0.0004f * (dlMs * ms * (1.f + 0.25f * spread) - dlS[1]);
            if (first && i == 0) { dlS[0] = dlMs * ms; dlS[1] = dlS[0] * (1.f + 0.25f * spread); }
            const float da = dly[0].read (dlS[0] - 1), db = dly[1].read (dlS[1] - 1);
            const float feed = 0.5f * (seed + (m.modBeforeDelay ? mod[0] + mod[1] : 0.f));
            dly[0].push (lp[0] (feed + dlFb * (da * (1 - spread) + db * spread)));
            dly[1].push (lp[1] (feed * (1 - spread) + dlFb * (db * (1 - spread) + da * spread)));
            const float dl = da * r[rDl].at (t) * 0.5f, dr = db * r[rDl].at (t) * 0.5f;

            // ---- eco multi-tap con repeticiones finitas ----
            eco[0].push (seed); eco[1].push (seed);
            float e[2] = {0, 0}, gain = 1;
            for (int tap = 0; tap < reps; ++tap)
            {
                const float v = eco[0].read (ecT * (float) (tap + 1));
                const float side = (tap & 1) ? ecSp : -ecSp;
                e[0] += ecoLP[0][tap] (v) * gain * (1 - side); e[1] += ecoLP[1][tap] (v) * gain * (1 + side);
                gain *= ecFb;
            }
            const float ecAmt = r[rEc].at (t) * 0.45f / std::sqrt (jmax (1.f, ecNorm));
            e[0] *= ecAmt; e[1] *= ecAmt;

            // ---- reflexiones tempranas (profundidad) ----
            early[0].push (seed); early[1].push (seed);
            const float er = dep * m.earlyRef * 0.22f;
            const float erL = (early[0].read (11 * ms) + 0.7f * early[0].read (29 * ms)) * er;
            const float erR = (early[1].read (17 * ms) + 0.7f * early[1].read (37 * ms)) * er;

            // ---- reverb común ----
            float vin = send + 0.6f * seed;
            if (m.delayToReverb) vin += 0.7f * (dl + dr + e[0] + e[1]);
            if (m.modToReverb)   vin += 0.5f * (mod[0] + mod[1]) + 0.5f * (fx[0] + fx[1]);
            float vl, vr; verb.process (hp (vin), vl, vr);
            const float rvAmt = r[rRv].at (t) * (0.35f + 0.65f * dep) + 0.12f * txt;

            // ---- cama procesada + integración (compresión y filtro compartidos) ----
            float wl = bedL + fx[0] + mod[0] + dl + e[0] + erL + vl * rvAmt;
            float wr = bedR + fx[1] + mod[1] + dr + e[1] + erR + vr * rvAmt;
            wl -= hpState[0] (wl); wr -= hpState[1] (wr);
            const float level = jmax (std::abs (wl), std::abs (wr));
            env += (level > env ? 0.01f : 0.0005f) * (level - env);
            const float amount = comp * m.glue * (0.4f + 0.6f * integ);
            const float cg = env > 0.12f ? std::pow (env / 0.12f, -0.6f * jmin1 (amount)) : 1.f;
            // Claridad: atenúa la cama cuando hay voz y en general
            const float wetGain = cg * (1.f - 0.45f * cla) * (1.f - 0.35f * cla * jmin1 (std::abs (mono) * 4.f));
            wl *= wetGain; wr *= wetGain;

            // ---- anchura M/S: el lado añadido se cancela en mono ----
            float mid = 0.5f * (wl + wr), side = 0.5f * (wl - wr);
            side = (side - sideHP (side)) * spa * 2.f;
            float ol = mainL + mid + side, orr = mainR + mid - side;

            // ---- EQ paramétrico, presencia y balance ----
            for (int b = 0; b < numBands; ++b) { ol = eq[0][b].processSample (ol); orr = eq[1][b].processSample (orr); }
            const float pg = (0.6f * presence + 0.4f * cla) * 0.35f;
            ol += (ol - presHP (ol)) * pg; orr += (orr - presHP2 (orr)) * pg;
            const float bal = r[rBal].at (t);
            ol *= juce::jmin (1.f, 1.f - bal); orr *= juce::jmin (1.f, 1.f + bal);

            // ---- mezcla final, salida, bypass, mono y limitador ----
            const float mx = r[rMix].at (t), og = r[rOut].at (t), by = r[rByp].at (t), mn = r[rMono].at (t);
            ol = (dryL + (ol - dryL) * mx) * og;  orr = (dryR + (orr - dryR) * mx) * og;
            const float peak = jmax (std::abs (ol), std::abs (orr));
            const float need = peak > ceiling ? ceiling / peak : 1.f;
            if (need < limGain) { limGain = need; limited = true; } else limGain += 0.0002f * (need - limGain);
            ol *= limGain; orr *= limGain;
            ol += (dryL - ol) * by; orr += (dryR - orr) * by;
            const float sum = 0.5f * (ol + orr);
            L[i] = ol + (sum - ol) * mn; R[i] = orr + (sum - orr) * mn;
        }
        first = false;
        return limited;
    }
    static float jmin1 (float x) { return x < 1.f ? x : 1.f; }

    struct Ids
    {
        juce::String layer[numLayers][8], band[numBands][4];
        Ids()
        {
            for (int l = 0; l < numLayers; ++l) for (int k = 0; k < 8; ++k) layer[l][k] = layerId (l, k);
            const char* keys[4] = {"On", "Freq", "Gain", "Q"};
            for (int b = 0; b < numBands; ++b) for (int k = 0; k < 4; ++k) band[b][k] = bandId (b, keys[k]);
        }
    } ids;

    struct DcHp { float z = 0; float operator() (float x) { z += 0.012f * (x - z); return z; } };

    double sr = 44100; bool first = true;
    Ramp r[rCount];
    Line src[2], tex[2], cho[2], fla[2], dly[2], eco[2], early[2];
    Line revSrc;
    Reverb verb;
    juce::dsp::IIR::Filter<float> eq[2][numBands];
    LowPass mainLP, lp[2], lyLP[numLayers], ecoLP[2][8], sideHP, presHP, presHP2;
    struct HpIn { LowPass f; void set (float hz, double s) { f.set (hz, s); } float operator() (float x) { return x - f (x); } } hp;
    DcHp hpState[2];
    std::vector<float> revBuf[2]; int revPos = 0, revW = 0;
    float bandS[numBands][3] {}, lySm[numLayers][2] {}, lyD[numLayers] {}, lyPh[numLayers] {}, texPh[2] {},
          chPh = 0, flPh = 0, flFbState[2] {}, dlS[2] {}, env = 0, limGain = 1;
};
}
