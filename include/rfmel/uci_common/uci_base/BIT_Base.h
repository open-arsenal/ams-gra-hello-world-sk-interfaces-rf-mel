#pragma once

#include <mel/library/BIT_Configuration.h>
#include <mel/library/BIT_Status.h>
#include <functional>
namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Built-in-Test (BIT) and retrieve its BIT status and faults.
	/// @Required This class provides required RF MEL functionality for Built-in-Test (BIT), and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class BIT_Base
	{
	public:
		virtual ~BIT_Base() = default;
		BIT_Base(const BIT_Base &) = delete;
		BIT_Base(BIT_Base &&) = delete;
		BIT_Base &operator=(const BIT_Base &) = delete;
		BIT_Base &operator=(BIT_Base &&) = delete;

		/// Observer Methods:

		/// @brief Indicates the BIT_Monitor messaging interfaces and specific tests supported by an MFA.
		/// @Required This function passes  BIT_Monitor data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual ams::iface::mel::BIT_Configuration getConfiguration() const = 0;

		/// @brief Registers a function to handle BIT_Monitor Configuration updates.
		/// @Required This function passes  BIT_Monitor data and must be provided by the implementer for all RF MEL implementations.
		virtual void setCallback(std::function<void(const ams::iface::mel::BIT_Configuration &)> cb) = 0;

		/// @brief Indicates the current status and results of the BIT_Monitor along with Faults.
		/// @Required This function passes  BIT_Monitor data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual ams::iface::mel::BIT_Status getBIT_Status() const = 0;

		/// @brief Registers a function to handle BIT_Monitor Status updates.
		/// @Required This function passes  BIT_Monitor data and must be provided by the implementer for all RF MEL implementations.
		virtual void setCallback(std::function<void(const ams::iface::mel::BIT_Status &)> cb) = 0;

	protected:
		BIT_Base() = default;
	};
} // namespace ams::iface::rfmel
