//
// Created by Billy Chakravorty on 15/09/2025.
//

#include "quant/momentum.hpp"

namespace quant {

    MomentumStrategy::MomentumStrategy(EmaParams p)
        : params_(p) {}

    void MomentumStrategy::on_bar(const Bar& b) {
        closes_.push_back(b.close);

        // Recalculate EMAs each time
        ema_fast_ = ema(closes_, params_.fast);
        ema_slow_ = ema(closes_, params_.slow);

        if (closes_.size() < static_cast<std::size_t>(params_.slow)) {
            last_signal_ = std::nullopt; // not enough data yet
            return;
        }

        double fast_prev = ema_fast_[ema_fast_.size() - 2];
        double slow_prev = ema_slow_[ema_slow_.size() - 2];
        double fast_curr = ema_fast_.back();
        double slow_curr = ema_slow_.back();

        Signal sig{};
        if (fast_prev <= slow_prev && fast_curr > slow_curr) {
            sig.buy = true;   // golden cross
            last_signal_ = sig;
        } else if (fast_prev >= slow_prev && fast_curr < slow_curr) {
            sig.sell = true;  // death cross
            last_signal_ = sig;
        } else {
            last_signal_ = std::nullopt; // no action
        }
    }

    std::optional<Signal> MomentumStrategy::signal() const {
        return last_signal_;
    }

} // namespace quant
