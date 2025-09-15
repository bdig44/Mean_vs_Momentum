//
// Created by Billy Chakravorty on 15/09/2025.
//

#include "quant/series.hpp"

namespace quant {

    double Series::mean() const {
        if (data.empty()) return 0.0;
        double sum = std::accumulate(data.begin(), data.end(), 0.0);
        return sum / static_cast<double>(data.size());
    }

} // namespace quant
