#include "config.h"

#include <fstream>

namespace {
    std::string trim(const std::string& s) {
        const auto first = s.find_first_not_of(" \t\r");
        if (first == std::string::npos) return "";
        const auto last = s.find_last_not_of(" \t\r");
        return s.substr(first, last - first + 1);
    }

    std::string where(const std::string& path, int line_no) {
        return path + ":" + std::to_string(line_no) + ": ";
    }
}

Config Config::load(const std::string& path) {
    std::ifstream file(path);

    if (!file) {
        throw ConfigError("cannot open config file: " + path);
    }

    Config cfg;
    cfg.path_ = path;
    std::string raw;
    int line_no = 0;

    while (std::getline(file, raw)) {
        ++line_no;
        const std::string line = trim(raw);
        if (line.empty() || line.front() == '#') continue;

        const auto eq = line.find('=');
        if (eq == std::string::npos) {
            throw ConfigError(where(path, line_no) + "missing '=' in \"" + line + "\"");
        }

        const std::string key = trim(line.substr(0, eq));
        const std::string value = trim(line.substr(eq + 1));
        if (key.empty()) {
            throw ConfigError(where(path, line_no) + "empty key");
        }

        double number = 0.0;
        try {
            std::size_t used = 0;
            number = std::stod(value, &used);
            if (used != value.size()) {
                throw std::invalid_argument("trailing characters");
            }
        } catch (const std::exception&) {
            throw ConfigError(where(path, line_no) + "cannot parse number \"" + value + "\"");
        }

        if (!cfg.values_.emplace(key, number).second) {
            throw ConfigError(where(path, line_no) + "duplicate key \"" + key + "\"");
        }
    }

    return cfg;
}

double Config::get(const std::string& key) const {
    const auto it = values_.find(key);
    if (it == values_.end()) {
        throw ConfigError(path_ + ": missing key \"" + key + "\"");
    }
    return it->second;
}