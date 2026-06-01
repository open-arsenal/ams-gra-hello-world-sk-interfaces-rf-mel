#pragma once

#include <mel/library/CommonMEL.h>
#include <mel/library/NameValuePair.h>
#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <chrono>
#include <optional>
#include <variant>

namespace ams::iface::rfmel
{
	/// @brief TBD
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class RF_ProfileBand
	{
	public:
		RF_ProfileBand() = default;
		RF_ProfileBand(FrequencyRange& freq, bool r, bool t, double max, double duty)
			: frequency{freq}, receiveAllowed{r}, transmitAllowed{t}, maximumTransmitPower{max}, dutyCycle{duty}
		{
		}
		~RF_ProfileBand() = default;
		RF_ProfileBand(const RF_ProfileBand&) = default;
		RF_ProfileBand(RF_ProfileBand&&) = default;
		RF_ProfileBand& operator=(const RF_ProfileBand&) = default;
		RF_ProfileBand& operator=(RF_ProfileBand&&) = default;

		[[nodiscard]] const FrequencyRange& getFrequency() const
		{
			return this->frequency;
		}
		void setFrequency(FrequencyRange newValue)
		{
			this->frequency = newValue;
		}
		[[nodiscard]] bool getReceiveAllowed() const
		{
			return this->receiveAllowed;
		}
		void setReceiveAllowed(bool newValue)
		{
			this->receiveAllowed = newValue;
		}
		[[nodiscard]] bool getTransmitAllowed() const
		{
			return this->transmitAllowed;
		}
		void setTransmitAllowed(bool newValue)
		{
			this->transmitAllowed = newValue;
		}
		[[nodiscard]] std::optional<double> getMaximumTransmitPower() const
		{
			return this->maximumTransmitPower;
		}
		void setMaximumTransmitPower(std::optional<double> newValue)
		{
			this->maximumTransmitPower = newValue;
		}
		[[nodiscard]] std::optional<double> getDutyCycle() const
		{
			return this->dutyCycle;
		}
		void setDutyCycle(std::optional<double> newValue)
		{
			this->dutyCycle = newValue;
		}

	private:
		FrequencyRange frequency;
		bool receiveAllowed{false};
		bool transmitAllowed{false};
		std::optional<double> maximumTransmitPower;
		std::optional<double> dutyCycle;
	};
} // namespace ams::iface::rfmel
