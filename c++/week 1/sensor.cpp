#include "sensor.h"

#include <cmath>

SensorSummary analyze(const std::vector<double>& readings, const Thresholds& t) {
    double sum = 0.0;
    double mn = readings.front();
    double mx = readings.front();
    for (double v : readings) {
        sum += v;
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }
    const double n = static_cast<double>(readings.size());
    const double mean = sum / n;

    double sq = 0.0;
    for (double v : readings) {
        const double d = v - mean;
        sq += d * d;
    }
    const double stddev = std::sqrt(sq / n);

    Status status = Status::Normal;
    if (stddev > t.critical) {
        status = Status::Critical;
    } else if (stddev > t.warning) {
        status = Status::Warning;
    }

    return SensorSummary{mean, stddev, mn, mx, status};
}

const char* status_name(Status s) {
    switch (s) {
        case Status::Normal: return "Normal";
        case Status::Warning: return "Warning";
        case Status::Critical: return "Critical";
    }
    return "Unknown";
}