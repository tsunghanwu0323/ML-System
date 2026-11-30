#pragma once

#include <string>
#include <map>

class ConfigError : public std::runtime_error {
public:
    explicit ConfigError(const std::string& msg) : std::runtime_error(msg) {}
};

class Config {
private:
    std::string path_;
    std::map<std::string, double> values_;

public:
    static Config load(const std::string& path);
    double get(const std::string& key) const;
};