#pragma once

#include <mel/library/BIT_Configuration.h>
#include <rfmel/uci_common/uci_base/BIT_Base.h>
#include <functional>
namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Built-in-Test (BIT) and retrieve its BIT status and faults.
	/// @Required This class provides required RF MEL functionality for Built-in-Test (BIT), and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class BIT_Monitor : public BIT_Base
	{
	public:
		~BIT_Monitor() override = default;
		BIT_Monitor(const BIT_Monitor &) = delete;
		BIT_Monitor(BIT_Monitor &&) = delete;
		BIT_Monitor &operator=(const BIT_Monitor &) = delete;
		BIT_Monitor &operator=(BIT_Monitor &&) = delete;

	protected:
		BIT_Monitor() = default;
	};
} // namespace ams::iface::rfmel
