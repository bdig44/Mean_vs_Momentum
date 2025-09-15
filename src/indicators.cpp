#include "quant/indicators.hpp"
#include <numeric>

namespace quant {

    std::vector<double> sma(const std::vector<double>& data, int window) {
        std::vector<double> result(data.size(), 0.0);
        if (window <= 0 || data.size() < static_cast<std::size_t>(window)) {
            return result; // just zeros if window invalid
        }

        double sum = 0.0;
        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            sum += data[i];
            if (i >= window) {
                sum -= data[i - window];
            }
            if (i >= window - 1) {
                result[i] = sum / window;
            }
        }
        return result;
    }

    std::vector<double> ema(const std::vector<double>& data, int window) {
        std::vector<double> result(data.size(), 0.0);
        if (window <= 0 || data.empty()) {
            return result;
        }

        double alpha = 2.0 / (window + 1.0);

        // start EMA with the first data point
        result[0] = data[0];

        for (std::size_t i = 1; i < data.size(); ++i) {
            result[i] = alpha * data[i] + (1 - alpha) * result[i - 1];
        }

        return result;
    }

} // namespace quant
