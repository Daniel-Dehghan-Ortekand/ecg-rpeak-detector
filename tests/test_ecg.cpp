// test_ecg.cpp - plain assert style tests, no framework
// Author: Daniel Dehghan Ortekand
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "../src/detector.h"
#include "../src/filters.h"
#include "../src/signal.h"

static int failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);    \
            ++failures;                                                    \
        }                                                                  \
    } while (0)

static ecg::Summary run(double bpm, double noise = 0.02, unsigned seed = 1)
{
    ecg::SynthConfig cfg;
    cfg.bpm = bpm;
    cfg.noise = noise;
    cfg.seed = seed;
    ecg::Recording rec = ecg::synthesize(cfg);
    return ecg::analyze(rec.samples, rec.fs);
}

static void testRates()
{
    const double rates[] = {50, 65, 72, 90, 120};
    for (double bpm : rates) {
        ecg::Summary s = run(bpm);
        CHECK(std::fabs(s.heartRate - bpm) <= 2.0);
    }
}

static void testPeakCount()
{
    ecg::SynthConfig cfg;
    cfg.bpm = 72;
    ecg::Recording rec = ecg::synthesize(cfg);
    ecg::Summary s = ecg::analyze(rec.samples, rec.fs);
    CHECK(std::abs(static_cast<int>(s.peaks.size()) -
                   static_cast<int>(rec.beatTimes.size())) <= 1);
}

static void testPeakPosition()
{
    ecg::SynthConfig cfg;
    cfg.bpm = 80;
    ecg::Recording rec = ecg::synthesize(cfg);
    ecg::Summary s = ecg::analyze(rec.samples, rec.fs);
    // every detected peak should sit within 40 ms of a true beat
    for (int p : s.peaks) {
        double t = static_cast<double>(p) / rec.fs;
        double nearest = 1e9;
        for (double tb : rec.beatTimes) nearest = std::fmin(nearest, std::fabs(t - tb));
        CHECK(nearest < 0.04);
    }
}

static void testLabels()
{
    CHECK(ecg::classify(45) == "bradycardia");
    CHECK(ecg::classify(72) == "normal");
    CHECK(ecg::classify(130) == "tachycardia");
    CHECK(run(50).label == "bradycardia");
    CHECK(run(72).label == "normal");
    CHECK(run(120).label == "tachycardia");
}

static void testNoiseSeeds()
{
    for (unsigned seed = 1; seed <= 10; ++seed) {
        ecg::Summary s = run(75, 0.03, seed);
        CHECK(std::fabs(s.heartRate - 75) <= 2.0);
    }
}

static void testFilters()
{
    std::vector<double> flat(100, 3.0);
    auto d = ecg::derivative(flat, 250);
    for (double v : d) CHECK(std::fabs(v) < 1e-12);

    auto sq = ecg::squareEach({-2.0, 3.0});
    CHECK(sq[0] == 4.0 && sq[1] == 9.0);

    auto mw = ecg::movingWindow(std::vector<double>(50, 1.0), 9);
    for (double v : mw) CHECK(std::fabs(v - 1.0) < 1e-12);
}

static void testTooShort()
{
    std::vector<double> tiny(10, 0.0);
    ecg::Summary s = ecg::analyze(tiny, 250);
    CHECK(s.label == "unknown");
    CHECK(s.peaks.empty());
}

int main()
{
    testRates();
    testPeakCount();
    testPeakPosition();
    testLabels();
    testNoiseSeeds();
    testFilters();
    testTooShort();

    if (failures) {
        std::printf("%d check(s) failed\n", failures);
        return 1;
    }
    std::printf("all tests passed\n");
    return 0;
}
