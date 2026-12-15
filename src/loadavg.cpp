// System headers first: DuckDB's helper.hpp redefines __restrict, which the macOS SDK uses.
#include <cstdlib>

#include "loadavg.hpp"

#include "duckdb/common/exception.hpp"

namespace duckdb {
namespace loadavg {

LoadAverage Read() {
#if defined(__APPLE__) || defined(__linux__)
	double values[3];
	if (getloadavg(values, 3) != 3) {
		throw IOException("loadavg: getloadavg failed");
	}
	return {values[0], values[1], values[2]};
#else
	throw NotImplementedException("loadavg: only Linux and macOS are supported");
#endif
}

} // namespace loadavg
} // namespace duckdb
