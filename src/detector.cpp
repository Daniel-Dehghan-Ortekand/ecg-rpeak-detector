// detector.cpp
// Author: Daniel Dehghan Ortekand
#include "detector.h"

#include <algorithm>

#include "filters.h"

namespace ecg {

std::vector<int> findRPeaks(const std::vector<double>& raw,
                            const std::vector<double>& integrated, int fs)
{
    const int n = static_cast<int>(raw.size());
    std::vector<int> peaks;
    if (n < fs) return peaks;

    // ignore the first half second when picking the reference maximum
    double top = *std::max_element(integrated.begin() + fs / 2, integrated.end());
    const double thr = 0.4 * top;
    const int refractory = static_cast<int>(0.25 * fs);
    const int reach = static_cast<int>(0.10 * fs);

    int i = 0;
    while (i < n) {
        if (integrated[i] <= thr) { ++i; continue; }

        // one region above the threshold = one candidate beat
        int j = i, best = i;
        while (j < n && integrated[j] > thr) {
            if (integrated[j] > integrated[best]) best = j;
            ++j;
        }
        i = j;

        // move to the real maximum of the raw signal near the candidate
        int lo = std::max(0, best - reach);
        int hi = std::min(n - 1, best + reach);
        int r = lo;
        for (int k = lo; k <= hi; ++k)
            if (raw[k] > raw[r]) r = k;

        if (!peaks.empty() && r - peaks.back() < refractory) {
            if (raw[r] > raw[peaks.back()]) peaks.back() = r;
            continue;
        }
        peaks.push_back(r);
    }
    return peaks;
}

std::string classify(double bpm)
{
    if (bpm <= 0) return "unknown";
    if (bpm < 60) return "bradycardia";
    if (bpm > 100) return "tachycardia";
    return "normal";
}

Summary analyze(const std::vector<double>& samples, int fs)
{
    Summary s;
    auto integ = movingWindow(squareEach(derivative(samples, fs)),
                              static_cast<int>(0.15 * fs));
    s.peaks = findRPeaks(samples, integ, fs);

    if (s.peaks.size() < 2) {
        s.label = "unknown";
        return s;
    }

    double sum = 0.0;
    for (size_t k = 1; k < s.peaks.size(); ++k) {
        double d = static_cast<double>(s.peaks[k] - s.peaks[k - 1]) / fs;
        s.rr.push_back(d);
        sum += d;
    }
    s.meanRR = sum / s.rr.size();
    s.heartRate = 60.0 / s.meanRR;
    s.label = classify(s.heartRate);
    return s;
}

}  // namespace ecg
