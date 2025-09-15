//
// Created by Billy Chakravorty on 15/09/2025.
//

#pragma once

#include <vector>
#include <numeric>   // for std::accumulate

namespace quant {

    class Series {
    public:
        Series() = default;
        Series(const std::vector<double>& values) : data(values) {}

        // return number of elements
        std::size_t size() const { return data.size(); }

        // access operator (read-only)
        double operator[](std::size_t i) const { return data[i]; }

        // mean of the series
        double mean() const;

    private:
        std::vector<double> data;
    };

} // namespace quant
