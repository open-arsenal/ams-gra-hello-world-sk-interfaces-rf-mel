#pragma once

#include <rfmel/uci_common/uci_base/StatusBase.h>

namespace ams::iface::rfmel
{
	/// @brief API to command the MFA into different Subsystem States and retrieve its status.
	/// @note there is no SubsystemID in this API; the OMS Adapter is responsible for providing
	/// all Service/Subsystem IDs.
	/// @Required This class provides required RF MEL functionality for commanding the MFA and
	/// the selected VA instance, and must be provided by the implementer in all RF MEL
	/// implementations. See individual members for details.
	class StatusMonitor : public StatusBase
	{
	public:
		~StatusMonitor() override = default;
		StatusMonitor(const StatusMonitor &) = delete;
		StatusMonitor(StatusMonitor &&) = delete;
		StatusMonitor &operator=(const StatusMonitor &) = delete;
		StatusMonitor &operator=(StatusMonitor &&) = delete;

	protected:
		StatusMonitor() = default;
	};
} // namespace ams::iface::rfmel
