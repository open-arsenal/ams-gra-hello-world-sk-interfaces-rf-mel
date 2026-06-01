#pragma once

#include <rfmel/uci_common/rfprofiletypes/RF_Report.h>
#include <functional>
namespace ams::iface::rfmel
{
	/// @brief Defines EMCON class.
	/// @Required This class provides required RF MEL functionality for
	/// Defining EMCON classes, and must be provided by the implementer
	/// in all RF MEL implementations. See individual members for details.
	class EMCON_Base
	{
	public:
		virtual ~EMCON_Base() = default;
		EMCON_Base(const EMCON_Base &) = delete;
		EMCON_Base(EMCON_Base &&) = delete;
		EMCON_Base &operator=(const EMCON_Base &) = delete;
		EMCON_Base &operator=(EMCON_Base &&) = delete;

		/// Observer Methods:

		/// @brief Indicates the RF usage of a Capability.
		/// @Required This function passes  EMCON class data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual ams::iface::rfmel::RF_Report getRF_Report() const = 0;

		/// @brief Registers an OMS Adapter function to handle RF Report updates.
		/// @Required This function passes  EMCON class data and must be provided by the implementer for all RF MEL implementations.
		virtual void setCallback(std::function<void(const ams::iface::rfmel::RF_Report &)> cb) = 0;

	protected:
		EMCON_Base() = default;
	};
} // namespace ams::iface::rfmel
