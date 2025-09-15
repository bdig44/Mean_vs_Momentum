#include "quant/mean_reversion.hpp"
#include <numeric>
#include <cmath>

namespace quant {

    MeanReversionStrategy::MeanReversionStrategy(MeanRevParams p)
        : params_(p) {}

    void MeanReversionStrategy::on_bar(const Bar& b) {
        closes_.push_back(b.close);

        if (closes_.size() < static_cast<std::size_t>(params_.window)) {
            last_signal_ = std::nullopt;
            return; // not enough data
        }

        // compute rolling mean & std
        int w = params_.window;
        double sum = 0.0;
        for (int i = closes_.size() - w; i < static_cast<int>(closes_.size()); ++i) {
            sum += closes_[i];
        }
        double mean = sum / w;

        double sq_sum = 0.0;
        for (int i = closes_.size() - w; i < static_cast<int>(closes_.size()); ++i) {
            double diff = closes_[i] - mean;
            sq_sum += diff * diff;
        }
        double stdev = std::sqrt(sq_sum / w);

        double z = (b.close - mean) / (stdev > 1e-8 ? stdev : 1.0);

        Signal sig{};
        bool trigger = false;

        if (z < -params_.k) {
            sig.buy = true;
            trigger = true;
            bars_held_ = 0;
        } else if (z > params_.exit_z) {
            sig.sell = true;
            trigger = true;
            bars_held_ = 0;
        } else if (params_.max_hold > 0 && bars_held_ >= params_.max_hold) {
            sig.sell = true;
            trigger = true;
            bars_held_ = 0;
        }

        if (trigger) {
            last_signal_ = sig;
        } else {
            last_signal_ = std::nullopt;
            if (bars_held_ > 0) {
                bars_held_++;
            }
        }
    }

    std::optional<Signal> MeanReversionStrategy::signal() const {
        return last_signal_;
    }

} // namespace quant
