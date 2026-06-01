#pragma once

#include <rfmel/cosite/InhibitVirtualAperture.h>
#include <rfmel/rfmeltypes/RFMEL.h>
#include <memory>
#include <string>
#include <vector>

namespace ams::iface::rfmel
{
	/// @brief Provides access to the COSITE and blanking functionality of the MFA.
	/// @RequiredIfCosite This class must be provided in all RF MEL implementations that support COSITE. See individual class members for details.
	class COSITEMEL : public RFMEL
	{
	public:
		~COSITEMEL() override = default;

		/// @brief Allows Skill to request the access to an Inhibit Virtual Aperture for Antenna Jobs.
		/// @RequiredIfCosite This function supports passing requests and must be provided by the implementer of all RF MEL implementations.
		[[nodiscard]] virtual ams::iface::mel::RequestFor<InhibitVirtualAperture> requestInhibitVirtualAperture(
			VirtualApertureDefinitionID vaDefID, Priority priority, const std::string& vaDefFileInfo,
			const std::vector<ams::iface::mel::UCI_ID>& serviceIDs) = 0;

		/// @brief Creates an instance of the COSITE RF MEL.
		static std::shared_ptr<ams::iface::rfmel::COSITEMEL> create(const std::string& melConfiguration);

	protected:
		COSITEMEL() = default;
		COSITEMEL(const COSITEMEL&) = default;
		COSITEMEL(COSITEMEL&&) = default;
		COSITEMEL& operator=(const COSITEMEL&) = default;
		COSITEMEL& operator=(COSITEMEL&&) = default;
	};

} // namespace ams::iface::rfmel
