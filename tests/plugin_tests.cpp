#include "fxtest.h"
static float meter(std::vector<float> v, double dB, double hz, int which, double sec = 3) { auto e = fxMakeEngine(); e->prepare(48000, 256); run(v, sine(48000, sec, hz, dB), 48000, 256, e.get()); return e->m[(size_t)which]; }
enum { INPUT, RATIO, ATTACK, RELEASE, OUTPUT, GRIT, SCCUT, MIX };
void pluginTests()
{
    auto v = values(); v[GRIT] = 0; v[ATTACK] = 0.2f;
    for (int r = 0; r < 5; r++) { v[RATIO] = (float)r; auto a = run(v, sine(48000, 2, 1000, -14), 48000), b = run(v, sine(48000, 2, 1000, -4), 48000); const double q = rms(b.L, 48000) - rms(a.L, 48000); std::printf("  ratio %d: 10 dB in, %.1f dB out, reduction %.1f dB\n", r, q, (double)meter(v, -4, 1000, 0)); CHECK(q < 10.0 / (r == 0 ? 3 : 5) && q > -3, "ratio %d", r); }
    CHECK(meter(v, -60, 1000, 0) < 0.1f, "works on silence");
    /* the fastest attack at the highest ratio must not ring: a steady tone gives a steady gain */
    v[RATIO] = 3; v[ATTACK] = 0.02f; v[INPUT] = 36; v[RELEASE] = 40; { auto o = run(v, sine(48000, 2, 100, -6), 48000); double d = 0; for (size_t i = 48000; i + 1 < o.L.size(); i++) d = std::max(d, (double)std::fabs(o.L[i + 1] - o.L[i])); std::printf("  steepest step at 100 Hz: %.3f\n", d); CHECK(d < 0.25, "the loop rings"); }
    /* GRIT adds harmonics and no aliases */
    { auto w = values(); w[GRIT] = 1; auto o = run(w, sine(48000, 2, 1000, -8), 48000); const double h = toneDb(o.L, 3000, 48000, 48000) - toneDb(o.L, 1000, 48000, 48000); std::printf("  GRIT: third harmonic %.0f dB\n", h); CHECK(h > -45 && h < -8, "GRIT %.0f dB", h);
      o = run(w, sine(48000, 2, 9000, -8), 48000); CHECK(toneDb(o.L, 3000, 48000, 48000) - toneDb(o.L, 9000, 48000, 48000) < -55, "aliasing"); }
}
