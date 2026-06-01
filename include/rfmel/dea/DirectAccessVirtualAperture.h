#pragma once

#include <rfmel/dea/DirectAccessEndpoint.h>
#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <rfmel/virtualaperture/BaseVirtualAperture.h>
#include <future>
#include <map>
#include <vector>
#include <chrono>
#include <functional>
#include <memory>

namespace ams::iface::rfmel
{
	/// @brief Provides direct Command-and-Control access to the MFA, if supported
	/// by the MFA and the Virtual Aperture. Command is split into control packets and
	/// data packets, with potentially distinct endpoints for control vs. data.
	/// Data may flow to the MFA (transmit packets) or from the MFA (receive packets),
	/// according to the capabilities of the VA.
	/// @RequiredIfDEA This class provides required RF MEL functionality for direct
	/// Command-and-Control access, and must be provided by the implementer in all RF
	/// MEL implementations if the MFA supports Direct Endpoint Access. See individual
	/// members for details.
	class DirectAccessVirtualAperture : public BaseVirtualAperture
	{
	public:
		/// @brief Returns the Stream ID associated with this object.
		/// @RequiredIfDEA This function passes Stream IDs and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		[[nodiscard]] virtual StreamID getStreamID() const = 0;

		/// @brief Get the Control endpoints associated with this object.
		/// @RequiredIfDEA This function passes Control endpoints and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		[[nodiscard]] virtual std::vector<std::shared_ptr<DirectAccessEndpoint>> getControlEndpoints() const = 0;

		/// @brief Get the Data endpoints associated with this object.
		/// @RequiredIfDEA This function passes Data endpoints and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		[[nodiscard]] virtual std::vector<std::shared_ptr<DirectAccessEndpoint>> getDataEndpoints() const = 0;

		/// @brief Returns the date of expiration for the requested Direct Access Virtual Aperture.
		/// @RequiredIfDEA This function passes date of expiration and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		[[nodiscard]] virtual std::chrono::system_clock::time_point getExpiration() const = 0;

		/// @brief Returns the remaining time left before the expiration of a Direct Access Virtual Aperture.
		/// @RequiredIfDEA This function passes remaining time and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		[[nodiscard]] virtual std::chrono::nanoseconds getTimeRemaining() const = 0;

		/// @brief Registers a Skill to receive notice of which endpoints are no longer operational.
		/// @RequiredIfDEA This function Registers a Skills and must be provided by the implementer
		/// for all RF MEL implementations if the associated MFA supports Direct Endpoint Access.
		virtual void setExpirationCallback(std::function<void(VirtualApertureDefinitionID &)> &callback) = 0;
	};

} // namespace ams::iface::rfmel
