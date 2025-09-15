#pragma once

#include <vector>

namespace quant {

    // Simple Moving Average over 'window' elements.
    // Returns a vector of SMA values aligned with input size (front values may be 0 until enough data).
    std::vector<double> sma(const std::vector<double>& data, int window);

    // Exponential Moving Average with smoothing factor alpha = 2 / (window+1).
    // Returns a vector of EMA values aligned with input size.
    std::vector<double> ema(const std::vector<double>& data, int window);

} // namespace quant
