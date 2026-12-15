#define DUCKDB_EXTENSION_MAIN

#include "loadavg_extension.hpp"
#include "loadavg.hpp"

#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/table_function.hpp"
#include "duckdb/main/settings.hpp"

namespace duckdb {

namespace {

struct LoadState : public GlobalTableFunctionState {
	bool done = false;
};

unique_ptr<FunctionData> LoadBind(ClientContext &, TableFunctionBindInput &, vector<LogicalType> &types,
                                  vector<Identifier> &names) {
	names = {"load_1m", "load_5m", "load_15m"};
	types = {LogicalType::DOUBLE, LogicalType::DOUBLE, LogicalType::DOUBLE};
	return nullptr;
}

unique_ptr<GlobalTableFunctionState> LoadInit(ClientContext &context, TableFunctionInitInput &) {
	if (!Settings::Get<EnableExternalAccessSetting>(context)) {
		throw PermissionException(
		    "loadavg: reading the load average is disabled because enable_external_access is false");
	}
	return make_uniq<LoadState>();
}

void LoadFunction(ClientContext &, TableFunctionInput &data, DataChunk &output) {
	auto &state = data.global_state->Cast<LoadState>();
	if (state.done) {
		return;
	}
	state.done = true;
	auto load = loadavg::Read();
	output.data[0].Append(Value::DOUBLE(load.load_1m));
	output.data[1].Append(Value::DOUBLE(load.load_5m));
	output.data[2].Append(Value::DOUBLE(load.load_15m));
	output.CheckCardinality(1);
}

} // namespace

static void LoadInternal(ExtensionLoader &loader) {
	loader.RegisterFunction(TableFunction("load_average", {}, LoadFunction, LoadBind, LoadInit));
}

void LoadavgExtension::Load(ExtensionLoader &loader) {
	LoadInternal(loader);
}

std::string LoadavgExtension::Name() {
	return "loadavg";
}

std::string LoadavgExtension::Version() const {
#ifdef EXT_VERSION_LOADAVG
	return EXT_VERSION_LOADAVG;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(loadavg, loader) {
	duckdb::LoadInternal(loader);
}
}
