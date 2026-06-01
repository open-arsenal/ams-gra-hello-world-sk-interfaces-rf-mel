#pragma once

#include <rfmel/uci_common/rfprofiletypes/RF_Profile.h>
#include <rfmel/uci_common/uci_base/EMCON_Base.h>
namespace ams::iface::rfmel
{

	/// @brief Defines EMCON class.
	/// @Required This class provides required RF MEL functionality for
	/// Defining EMCON classes, and must be provided by the implementer
	/// in all RF MEL implementations. See individual members for details.
	class EMCON_Control : public EMCON_Base
	{
	public:
		~EMCON_Control() override = default;
		EMCON_Control(const EMCON_Control &) = delete;
		EMCON_Control(EMCON_Control &&) = delete;
		EMCON_Control &operator=(const EMCON_Control &) = delete;
		EMCON_Control &operator=(EMCON_Control &&) = delete;

		/// @brief Commands a profile of allowed or denied frequencies.
		/// @Required This function passes EMCON class data and must be provided by the implementer for all RF MEL implementations.
		virtual void addRF_Profile(const RF_Profile &) = 0;

		/// @brief Removes a profile of allowed or denied frequencies
		/// @Required This function passes EMCON class data and must be provided by the implementer for all RF MEL implementations.
		virtual void removeRF_Profile(const ams::iface::mel::UCI_ID &profileID) = 0;

	protected:
		EMCON_Control() = default;
	};
} // namespace ams::iface::rfmel
