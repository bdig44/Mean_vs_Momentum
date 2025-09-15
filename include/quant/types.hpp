#pragma once

#include <chrono>

namespace quant {

    // Day-precision civil date alias
    using Date = std::chrono::sys_days;

    // One OHLCV bar (daily price + volume)
    struct Bar {
        Date   date{};          // trading day
        double open{0.0};
        double high{0.0};
        double low{0.0};
        double close{0.0};
        double adj_close{0.0};  // adjusted close for total return
        double volume{0.0};
    };

    // Current position (open in the market)
    struct Position {
        int    qty{0};          // positive = long, negative = short
        double avg_price{0.0};  // average entry price
    };

    // Completed trade record
    struct Trade {
        Date   entry_date{};
        Date   exit_date{};
        double entry_price{0.0};
        double exit_price{0.0};
        int    qty{0};
        double pnl{0.0};        // realized profit or loss
    };

} // namespace quant
