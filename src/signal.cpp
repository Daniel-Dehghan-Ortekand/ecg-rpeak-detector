// signal.cpp
// Author: Daniel Dehghan Ortekand
#include "signal.h"

#include <algorithm>
#include <cmath>
#include <random>

namespace ecg {

namespace {

struct Bump { double center, width, height; };

// P, Q, R, S, T - centers are in seconds relative to the R peak
const Bump kBeat[] = {
    {-0.20, 0.025,  0.15},
    {-0.05, 0.010, -0.12},
    { 0.00, 0.012,  1.00},
    { 0.05, 0.010, -0.25},
    { 0.28, 0.045,  0.30},
};

const double kPi = 3.14159265358979323846;

}  // namespace

Recording synthesize(const SynthConfig& cfg)
{
    Recording rec;
    rec.fs = cfg.fs;

    const int n = static_cast<int>(cfg.seconds * cfg.fs);
    rec.samples.assign(n, 0.0);

    const double rr = 60.0 / cfg.bpm;
    for (double t = 0.6; t < cfg.seconds - 0.6; t += rr)
        rec.beatTimes.push_back(t);

    for (double tb : rec.beatTimes) {
        int lo = std::max(0, static_cast<int>((tb - 0.5) * cfg.fs));
        int hi = std::min(n - 1, static_cast<int>((tb + 0.5) * cfg.fs));
        for (int i = lo; i <= hi; ++i) {
            double dt = static_cast<double>(i) / cfg.fs - tb;
            for (const Bump& b : kBeat) {
                double z = (dt - b.center) / b.width;
                rec.samples[i] += b.height * std::exp(-0.5 * z * z);
            }
        }
    }

    std::mt19937 gen(cfg.seed);
    std::normal_distribution<double> noise(0.0, cfg.noise);
    for (int i = 0; i < n; ++i) {
        double wander = 0.05 * std::sin(2.0 * kPi * 0.3 * i / cfg.fs);
        rec.samples[i] += noise(gen) + wander;
    }
    return rec;
}

}  // namespace ecg
