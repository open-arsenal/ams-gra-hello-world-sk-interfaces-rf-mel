#pragma once

#include <math/geometry/Geometry.h>
#include <math/units/UTCTime.h>
#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <rfmel/vadb/VADBException.h>
#include <rfmel/vadb/VirtualApertureDefinition.h>
#include <rfmel/vadb/VirtualApertureInstanceDescriptor.h>

#include <boost/dll.hpp>
#include <boost/function.hpp>
#include <filesystem>
#include <memory>
#include <set>

namespace ams::iface::rfmel::vadb
{
	/// @brief Allows the querying of various attributes of Virtual Apertures and their Instances.
	/// @Required Implementation required for all RF MEL implementations. See individual class members for additional details.
	/// This class provides required RF MEL functionality for querying Virtual Apertures, and must be provided
	/// by the implementer in all RF MEL implementations. See individual members for details
	class VirtualApertureDatabase
	{
	public:
		virtual ~VirtualApertureDatabase() = default;

		VirtualApertureDatabase(const VirtualApertureDatabase&) = delete;
		VirtualApertureDatabase(VirtualApertureDatabase&&) = delete;
		VirtualApertureDatabase& operator=(const VirtualApertureDatabase&) = delete;
		VirtualApertureDatabase& operator=(VirtualApertureDatabase&&) = delete;

		/// @brief Retrieves the same MFA_Info available via the RFMEL at runtime.
		/// @Required This function supports Retrieving MFA_Info data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual const ams::iface::rfmel::RFMFAInfo& getRFMFAInfo() const = 0;

		/// @brief Parses the given VA database file, adding one or more definitions to the store.
		/// Throws VADBException if the definitions could not be loaded.
		/// @Required This function supports Parsing VA database files and must be provided by the implementer for all RF MEL implementations
		virtual void loadVirtualApertureDefinitions(std::filesystem::path& definitionsFile) = 0;

		/// @brief Returns a list of IDs of known Virtual Apertures.
		/// @Required This function Returns Virtual Aperture IDs and must be provided by the implementer for all RF MEL implementations
		[[nodiscard]] virtual std::set<ams::iface::rfmel::VirtualApertureDefinitionID> getAvailableVADefinitionIDs() = 0;

		/// @brief Returns a description of the specified VirtualAperture.
		/// Throws VADBException if the definition is not found.
		/// @Required This function Returns Virtual Aperture descriptions and must be provided by the implementer for all RF MEL implementations
		[[nodiscard]] virtual std::shared_ptr<VirtualApertureDefinition> get(ams::iface::rfmel::VirtualApertureDefinitionID vaDefID) = 0;

	protected:
		VirtualApertureDatabase() = default;
	};
} // namespace ams::iface::rfmel::vadb
