#pragma once

#include <string>
#include <vector>
#include "quant/types.hpp"

namespace quant {

    // Yahoo-style: Date,Open,High,Low,Close,Adj Close,Volume
    std::vector<Bar> load_csv(const std::string& filepath);

    // MetaStock/CSI-style:
    // <TICKER>,<PER>,<DATE yyyymmdd>,<TIME hhmmss>,<OPEN>,<HIGH>,<LOW>,<CLOSE>,<VOL>,<OPENINT>
    std::vector<Bar> load_metastock_csv(const std::string& filepath);

} // namespace quant
