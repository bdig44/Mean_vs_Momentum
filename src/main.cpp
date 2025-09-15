#include <iostream>
#include <iomanip>
#include "quant/csv_reader.hpp"
#include "quant/momentum.hpp"
#include "quant/mean_reversion.hpp"
#include "quant/backtester.hpp"
#include "quant/metrics.hpp"

using std::cout;

static void report(const char* name, const quant::BacktestResult& r) {
    using namespace quant::metrics;
    cout << name << "\n";
    cout << "  Trades: " << r.trades.size() << "\n";
    cout << "  Final equity: " << r.equity_curve.back() << "\n";
    cout << std::fixed << std::setprecision(4);
    cout << "  CAGR: "   << cagr(r.equity_curve) * 100 << "%\n";
    cout << "  MaxDD: "  << max_drawdown(r.equity_curve) * 100 << "%\n";
    cout << "  Sharpe: " << sharpe(r.equity_curve) << "\n\n";
}

int main() {
    using namespace quant;

    auto bars = load_metastock_csv("data/^top40.txt");

    BacktestConfig cfg;
    cfg.initial_cash = 100000.0;
    cfg.fees = {5.0, 10.0};   // $5 + 0.10% bps fee per trade
    cfg.slippage = {0.001};   // 0.1% slippage

    Backtester bt;

    MomentumStrategy mom({5,20});
    auto mom_res = bt.run(bars, mom, cfg);
    report("Momentum (EMA 5/20)", mom_res);

    MeanReversionStrategy mr({20, 1.5, -0.2, 0});
    auto mr_res = bt.run(bars, mr, cfg);
    report("Mean Reversion (n=20, k=1.5, exit=-0.2)", mr_res);

    return 0;
}
