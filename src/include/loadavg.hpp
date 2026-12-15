#pragma once

#include "duckdb.hpp"

namespace duckdb {
namespace loadavg {

//! The system load average: the mean number of runnable (on Linux, also uninterruptible) tasks.
struct LoadAverage {
	double load_1m;
	double load_5m;
	double load_15m;
};

LoadAverage Read();

} // namespace loadavg
} // namespace duckdb
