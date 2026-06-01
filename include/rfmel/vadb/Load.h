#pragma once

#include <filesystem>

#include <boost/dll.hpp>
#include <boost/function.hpp>

#include <rfmel/vadb/VirtualApertureDatabase.h>
#include <memory>

namespace ams::iface::rfmel::vadb
{
	/// @brief The entry point name, common across implementations.
	static constexpr const char* EntryPointName = "gra_iface_mel_rf_vadb_GetVADB";

	/// @brief This loader implementation must exist in the headers of the library.
	/// @Required Implementation required for all RF MEL implementations.
	inline std::shared_ptr<VirtualApertureDatabase> Load(const std::filesystem::path& libFilename)
	{
		// This function handle is deliberately kept as a "static" variable to prevent
		// the inadvertent unloading of the MEL library before the application exits.
		static auto entryPt = boost::dll::import_alias<std::shared_ptr<VirtualApertureDatabase>()>(libFilename.c_str(), EntryPointName);

		return entryPt();
	}
} // namespace ams::iface::rfmel::vadb
