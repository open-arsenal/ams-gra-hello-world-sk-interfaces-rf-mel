#pragma once

#include <mel/library/MFA_Component.h>
#include <mel/library/UCI_ID.h>
#include <rfmel/rfmeltypes/RFMELStatusEnums.h>
#include <rfmel/uci_common/ComponentSettingsParameter.h>
#include <vector>

namespace ams::iface::rfmel
{

	/// @brief Describes a command that changes the component setting.
	/// @Required This class provides data definition associated with system settings
	/// and must be included as-is in all RF MEL implementations.
	class ComponentSettings
	{
	public:
		ComponentSettings() = default;
		ComponentSettings(ams::iface::mel::UCI_ID& id, ComponentSetting set, std::vector<ComponentSettingsParameter>& param,
						  ams::iface::mel::ComponentState state)
			: componentID{id}, componentSetting{set}, parameters{param}, commandedState{state}
		{
		}
		~ComponentSettings() = default;
		ComponentSettings(const ComponentSettings&) = default;
		ComponentSettings(ComponentSettings&&) = default;
		ComponentSettings& operator=(const ComponentSettings&) = default;
		ComponentSettings& operator=(ComponentSettings&&) = default;

		[[nodiscard]] const ams::iface::mel::UCI_ID& getComponentID() const
		{
			return this->componentID;
		}
		void setComponentID(const ams::iface::mel::UCI_ID& newValue)
		{
			this->componentID = newValue;
		}
		[[nodiscard]] const ComponentSetting& getComponentSetting() const
		{
			return this->componentSetting;
		}
		void setComponentSetting(ComponentSetting newValue)
		{
			this->componentSetting = newValue;
		}
		[[nodiscard]] const std::vector<ComponentSettingsParameter>& getParameters() const
		{
			return this->parameters;
		}
		// replace the existing vector with a new vector
		void setParameters(const std::vector<ComponentSettingsParameter>& newValue)
		{
			this->parameters = newValue;
		}
		// add a new element to the vector
		void addParameter(const ComponentSettingsParameter& param)
		{
			this->parameters.push_back(param);
		}
		[[nodiscard]] const ams::iface::mel::ComponentState& getCommandedState() const
		{
			return this->commandedState;
		}
		void setCommandedState(ams::iface::mel::ComponentState newValue)
		{
			this->commandedState = newValue;
		}

	private:
		/// @brief Indicates the unique ID of the component the command is addressed to.
		ams::iface::mel::UCI_ID componentID;
		/// @brief Indicates the component setting which the command is manipulating.
		ComponentSetting componentSetting{ComponentSetting::NotSet};
		/// @brief List of component-defined parameters to be set with this command.
		/// Applicable when sibling ComponentSetting is "Parameter".
		std::vector<ComponentSettingsParameter> parameters;
		/// @brief Indicates the commanded state for the sibling ComponentSetting.
		ams::iface::mel::ComponentState commandedState{0};
	};
} // namespace ams::iface::rfmel
