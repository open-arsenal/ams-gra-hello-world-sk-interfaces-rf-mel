#pragma once

#include <rfmel/rfmeltypes/RFMELStatusEnums.h>
#include <cstdint>
#include <optional>

namespace ams::iface::rfmel
{

	/// @brief Commands various subsystem settings to be enabled, disabled,
	/// or reset, including data recording.
	/// @Required This class provides data definition associated with system settings
	/// and must be included as-is in all RF MEL implementations.
	class SubsystemSettings
	{
	public:
		SubsystemSettings() = default;
		SubsystemSettings(SubsystemSetting subs, uint32_t num, CapabilityStateCommand state)
			: subsystemSetting{subs}, parameterNumber{num}, commandedState{state}
		{
		}
		~SubsystemSettings() = default;
		SubsystemSettings(const SubsystemSettings&) = default;
		SubsystemSettings(SubsystemSettings&&) = default;
		SubsystemSettings& operator=(const SubsystemSettings&) = default;
		SubsystemSettings& operator=(SubsystemSettings&&) = default;

		[[nodiscard]] const SubsystemSetting& getSubsystemSetting() const
		{
			return this->subsystemSetting;
		}
		void setSubsystemSetting(SubsystemSetting newValue)
		{
			this->subsystemSetting = newValue;
		}
		[[nodiscard]] std::optional<uint32_t> getParameterNumber() const
		{
			return this->parameterNumber;
		}
		void setParameterNumber(std::optional<uint32_t> newValue)
		{
			this->parameterNumber = newValue;
		}
		[[nodiscard]] const CapabilityStateCommand& getCommandedState() const
		{
			return this->commandedState;
		}
		void setCommandedState(CapabilityStateCommand newValue)
		{
			this->commandedState = newValue;
		}

	private:
		/// @brief Indicates the Subsystem setting which the command is manipulating.
		SubsystemSetting subsystemSetting{0};
		/// @brief Indicates the Subsystem setting which the command is manipulating.
		std::optional<uint32_t> parameterNumber;
		/// @brief Indicates the commanded state for the sibling SubsystemSetting.
		CapabilityStateCommand commandedState{0};
	};
} // namespace ams::iface::rfmel
