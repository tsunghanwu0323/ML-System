#include "sensor.h"
#include "config.h"

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "config.txt";
    try {
        const Config cfg = Config::load(path);
        const Thresholds t{cfg.get("warning_threshold"), cfg.get("critical_threshold")};

        const std::vector<double> readings{10.0, 10.2, 9.8, 10.1, 50.0};

        const SensorSummary s = analyze(readings, t);
        std::printf("mean=%.3f stddev=%.3f min=%.3f max=%.3f status=%s\n",
                    s.mean, s.stddev, s.min, s.max, status_name(s.status));
    } catch (const ConfigError& e) {
        std::fprintf(stderr, "config error: %s\n", e.what());
        return 1;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 2;
    }
    return 0;
}