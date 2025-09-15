#pragma once
#include <vector>
#include "quant/types.hpp"
#include "quant/strategy.hpp"   // <-- Signal lives here
#include "quant/slippage.hpp"

namespace quant {

    struct Fees {
        double commission_per_trade = 0.0; // fixed $ commission
        double bps = 0.0;                  // basis points cost
    };

    class Broker {
    public:
        Broker(double initial_cash, Fees fees, Slippage slippage = {});

        void on_bar(const Bar& b);
        void execute(const Signal& sig, double px);

        double cash() const;
        double equity() const;

        const Position& position() const;
        const std::vector<Trade>& trades() const;

    private:
        double cash_{};
        Fees fees_{};
        Slippage slippage_{};

        Position pos_{};
        std::vector<Trade> trades_;

        double last_price_{0.0};
        Date   last_date_{};
    };

} // namespace quant
