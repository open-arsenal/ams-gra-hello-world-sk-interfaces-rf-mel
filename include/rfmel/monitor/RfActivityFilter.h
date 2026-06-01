#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <optional>
#include <set>

namespace ams::iface::rfmel
{
	/// @brief Class to filter RF Activities being returned from an MFA
	/// @Required Implementation required for all RF MEL implementations
	class RfActivityFilter
	{
	public:
		/// @brief Default constructor for the RfActivity class
		RfActivityFilter() = default;

		/// @brief Set the center frequencices of the RF Acivity filter
		void setFrequencies(const std::set<ams::iface::rfmel::FrequencyRange>& frequencies_in)
		{
			this->frequencies = frequencies_in;
		}

		/// @brief Set the mode of the RF Acivity filter
		void setMode(ams::iface::rfmel::Mode mode_in)
		{
			this->mode = mode_in;
		}

		/// @brief Get the center frequencices of the RF Acivity filter
		std::optional<std::set<ams::iface::rfmel::FrequencyRange>> getFrequencies()
		{
			if(this->frequencies.has_value())
			{
				return this->frequencies.value();
			}
			return std::nullopt;
		}

		/// @brief Get the mode of the RF Acivity filter
		std::optional<ams::iface::rfmel::Mode> getMode()
		{
			if(this->mode.has_value())
			{
				return this->mode.value();
			}
			return std::nullopt;
		}

	private:
		/// @brief RF Activity Filter center frequencies
		std::optional<std::set<ams::iface::rfmel::FrequencyRange>> frequencies; // filter when frequency is maxFrequency > frequency > minFrequency

		/// @brief RF Activity Filter mode
		std::optional<ams::iface::rfmel::Mode> mode;
	};

} // namespace ams::iface::rfmel
