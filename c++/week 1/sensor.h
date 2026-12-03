#pragma once
#include <vector>

enum class Status { Normal, Warning, Critical };

struct SensorSummary {
  double mean;
  double stddev;
  double min;
  double max;
  Status status;
};

struct Thresholds {
  double warning = 2.0;
  double critical = 10.0;
};

SensorSummary analyze(const std::vector<double>& readings,
                      const Thresholds& t = {});
const char* status_name(Status status);