// signal.h - synthetic ECG generator
// Author: Daniel Dehghan Ortekand
#pragma once

#include <vector>

namespace ecg {

struct SynthConfig {
    double bpm = 72.0;
    double seconds = 30.0;
    int fs = 250;          // sampling rate, Hz
    double noise = 0.02;   // std dev of gaussian noise
    unsigned seed = 1;
};

struct Recording {
    std::vector<double> samples;
    std::vector<double> beatTimes;   // true R-peak times in seconds
    int fs = 250;
};

Recording synthesize(const SynthConfig& cfg);

}  // namespace ecg
