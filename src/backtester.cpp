#include "quant/backtester.hpp"
#include "quant/strategy.hpp" // for IStrategy

namespace quant {

    BacktestResult Backtester::run(const std::vector<Bar>& data,
                                   IStrategy& strategy,
                                   const BacktestConfig& cfg) {
        Broker broker(cfg.initial_cash, cfg.fees, cfg.slippage);
        BacktestResult result;
        result.equity_curve.reserve(data.size());

        for (const auto& b : data) {
            broker.on_bar(b);
            strategy.on_bar(b);

            if (auto sig = strategy.signal()) {
                broker.execute(*sig, b.close);
            }
            result.equity_curve.push_back(broker.equity());
        }
        result.trades = broker.trades();
        return result;
    }

} // namespace quant
