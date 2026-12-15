# loadavg

A DuckDB extension that reads the system load average on Linux and macOS.

```sql
LOAD loadavg;

SELECT * FROM load_average();

-- Load per CPU, with the cpustat extension
SELECT load_1m / (SELECT count(DISTINCT cpu) FROM cpu_times()) AS load_per_cpu FROM load_average();
```

## Functions

### `load_average()`

One row, from `getloadavg(3)`.

| Column | Type | Meaning |
|---|---|---|
| `load_1m` | DOUBLE | The mean number of runnable tasks over the last minute |
| `load_5m` | DOUBLE | The same over 5 minutes |
| `load_15m` | DOUBLE | The same over 15 minutes |

Linux also counts tasks waiting in uninterruptible sleep (usually disk I/O); macOS counts only runnable
ones.

## Safety

`load_average()` refuses to run when `enable_external_access` is false. It starts no processes.

## Building

```sh
git clone --recurse-submodules https://github.com/akshatagarwl/duckdb-loadavg
cd duckdb-loadavg
GEN=ninja make release
make test
```

The extension targets DuckDB v2.0.1 (the `duckdb` submodule). To load a local build into the DuckDB CLI,
start it with `-unsigned` and `LOAD 'build/release/extension/loadavg/loadavg.duckdb_extension'`.

## License

MIT
