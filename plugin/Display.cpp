/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BLUTDRUCK) */
/* A blood pressure gauge: the needle shows the gain reduction, below it a heartbeat that beats with the hits. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float gr = 0, vel = 0, all = 0, shown = -1, beat = 9; float before = 0; int still = 0;
    static float an(float q) { return (135 + 270 * q) * fx::PI / 180; }
    bool advance(const fx::View &v) override
    {
        const float want = juce::jlimit(0.0f, 20.5f, v.meter(0));
        vel += (want - gr) * 0.32f - vel * 0.42f; gr = juce::jmax(-0.3f, gr + vel);     /* a needle with a little weight */
        if (want > before + 1.5f && beat > 0.25f) beat = 0;
        before = want; beat += v.dt; all = v.value(1) > 3.5f ? 1.0f : 0.0f;
        const float s = gr + all * 100 + juce::jmin(beat, 0.7f) * 3;
        still = std::abs(s - shown) < 0.004f ? still + 1 : 0; shown = s;
        return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        layer([](fx::Canvas &c) { c.g.setGradientFill({Colour(0xff2b1a08), 50, 45, Colour(0xff040302), 50, 105, true}); c.g.fillAll(); }, 0);
        layer([this](fx::Canvas &c) {
            const auto ink = c.a.interpolatedWith(juce::Colours::white, 0.45f);
            for (int i = 0; i <= 60; i++) {
                const float t = an((float)i / 60), co = std::cos(t), si = std::sin(t), r = 41; const bool b = i % 6 == 0; const float q = r - (b ? 5.5f : 3.0f);
                c.line(50 + r * co, 50 + r * si, 50 + q * co, 50 + q * si, b ? 0.9f : 0.35f, i >= 42 ? c.a : ink);
                if (b) c.text(juce::String(i / 3), 50 + 30 * co, 52.4f + 30 * si, 8.2f, i >= 42 ? c.a : ink, 0.5f, true);
            }
            juce::Path arc; arc.addCentredArc(50, 50, 42.6f, 42.6f, 0, an(0.7f) + fx::PI / 2, an(1) + fx::PI / 2, true); c.stroke(arc, 1.6f, c.a);
            c.text("dB REDUCTION", 50, 68.5f, 5.0f, ink, 0.5f, true);
            /* the heartbeat: a line, and the beat running along it */
            const float xs[] = {24, 38, 41, 44, 47, 49, 52, 55, 57, 62, 65, 68, 76}, ys[] = {0, 0, -3, 0, 0, 3, -11.5f, 7, 0, 0, -3.5f, 0, 0};
            const float amp = 0.25f + 0.75f * std::exp(-beat * 4);
            juce::Path p; p.startNewSubPath(24, 82); for (int i = 1; i < 13; i++) p.lineTo(xs[i], 82 + ys[i] * amp); c.stroke(p, 0.9f, c.a);
            if (all > 0.5f) c.text("ALL BUTTONS IN", 50, 94, 4.4f, ink, 0.5f, true);
        }, 0.75f);
        const float t = an(juce::jlimit(0.0f, 1.03f, gr / 20));
        const auto needle = [t](fx::Canvas &c, float dx, float dy, Colour col) {
            juce::Path p; p.startNewSubPath(-11, -1.5f); p.lineTo(39, -0.35f); p.lineTo(39, 0.35f); p.lineTo(-11, 1.5f); p.closeSubPath();
            c.g.setColour(col); c.g.fillPath(p, juce::AffineTransform::rotation(t).translated(50 + dx, 50 + dy)); c.dot(50 + dx, 50 + dy, 4.6f, col); };
        layer([&](fx::Canvas &c) { needle(c, 1.4f, 2.4f, juce::Colours::black.withAlpha(0.42f)); }, 0);
        layer([&](fx::Canvas &c) { needle(c, 0, 0, Colour(0xffffedcc)); }, 0.9f);
        layer([](fx::Canvas &c) { c.g.setGradientFill({Colour(0xff998c80), 49, 49, Colour(0xff1f1a1a), 53, 53, true}); c.g.fillEllipse(47, 47, 6, 6); }, 0);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
