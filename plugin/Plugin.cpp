/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BLUTDRUCK) */
/* BLUTDRUCK: a fast FET compressor. The detector listens to its own output (feedback, as in the original), so it leans
 * into the sound instead of cutting it; the threshold is fixed and INPUT drives the signal into it. RATIO ALL is the
 * famous abuse: every button in - a lower threshold, a curve that folds over and more dirt. */
#include "FxCore.h"
using namespace fx;

enum { INPUT, RATIO, ATTACK, RELEASE, OUTPUT, GRIT, SCCUT, MIX };
static const char *const kRatio[] = {"4:1", "8:1", "12:1", "20:1", "ALL IN"};
const Spec &fxSpec()
{
    static const Spec s{
        "BLUTDRUCK", "BLUTDRUCK", "blutdruck", "FET COMPRESSOR", 0xffffa726u, 3, Lay::L3,
        {{"input", "Input", 0, 40, 14, Unit::Db},
         {"ratio", "Ratio", 0, 4, 0, Unit::Choice, 0, kRatio},
         {"attack", "Attack", 0.02f, 10, 0.4f, Unit::Ms, 0.4f},
         {"release", "Release", 40, 1200, 160, Unit::Ms, 200},
         {"output", "Output", -12, 12, 0, Unit::Db},
         {"grit", "Grit", 0, 1, 0.25f},
         {"sccut", "Low Cut", 20, 300, 20, Unit::Hz, 90, nullptr, "OFF"},
         {"mix", "Mix", 0, 1, 1}},
        -1, "", {INPUT, ATTACK, OUTPUT, RELEASE}, {INPUT, RATIO, GRIT, SCCUT, ATTACK, RELEASE, OUTPUT, MIX},
        {{"INIT", {}},
         {"SNARE THAT TALKS", {{INPUT, 20}, {ATTACK, 3}, {RELEASE, 90}, {RATIO, 1}, {GRIT, 0.35f}}},
         {"STEADY BASS", {{INPUT, 17}, {ATTACK, 1.2f}, {RELEASE, 260}, {SCCUT, 60}, {GRIT, 0.45f}}},
         {"ROOM CRUSH", {{INPUT, 28}, {RATIO, 4}, {ATTACK, 0.05f}, {RELEASE, 60}, {GRIT, 0.7f}, {MIX, 0.45f}}}}};
    return s;
}
namespace
{
struct Fet : Engine {
    double sr = 48000;
    Biquad hp[2]; Over4 os[2]; Delay dry[2];
    Smooth sIn, sOut, sMix, sGrit;
    float gr = 0, cut = -1, last[2] = {};
    int latency() const override { return Over4::latency; }
    void prepare(double r, int) override { sr = r; for (auto *s : {&sIn, &sOut, &sMix, &sGrit}) s->prepare(sr); for (auto &d : dry) d.prepare(Over4::latency); reset(); }
    void reset() override { for (auto &b : hp) b.reset(); for (auto &o : os) o.reset(); for (auto &d : dry) d.reset(); gr = 0; cut = -1; last[0] = last[1] = 0; for (auto *s : {&sIn, &sOut, &sMix, &sGrit}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        static const float ratio[] = {4, 8, 12, 20, 20};
        const int ir = (int)(p[RATIO] + 0.5f); const bool all = ir == 4;
        const float k = ratio[ir] - 1, thr = all ? -16.0f : -10.0f - 0.25f * (float)ir;
        /* the loop makes itself faster by its own gain: the times on the panel are the ones you hear */
        const float kA = std::max(1 - 0.9f / (k + 1), coef(p[ATTACK] * (all ? 2.0f : 1.0f) * std::min(ratio[ir], 8.0f), sr)), kR = coef(p[RELEASE], sr);
        if (p[SCCUT] != cut) { cut = p[SCCUT]; for (auto &b : hp) b.hp(cut, 0.7071, sr); }
        const bool useCut = cut > 21;
        float top = 0, pk = 0;
        for (int i = 0; i < n; i++) {
            const float in = db2lin(sIn(p[INPUT]));
            float x[2] = {L[i] * in, R[i] * in};
            const float g = db2lin(-gr);
            const float y0 = x[0] * g, y1 = x[1] * g;
            const float d0 = useCut ? hp[0](y0) : y0, d1 = useCut ? hp[1](y1) : y1;
            const float over = lin2db(std::max(std::fabs(d0), std::fabs(d1))) - thr;
            float want = over > -3 ? (over < 3 ? (over + 3) * (over + 3) / 12 : over) * k : 0;
            if (all) want = want * 1.08f;
            want = std::min(want, 40.0f);
            /* the release eases off when it has much to give back */
            gr = want > gr ? want + kA * (gr - want) : gr * kR;
            top = std::max(top, gr);
            /* fixed level match: what the drive adds and the fixed threshold takes */
            const float driven = -10 + p[INPUT] - thr, lost = driven > 0 ? driven * (1 - 1 / ratio[ir]) : 0;
            const float out = db2lin(sOut(p[OUTPUT] - p[INPUT] + 0.80f * lost));
            const float q = (0.15f + 1.6f * sGrit(p[GRIT])) * (all ? 1.6f : 1.0f), w = sMix(p[MIX]);
            const float bias = 0.12f * q * std::min(1.0f, gr / 12);
            const float tb = std::tanh(bias), slope = 1 / (1 - tb * tb);
            float *c[2] = {L, R}; const float ys[2] = {y0, y1};
            for (int ch = 0; ch < 2; ch++) {
                /* (driven against the threshold, so the dirt does not depend on how loud the track is) */
                const float dr = q * 2.2f;
                const float s = os[ch](ys[ch], [&](float v) { return (std::tanh(v * dr + bias) - tb) * slope / dr; });
                const float d = dry[ch](c[ch][i]);
                c[ch][i] = d + w * (s * out - d);
                pk = std::max(pk, std::fabs(c[ch][i]));
            }
        }
        m[0] = top; m[1] = pk; m[2] = all;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Fet>(); }
