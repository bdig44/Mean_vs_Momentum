//
// Created by Billy Chakravorty on 15/09/2025.
//

#include "quant/metrics.hpp"
#include <cmath>
#include <algorithm>
#include <numeric>

namespace quant::metrics {

    double cagr(const std::vector<double>& equity, int trading_days) {
        if (equity.empty()) return 0.0;
        double start = equity.front();
        double end   = equity.back();
        int n = static_cast<int>(equity.size());
        double years = static_cast<double>(n) / trading_days;
        if (start <= 0.0 || years <= 0.0) return 0.0;
        return std::pow(end / start, 1.0 / years) - 1.0;
    }

    double max_drawdown(const std::vector<double>& equity) {
        if (equity.empty()) return 0.0;
        double peak = equity.front();
        double max_dd = 0.0;
        for (double v : equity) {
            peak = std::max(peak, v);
            double dd = (peak - v) / peak;
            max_dd = std::max(max_dd, dd);
        }
        return max_dd;
    }

    double sharpe(const std::vector<double>& equity, double rf, int trading_days) {
        if (equity.size() < 2) return 0.0;

        std::vector<double> rets;
        rets.reserve(equity.size() - 1);

        for (std::size_t i = 1; i < equity.size(); ++i) {
            double r = (equity[i] / equity[i - 1]) - 1.0;
            rets.push_back(r - rf / trading_days);
        }

        double mean = std::accumulate(rets.begin(), rets.end(), 0.0) / rets.size();
        double sq_sum = 0.0;
        for (double r : rets) {
            double diff = r - mean;
            sq_sum += diff * diff;
        }
        double stdev = std::sqrt(sq_sum / rets.size());
        if (stdev < 1e-8) return 0.0;

        return std::sqrt(trading_days) * (mean / stdev);
    }

} // namespace quant::metrics
