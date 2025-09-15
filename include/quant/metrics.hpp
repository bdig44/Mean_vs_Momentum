//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once

#include <vector>

namespace quant::metrics {

    // Annualized return from equity curve (daily bars, 252 trading days/year by default)
    double cagr(const std::vector<double>& equity, int trading_days = 252);

    // Max peak-to-trough drawdown from an equity curve
    double max_drawdown(const std::vector<double>& equity);

    // Sharpe ratio using simple returns; rf = risk-free daily rate (set 0)
    double sharpe(const std::vector<double>& equity, double rf = 0.0, int trading_days = 252);

} // namespace quant::metrics
