//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once

#include <optional>
#include <vector>
#include "quant/strategy.hpp"
#include "quant/indicators.hpp"

namespace quant {

    struct EmaParams {
        int fast = 12;
        int slow = 26;
    };

    class MomentumStrategy final : public IStrategy {
    public:
        explicit MomentumStrategy(EmaParams p);

        void on_bar(const Bar& b) override;
        std::optional<Signal> signal() const override;
        std::string name() const override { return "Momentum(EMA)"; }

    private:
        EmaParams params_;
        std::vector<double> closes_;      // rolling close prices
        std::vector<double> ema_fast_;    // cached EMA(fast)
        std::vector<double> ema_slow_;    // cached EMA(slow)
        std::optional<Signal> last_signal_;
    };

} // namespace quant
