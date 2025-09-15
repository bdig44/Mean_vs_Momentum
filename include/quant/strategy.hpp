//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once

#include <optional>
#include <string>
#include "quant/types.hpp"

namespace quant {

    struct Signal {
        bool buy  = false;  // enter/increase long
        bool sell = false;  // exit/close long (we’ll add shorting later)
    };

    class IStrategy {
    public:
        virtual ~IStrategy() = default;

        // Feed the next bar to the strategy (update internal state)
        virtual void on_bar(const Bar& b) = 0;

        // Read the most recent signal (or std::nullopt if no action)
        virtual std::optional<Signal> signal() const = 0;

        // Name for logging/CLI
        virtual std::string name() const = 0;
    };

} // namespace quant
