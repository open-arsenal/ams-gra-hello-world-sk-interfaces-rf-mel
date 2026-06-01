#pragma once

#include <rfmel/dea/DirectAccessEndpoint.h>
#include <rfmel/dea/DirectAccessVirtualAperture.h>
#include <rfmel/rfmeltypes/RFMEL.h>
#include <memory>
#include <string>
#include <vector>

namespace ams::iface::rfmel
{
	/// @brief Provides access to the Direct Access functionality (i.e. DEA, RDMA) of the MFA.
	/// @RequiredIfDEA This class must be provided by the implementer for all RF MEL implementations if the associated MFA
	/// supports Direct Endpoint Access. See individual members for details.
	class DEAMEL : public RFMEL
	{
	public:
		/// @brief Allows Skills to request a Direct Access Virtual Aperture for Antenna Jobs.
		/// @note that the local function info vector can be left empty if the Skill does not need to send local
		/// function information to the MFA.
		/// @note that the VA Definition File Info can be left empty if the Skill does not need to send VA
		/// configuration information to the MFA.
		/// @RequiredIfDEA This function passes Antenna Jobs requests in support of required RF MEL functionality
		/// and must be must be provided by the implementer for all RF MEL implementations if the associated MFA
		/// supports Direct Endpoint Access.
		[[nodiscard]] virtual ams::iface::mel::RequestFor<DirectAccessVirtualAperture> requestDirectAccessVirtualAperture(
			VirtualApertureDefinitionID vaDefID, Priority priority, const std::vector<std::string>& localFunctionInfo,
			const std::string& vaDefFileInfo) = 0;

		/// @brief Function passes RDMA parameters to the MFA to register an external direct access endpoint.
		/// @RequiredIfDEA This function passes RDMA parameters in support of required RF MEL functionality
		/// and must be included as-is in all RF MEL implementations if the associated MFA supports RDMA and Direct Endpoint Access.
		/// @note DEA only supports AMS VITA data types. The implementation internally will choose which size of
		/// supported AMS VITA packet (Small, Medium, etc) to use for the endpoint. The chosen size will be queryable by the skill using the
		/// endpoint's getAssignedDataFormat() member function.
		/// @RequiredIfRDMA This function passes RDMA parameters in support of required RF MEL functionality
		/// and must be must be provided by the implementer for all RF MEL implementations if the associated
		/// MFA supports Direct Endpoint Access and RDMA.
		[[nodiscard]] virtual ams::iface::mel::RequestFor<ExternalEndpoint> registerExternalDAEndpoint(
			const RDMAExternalEndpointParams& externalParams) = 0;

		~DEAMEL() override = default;

		/// @brief Creates an instance of the RF MEL.
		static std::shared_ptr<ams::iface::rfmel::DEAMEL> create(const std::string& melConfiguration);

	protected:
		DEAMEL() = default;
		DEAMEL(const DEAMEL&) = default;
		DEAMEL(DEAMEL&&) = default;
		DEAMEL& operator=(const DEAMEL&) = default;
		DEAMEL& operator=(DEAMEL&&) = default;
	};
} // namespace ams::iface::rfmel
