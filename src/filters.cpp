// filters.cpp
// Author: Daniel Dehghan Ortekand
#include "filters.h"

#include <algorithm>

namespace ecg {

// five point derivative: y[n] = fs/8 * (2x[n+2] + x[n+1] - x[n-1] - 2x[n-2])
std::vector<double> derivative(const std::vector<double>& x, int fs)
{
    const int n = static_cast<int>(x.size());
    std::vector<double> y(n, 0.0);
    for (int i = 2; i < n - 2; ++i)
        y[i] = (2 * x[i + 2] + x[i + 1] - x[i - 1] - 2 * x[i - 2]) * fs / 8.0;
    return y;
}

std::vector<double> squareEach(const std::vector<double>& x)
{
    std::vector<double> y(x.size());
    for (size_t i = 0; i < x.size(); ++i) y[i] = x[i] * x[i];
    return y;
}

// centered moving average, uses prefix sums so it is O(n)
std::vector<double> movingWindow(const std::vector<double>& x, int width)
{
    const int n = static_cast<int>(x.size());
    std::vector<double> prefix(n + 1, 0.0), y(n, 0.0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + x[i];

    for (int i = 0; i < n; ++i) {
        int a = std::max(0, i - width / 2);
        int b = std::min(n, i + width / 2 + 1);
        y[i] = (prefix[b] - prefix[a]) / (b - a);
    }
    return y;
}

}  // namespace ecg
