#pragma once

#include <rfmel/monitor/RfActivity.h>
#include <rfmel/monitor/RfActivityFilter.h>
#include <rfmel/monitor/UCI_Monitor.h>
#include <rfmel/rfmeltypes/RFMEL.h>
#include <rfmel/uci_common/subsystemtypes/SubsystemConfiguration.h>
#include <memory>
#include <optional>
#include <set>
#include <string>

namespace ams::iface::rfmel
{
	/// @brief Provides access to the status monitoring functionality of the MFA.
	/// @Required This class must be provided in all RF MEL implementations. See individual class members for details.
	class MonitorMEL : public RFMEL
	{
	public:
		~MonitorMEL() override = default;

		/// @brief Returns a const UCI interface to allow querying of
		/// subsystem state, etc. from the MFA.
		/// @Required This function passes querying data and must be provided by the
		/// implementer for all RF MEL implementations.
		[[nodiscard]] virtual std::shared_ptr<ams::iface::rfmel::UCI_Monitor> getUCI() const = 0;

		/// @brief Allows Skills to request the MFA SubsystemConfiguration.
		/// Note that the current RF MFA Simulator implementation doesn't populate SubsystemID and About messages.
		/// @Required This function supports passing MFA Subsystem Configuration data and must be provided by the
		/// implementer for all RF MEL implementations.
		[[nodiscard]] virtual ams::iface::mel::RequestFor<SubsystemConfiguration> requestSubsystemConfiguration() = 0;

		/// @brief Register callback to receive RF Activity objects
		/// If a filter is not provided to the callback registration function, aLL RF Activity will be dispatched to the callback
		/// The return is an ID that can be used to remove the callback at a later point in time
		/// @Required This function must be provided by the implementer for all RF MEL implementations.
		virtual RfActivityCallbackId addRfActivityCallback(RfActivityCallback cb, std::optional<RfActivityFilter> f = std::nullopt) = 0;

		/// @brief Unregister callback to receive RF Activity objects
		/// Function to remove already registered RF Activity callbacks. If no ids are provided, all callbacks are removed.
		/// @Required This function must be provided by the implementer for all RF MEL implementations.
		virtual void removeRfActivityCallback(std::optional<std::set<RfActivityCallbackId>> id = std::nullopt) = 0;

		/// @brief Creates an instance of the RF MEL.
		static std::shared_ptr<ams::iface::rfmel::MonitorMEL> create(const std::string& melConfiguration);

	protected:
		MonitorMEL() = default;
		MonitorMEL(const MonitorMEL&) = default;
		MonitorMEL(MonitorMEL&&) = default;
		MonitorMEL& operator=(const MonitorMEL&) = default;
		MonitorMEL& operator=(MonitorMEL&&) = default;
	};
} // namespace ams::iface::rfmel
