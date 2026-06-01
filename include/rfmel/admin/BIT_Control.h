#pragma once

#include <rfmel/admin/BIT_Command.h>
#include <rfmel/uci_common/uci_base/BIT_Base.h>

namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Built-in-Test (BIT) and retrieve its BIT status and faults.
	/// @Required This class provides required RF MEL functionality for Built-in-Test (BIT), and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class BIT_Control : public BIT_Base
	{
	public:
		~BIT_Control() override = default;
		BIT_Control(const BIT_Control &) = delete;
		BIT_Control(BIT_Control &&) = delete;
		BIT_Control &operator=(const BIT_Control &) = delete;
		BIT_Control &operator=(BIT_Control &&) = delete;

		/// @brief Commands BIT_Control or BIT_Control-related functions.
		/// @return true if command was accepted, false otherwise.
		/// @Required This function passes  BIT_Control data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual bool commandBIT(const ams::iface::rfmel::BIT_Command &) = 0;

	protected:
		BIT_Control() = default;
	};
} // namespace ams::iface::rfmel
