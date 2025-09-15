#include "quant/csv_reader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <chrono>

namespace quant {

    // Yahoo-style: Date,Open,High,Low,Close,Adj Close,Volume
    std::vector<Bar> load_csv(const std::string& filepath) {
        std::vector<Bar> data;
        std::ifstream file(filepath);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open CSV file: " + filepath);
        }

        std::string line;
        bool first_line = true;

        while (std::getline(file, line)) {
            if (first_line) {
                first_line = false; // skip header
                continue;
            }

            std::stringstream ss(line);
            std::string token;
            std::vector<std::string> tokens;
            while (std::getline(ss, token, ',')) {
                tokens.push_back(token);
            }

            if (tokens.size() < 7) continue;

            Bar bar{};

            // parse YYYY-MM-DD
            std::tm tm{};
            std::istringstream date_ss(tokens[0]);
            date_ss >> std::get_time(&tm, "%Y-%m-%d");
            if (!date_ss.fail()) {
                std::chrono::year_month_day ymd{
                    std::chrono::year{tm.tm_year + 1900},
                    std::chrono::month{static_cast<unsigned>(tm.tm_mon + 1)},
                    std::chrono::day{static_cast<unsigned>(tm.tm_mday)}
                };
                bar.date = std::chrono::sys_days{ymd};
            }

            bar.open      = std::stod(tokens[1]);
            bar.high      = std::stod(tokens[2]);
            bar.low       = std::stod(tokens[3]);
            bar.close     = std::stod(tokens[4]);
            bar.adj_close = std::stod(tokens[5]);
            bar.volume    = std::stod(tokens[6]);

            data.push_back(bar);
        }

        return data;
    }

    // MetaStock/CSI-style:
    // <TICKER>,<PER>,<DATE yyyymmdd>,<TIME hhmmss>,<OPEN>,<HIGH>,<LOW>,<CLOSE>,<VOL>,<OPENINT>
    // MetaStock/CSI-style:
// <TICKER>,<PER>,<DATE yyyymmdd>,<TIME hhmmss>,<OPEN>,<HIGH>,<LOW>,<CLOSE>,<VOL>,<OPENINT>
std::vector<Bar> load_metastock_csv(const std::string& filepath) {
    std::vector<Bar> data;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open MetaStock/CSI file: " + filepath);
    }

    auto trim = [](std::string& s) {
        while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r')) s.erase(s.begin());
        while (!s.empty() && (s.back()  == ' ' || s.back()  == '\t' || s.back()  == '\r')) s.pop_back();
    };
    auto strip_commas = [](std::string& s) {
        s.erase(std::remove(s.begin(), s.end(), ','), s.end());
    };
    auto safe_stod = [&](std::string s, double& out) -> bool {
        trim(s);
        strip_commas(s);
        if (s.empty()) return false;
        try { out = std::stod(s); return true; }
        catch (...) { return false; }
    };
    auto all_digits = [](const std::string& s) {
        return !s.empty() && std::all_of(s.begin(), s.end(), ::isdigit);
    };

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        // split by comma
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) {
            trim(token);
            tokens.push_back(token);
        }

        // Expect at least: TICKER, PER, DATE(yyyymmdd), TIME, OPEN, HIGH, LOW, CLOSE, VOL
        if (tokens.size() < 9) continue;

        // Skip header/invalid lines where DATE field isn't 8 digits
        if (tokens[2].size() != 8 || !all_digits(tokens[2])) continue;

        // Parse date
        Bar bar{};
        const std::string& d = tokens[2];
        int y = std::stoi(d.substr(0, 4));
        unsigned m = static_cast<unsigned>(std::stoi(d.substr(4, 2)));
        unsigned day = static_cast<unsigned>(std::stoi(d.substr(6, 2)));
        std::chrono::year_month_day ymd{std::chrono::year{y}, std::chrono::month{m}, std::chrono::day{day}};
        bar.date = std::chrono::sys_days{ymd};

        // Parse numbers (handle commas / blanks)
        double v = 0.0;
        if (!safe_stod(tokens[4], bar.open))   continue;
        if (!safe_stod(tokens[5], bar.high))   continue;
        if (!safe_stod(tokens[6], bar.low))    continue;
        if (!safe_stod(tokens[7], bar.close))  continue;
        bar.adj_close = bar.close;
        if (!safe_stod(tokens[8], bar.volume)) continue;

        data.push_back(bar);
    }

    return data;
}


} // namespace quant
