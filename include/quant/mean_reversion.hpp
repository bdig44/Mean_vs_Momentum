//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once

#include <optional>
#include <vector>
#include "quant/strategy.hpp"

namespace quant {

    struct MeanRevParams {
        int window = 20;     // rolling window for mean/std
        double k   = 1.5;    // enter long if z < -k
        double exit_z = -0.2; // exit when z > exit_z (closer to mean)
        int max_hold = 0;    // 0 = no time stop; else exit after N bars
    };

    class MeanReversionStrategy final : public IStrategy {
    public:
        explicit MeanReversionStrategy(MeanRevParams p);

        void on_bar(const Bar& b) override;
        std::optional<Signal> signal() const override;
        std::string name() const override { return "MeanReversion(Z)"; }

    private:
        MeanRevParams params_;
        std::vector<double> closes_;
        std::optional<Signal> last_signal_;
        int bars_held_ = 0; // track holding period after an entry
    };

} // namespace quant
