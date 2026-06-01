#pragma once

#include <mel/library/NameValuePair.h>
#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <variant>

namespace ams::iface::rfmel
{
	class StatusMonitor;
	class CalibrationMonitor;
	class BIT_Monitor;
	class EMCON_Monitor;

	/// @brief Provides the interface to an OMS Adapter that isolates the MFA from
	/// the Abstract Service Bus (ASB).
	/// @Required This class provides required RF MEL functionality for providing
	/// an MFA adapter interface, and must be provided by the implementer in all
	/// RF MEL implementations. See individual members for details.
	class UCI_Monitor
	{
	public:
		virtual ~UCI_Monitor() = default;
		UCI_Monitor(const UCI_Monitor &) = delete;
		UCI_Monitor(UCI_Monitor &&) = delete;
		UCI_Monitor &operator=(const UCI_Monitor &) = delete;
		UCI_Monitor &operator=(UCI_Monitor &&) = delete;

		/// @brief Provides status information to a service.
		/// @note If this type of information is not supported by the MFA, the function is expected to return a nullptr.
		/// @Required This function passes MFA adapter data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual std::shared_ptr<StatusMonitor> getStatusMonitor() const = 0;
		/// @brief Provides BIT information to a service.
		/// @note If this type of information is not supported by the MFA, the function is expected to return a nullptr.
		/// @Required This function passes MFA adapter data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual std::shared_ptr<BIT_Monitor> getBITMonitor() const = 0;
		/// @brief Provides calibration information to a service.
		/// @note If this type of information is not supported by the MFA, the function is expected to return a nullptr.
		/// @Required This function passes MFA adapter data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual std::shared_ptr<CalibrationMonitor> getCalibrationMonitor() const = 0;
		/// @brief Provides EMCON information to a service.
		/// @note If this type of information is not supported by the MFA, the function is expected to return a nullptr.
		/// @Required This function passes MFA adapter data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual std::shared_ptr<EMCON_Monitor> getEMCONMonitor() const = 0;

	protected:
		UCI_Monitor() = default;
	};

} // namespace ams::iface::rfmel
