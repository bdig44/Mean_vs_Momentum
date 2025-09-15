#pragma once
#include <vector>
#include "quant/types.hpp"
#include "quant/broker.hpp"
#include "quant/slippage.hpp"

namespace quant {

    struct BacktestConfig {
        double initial_cash = 100000.0;
        Fees fees{};
        Slippage slippage{};   // <-- added
    };

    struct BacktestResult {
        std::vector<double> equity_curve;
        std::vector<Trade>  trades;
    };

    class Backtester {
    public:
        BacktestResult run(const std::vector<Bar>& data,
                           IStrategy& strategy,
                           const BacktestConfig& cfg);
    };

} // namespace quant
