#include "quant/broker.hpp"
#include <cmath>
#include <stdexcept>

namespace quant {

    static double apply_buy_cost(double px, double bps) { return px * (1.0 + bps * 1e-4); }
    static double apply_sell_cost(double px, double bps) { return px * (1.0 - bps * 1e-4); }

    Broker::Broker(double initial_cash, Fees fees, Slippage slippage)
        : cash_(initial_cash), fees_(fees), slippage_(slippage) {}

    void Broker::on_bar(const Bar& b) {
        last_price_ = b.close;
        last_date_  = b.date;
    }

    void Broker::execute(const Signal& sig, double px) {
        if (px <= 0.0) return;

        // slippage first
        double px_slip = sig.buy ? slippage_.apply(px, true)
                                 : slippage_.apply(px, false);

        // guards
        if (sig.buy  && pos_.qty > 0)  return;
        if (sig.sell && pos_.qty <= 0) return;

        if (sig.buy) {
            double px_with_cost = apply_buy_cost(px_slip, fees_.bps);
            double available = cash_ - fees_.commission_per_trade;
            if (available <= 0.0) return;

            int qty = static_cast<int>(std::floor(available / px_with_cost));
            if (qty <= 0) return;

            double notional   = qty * px_with_cost;
            double total_cost = notional + fees_.commission_per_trade;
            if (total_cost > cash_) return;

            double prior_notional = pos_.avg_price * pos_.qty;
            double new_notional   = prior_notional + qty * px_with_cost;
            pos_.qty += qty;
            pos_.avg_price = (pos_.qty > 0) ? (new_notional / pos_.qty) : 0.0;

            cash_ -= total_cost;

            Trade t{};
            t.entry_date  = last_date_;
            t.entry_price = px_with_cost;
            t.qty         = qty;
            trades_.push_back(t);
        }

        if (sig.sell) {
            if (pos_.qty <= 0) return;

            int qty = pos_.qty;
            double px_net   = apply_sell_cost(px_slip, fees_.bps);
            double proceeds = qty * px_net;
            double total_credit = proceeds - fees_.commission_per_trade;

            if (!trades_.empty() && trades_.back().exit_price == 0.0 && trades_.back().qty > 0) {
                Trade& t = trades_.back();
                t.exit_date  = last_date_;
                t.exit_price = px_net;
                t.pnl        = (t.exit_price - t.entry_price) * t.qty
                               - 2.0 * fees_.commission_per_trade;
            } else {
                Trade t{};
                t.entry_date  = last_date_;
                t.exit_date   = last_date_;
                t.entry_price = pos_.avg_price;
                t.exit_price  = px_net;
                t.qty         = qty;
                t.pnl         = (t.exit_price - t.entry_price) * t.qty
                                - 2.0 * fees_.commission_per_trade;
                trades_.push_back(t);
            }

            cash_ += total_credit;
            pos_.qty = 0;
            pos_.avg_price = 0.0;
        }
    }

    double Broker::cash() const { return cash_; }
    double Broker::equity() const { return cash_ + static_cast<double>(pos_.qty) * last_price_; }
    const Position& Broker::position() const { return pos_; }
    const std::vector<Trade>& Broker::trades() const { return trades_; }

} // namespace quant
