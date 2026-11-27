// detector.h - R peak detection and heart rate classification
// Author: Daniel Dehghan Ortekand
#pragma once

#include <string>
#include <vector>

namespace ecg {

struct Summary {
    std::vector<int> peaks;       // sample index of each R peak
    std::vector<double> rr;       // RR intervals in seconds
    double meanRR = 0.0;
    double heartRate = 0.0;       // bpm
    std::string label;            // bradycardia / normal / tachycardia / unknown
};

std::vector<int> findRPeaks(const std::vector<double>& raw,
                            const std::vector<double>& integrated, int fs);

std::string classify(double bpm);

Summary analyze(const std::vector<double>& samples, int fs);

}  // namespace ecg
