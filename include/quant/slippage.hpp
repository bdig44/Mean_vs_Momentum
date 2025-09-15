//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once
#include <random>

namespace quant {

    // Simple slippage model: +/- pct% of price
    struct Slippage {
        double pct = 0.0; // e.g. 0.001 = 0.1%

        double apply(double price, bool is_buy) const {
            if (pct <= 0.0) return price;
            if (is_buy)  return price * (1.0 + pct);
            else         return price * (1.0 - pct);
        }
    };

} // namespace quant
