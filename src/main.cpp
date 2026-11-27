// main.cpp - synthetic ECG -> R peaks -> heart rate
// Author: Daniel Dehghan Ortekand
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "detector.h"
#include "signal.h"

static void usage(const char* prog)
{
    std::fprintf(stderr,
        "usage: %s [--bpm N] [--sec N] [--noise X] [--seed N] [--out file.csv]\n"
        "  --bpm    true heart rate, 20-250     (default 72)\n"
        "  --sec    recording length, >= 5      (default 30)\n"
        "  --noise  noise std dev               (default 0.02)\n"
        "  --seed   rng seed                    (default 1)\n"
        "  --out    csv output path             (default ecg_out.csv)\n", prog);
}

static bool writeCsv(const std::string& path, const ecg::Recording& rec,
                     const ecg::Summary& s)
{
    std::FILE* f = std::fopen(path.c_str(), "w");
    if (!f) { std::perror(path.c_str()); return false; }

    std::vector<char> isPeak(rec.samples.size(), 0);
    for (int p : s.peaks) isPeak[p] = 1;

    std::fprintf(f, "t,ecg,r_peak\n");
    for (size_t i = 0; i < rec.samples.size(); ++i)
        std::fprintf(f, "%.4f,%.5f,%d\n",
                     static_cast<double>(i) / rec.fs, rec.samples[i], isPeak[i] ? 1 : 0);
    std::fclose(f);
    return true;
}

int main(int argc, char** argv)
{
    ecg::SynthConfig cfg;
    std::string out = "ecg_out.csv";

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        bool hasValue = i + 1 < argc;
        if (a == "--bpm" && hasValue)        cfg.bpm = std::atof(argv[++i]);
        else if (a == "--sec" && hasValue)   cfg.seconds = std::atof(argv[++i]);
        else if (a == "--noise" && hasValue) cfg.noise = std::atof(argv[++i]);
        else if (a == "--seed" && hasValue)  cfg.seed = static_cast<unsigned>(std::atoi(argv[++i]));
        else if (a == "--out" && hasValue)   out = argv[++i];
        else { usage(argv[0]); return 1; }
    }

    if (cfg.bpm < 20 || cfg.bpm > 250 || cfg.seconds < 5 || cfg.noise < 0) {
        usage(argv[0]);
        return 1;
    }

    ecg::Recording rec = ecg::synthesize(cfg);
    ecg::Summary s = ecg::analyze(rec.samples, rec.fs);

    std::printf("true rate   : %.1f bpm\n", cfg.bpm);
    std::printf("estimated   : %.1f bpm (abs. error %.2f)\n",
                s.heartRate, std::fabs(s.heartRate - cfg.bpm));
    std::printf("R peaks     : %zu detected, %zu in the signal\n",
                s.peaks.size(), rec.beatTimes.size());
    std::printf("mean RR     : %.3f s\n", s.meanRR);
    std::printf("class       : %s\n", s.label.c_str());

    if (!writeCsv(out, rec, s)) return 1;
    std::printf("written     : %s\n", out.c_str());
    return 0;
}
