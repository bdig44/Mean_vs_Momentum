# Mean_vs_Momentum (C++20 Backtester)

A modular backtester built in modern C++20 to compare **momentum (EMA crossover)** 
and **mean reversion (z-score)** trading strategies.

## Features
- CSV loader for Yahoo/MetaStock data
- Momentum & Mean Reversion strategies
- Broker with commissions, bps fees, slippage
- Metrics: CAGR, Sharpe, Max Drawdown
# Mean_vs_Momentum (C++20 Backtester)

A modular backtester built in modern C++20 to compare **momentum (EMA crossover)** 
and **mean reversion (z-score)** trading strategies.

## Features
- CSV loader for Yahoo/MetaStock data
- Momentum & Mean Reversion strategies
- Broker with commissions, bps fees, slippage
- Metrics: CAGR, Sharpe, Max Drawdown
- Built with CMake, tested on macOS (clang)

## Build
```bash
mkdir build && cd build
cmake ..
make
./Mean_vs_Momentum


