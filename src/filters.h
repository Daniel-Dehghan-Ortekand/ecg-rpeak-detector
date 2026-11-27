// filters.h - the three stages used before thresholding
// Author: Daniel Dehghan Ortekand
#pragma once

#include <vector>

namespace ecg {

std::vector<double> derivative(const std::vector<double>& x, int fs);
std::vector<double> squareEach(const std::vector<double>& x);
std::vector<double> movingWindow(const std::vector<double>& x, int width);

}  // namespace ecg
