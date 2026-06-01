#pragma once

#include <rfmel/uci_common/ComponentSettings.h>
#include <rfmel/uci_common/subsystemtypes/SubsystemSettings.h>

namespace ams::iface::rfmel
{
	/// @brief API to control the operating mode of various Subsystems and
	/// set the parameters of a given Component within a Subsystem.
	/// @Required This class provides required RF MEL functionality for
	/// controling operating modes and must be provided by the implementer
	/// in all RF MEL implementations. See individual members for details.
	class SettingsControl
	{
	public:
		virtual ~SettingsControl() = default;
		SettingsControl(const SettingsControl &) = delete;
		SettingsControl(SettingsControl &&) = delete;
		SettingsControl &operator=(const SettingsControl &) = delete;
		SettingsControl &operator=(SettingsControl &&) = delete;

		/// @brief Commands various Subsystem settings to be enabled, disabled, or reset.
		/// @return true if command was accepted, false otherwise.
		/// @Required This function passes  operating mode data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual bool commandSettings(const SubsystemSettings &settings) = 0;

		/// @brief Commands settings for a specific Component within a Subsystem.
		/// @return true if command was accepted, false otherwise.
		/// @Required This function passes  operating mode data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual bool commandComponentSettings(const ComponentSettings &settings) = 0;

	protected:
		SettingsControl() = default;
	};
} // namespace ams::iface::rfmel
