#pragma once

#include <mel/library/UCI_ID.h>
#include <rfmel/uci_common/TimedZone.h>
#include <optional>
#include <vector>

namespace ams::iface::rfmel
{
	/// @brief RF Operation.
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class RF_Operation
	{
	public:
		RF_Operation() = default;
		RF_Operation(ams::iface::mel::UCI_ID& id, std::vector<ams::iface::mel::UCI_ID>& act, bool r, bool t, const FrequencyRange& freq, TimeSpan& ts)
			: capabilityID{id}, activityIDs{act}, receive{r}, transmit{t}, frequency{freq}, time{ts}
		{
		}
		~RF_Operation() = default;
		RF_Operation(const RF_Operation&) = default;
		RF_Operation(RF_Operation&&) = default;
		RF_Operation& operator=(const RF_Operation&) = default;
		RF_Operation& operator=(RF_Operation&&) = default;

		[[nodiscard]] const ams::iface::mel::UCI_ID& getCapabilityID() const
		{
			return this->capabilityID;
		}
		void setCapabilityID(const ams::iface::mel::UCI_ID& newValue)
		{
			this->capabilityID = newValue;
		}
		[[nodiscard]] const std::vector<ams::iface::mel::UCI_ID>& getActivityIDs() const
		{
			return this->activityIDs;
		}
		/// @brief Replaces the existing vector with a new vector.
		void setActivityIDs(const std::vector<ams::iface::mel::UCI_ID>& newValue)
		{
			this->activityIDs = newValue;
		}
		/// @brief Adds a new element to the vector.
		void addActivityID(const ams::iface::mel::UCI_ID& id)
		{
			this->activityIDs.push_back(id);
		}
		[[nodiscard]] bool getReceive() const
		{
			return this->receive;
		}
		void setReceive(bool newValue)
		{
			this->receive = newValue;
		}
		[[nodiscard]] bool getTransmit() const
		{
			return this->transmit;
		}
		void setTransmit(bool newValue)
		{
			this->transmit = newValue;
		}
		[[nodiscard]] std::optional<FrequencyRange> getFrequency() const
		{
			return this->frequency;
		}
		void setFrequency(std::optional<FrequencyRange> newValue)
		{
			this->frequency = newValue;
		}
		[[nodiscard]] const TimeSpan& getTime() const
		{
			return this->time;
		}
		void setTime(TimeSpan newValue)
		{
			this->time = newValue;
		}

	private:
		ams::iface::mel::UCI_ID capabilityID;
		std::vector<ams::iface::mel::UCI_ID> activityIDs;
		bool receive{false};
		bool transmit{false};
		std::optional<FrequencyRange> frequency;
		TimeSpan time;
	};
} // namespace ams::iface::rfmel
