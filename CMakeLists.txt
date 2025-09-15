cmake_minimum_required(VERSION 3.20)
project(Mean_vs_Momentum LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Mean_vs_Momentum
        src/main.cpp
        src/csv_reader.cpp
        src/series.cpp
        src/indicators.cpp
        src/momentum.cpp
        src/mean_reversion.cpp
        src/broker.cpp
        src/backtester.cpp
        src/metrics.cpp
)

target_include_directories(Mean_vs_Momentum PUBLIC include)
