#pragma once

#include <cstdint>
#include <string>
#include <utility>

namespace ams::iface::rfmel
{
	/// @brief Indicates a Component defined/unique parameter for the Component.
	/// @Required This class provides data definition associated with system settings
	/// and must be included as-is in all RF MEL implementations.
	class ComponentSettingsParameter
	{
	public:
		ComponentSettingsParameter() = default;
		ComponentSettingsParameter(uint32_t num, std::string arg) : parameterNumber{num}, parameterArgument{std::move(arg)}
		{
		}
		~ComponentSettingsParameter() = default;
		ComponentSettingsParameter(const ComponentSettingsParameter&) = default;
		ComponentSettingsParameter(ComponentSettingsParameter&&) = default;
		ComponentSettingsParameter& operator=(const ComponentSettingsParameter&) = default;
		ComponentSettingsParameter& operator=(ComponentSettingsParameter&&) = default;

		[[nodiscard]] uint32_t getParameterNumber() const
		{
			return this->parameterNumber;
		}
		void setParameterNumber(uint32_t newValue)
		{
			this->parameterNumber = newValue;
		}
		[[nodiscard]] const std::string& getParameterArgument() const
		{
			return this->parameterArgument;
		}
		void setParameterArgument(const std::string& newValue)
		{
			this->parameterArgument = newValue;
		}

	private:
		/// @brief Indicates a Component defined/unique parameter for the Component.
		uint32_t parameterNumber{0};
		/// @brief Indicates the commanded parameter argument for the Component.
		std::string parameterArgument;
	};
} // namespace ams::iface::rfmel
