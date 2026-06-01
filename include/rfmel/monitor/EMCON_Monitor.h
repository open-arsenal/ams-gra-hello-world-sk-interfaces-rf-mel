#pragma once

#include <rfmel/uci_common/rfprofiletypes/RF_Report.h>
#include <rfmel/uci_common/uci_base/EMCON_Base.h>
#include <functional>
namespace ams::iface::rfmel
{
	/// @brief Defines EMCON class.
	/// @Required This class provides required RF MEL functionality for
	/// Defining EMCON classes, and must be provided by the implementer
	/// in all RF MEL implementations. See individual members for details.
	class EMCON_Monitor : public EMCON_Base
	{
	public:
		~EMCON_Monitor() override = default;
		EMCON_Monitor(const EMCON_Monitor &) = delete;
		EMCON_Monitor(EMCON_Monitor &&) = delete;
		EMCON_Monitor &operator=(const EMCON_Monitor &) = delete;
		EMCON_Monitor &operator=(EMCON_Monitor &&) = delete;

	protected:
		EMCON_Monitor() = default;
	};
} // namespace ams::iface::rfmel
