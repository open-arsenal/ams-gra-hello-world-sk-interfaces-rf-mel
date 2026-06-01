#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <rfmel/virtualaperture/BaseVirtualAperture.h>

#include <future>

namespace ams::iface::rfmel
{
	/// @brief Provides access to inhibit MFA resources for high priority skill execution.
	/// @RequiredIfCosite This class enables COSITE management and must be provided in RF MEL implementations for MFAs that support it.
	/// See individual members for details.
	class InhibitVirtualAperture : public BaseVirtualAperture
	{
	public:
		InhibitVirtualAperture() = default;
		~InhibitVirtualAperture() override = default;
		InhibitVirtualAperture(const InhibitVirtualAperture &) = delete;
		InhibitVirtualAperture(InhibitVirtualAperture &&) = delete;
		InhibitVirtualAperture &operator=(const InhibitVirtualAperture &) = delete;
		InhibitVirtualAperture &operator=(InhibitVirtualAperture &&) = delete;

		/// @brief Activate a requested inhibit
		/// @param inhibitRequestID id of the previously requested inhibit
		/// @return true if activation is successful, false otherwise
		/// @return ID of an accepted inhibit request, or an error
		/// @RequiredIfCosite This class provides required RF MEL functionality for COSITE and
		/// must be provided by the implementer in all RF MEL implementations if the MFA supports
		/// COSITE management. See individual members for details.
		[[nodiscard]] virtual std::future<ams::iface::mel::ErrorOr<bool>> activate(InhibitRequestID inhibitRequestID) = 0;

		/// @brief Deactivate a requested and activated inhibit
		/// @param inhibitRequestID id of the previously requested and activated inhibit
		/// @return true if deactivation is successful, false otherwise
		/// @return ID of an accepted inhibit request, or an error
		/// @RequiredIfCosite This class provides required RF MEL functionality for COSITE and
		/// must be provided by the implementer in all RF MEL implementations if the MFA supports
		/// COSITE management. See individual members for details.
		[[nodiscard]] virtual std::future<ams::iface::mel::ErrorOr<bool>> deactivate(InhibitRequestID inhibitRequestID) = 0;

		/// @brief Request an MFA to prepare for a frequency range to be inhibited
		/// @param freqRange Requested frequency range to inhibit
		/// @param priority Priority of the inhibit request
		/// @return ID of an accepted inhibit request, or an error
		/// @RequiredIfCosite This class provides required RF MEL functionality for COSITE and
		/// must be provided by the implementer in all RF MEL implementations if the MFA supports
		/// COSITE management. See individual members for details.
		[[nodiscard]] virtual ams::iface::mel::ErrorOr<InhibitRequestID> request(ams::iface::rfmel::FrequencyRange freqRange,
																				 ams::iface::rfmel::Priority priority) = 0;
	};

} // namespace ams::iface::rfmel
