#pragma once

#include <mel/library/UCI_ID.h>
#include <rfmel/uci_common/TimedZone.h>

namespace ams::iface::rfmel
{
	/// @brief RF_Profile
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class RF_ProfileZone
	{
	public:
		RF_ProfileZone() = default;
		RF_ProfileZone(ams::iface::mel::UCI_ID& id, TimedZone& zone) : profileID{id}, timedZone{zone}
		{
		}
		~RF_ProfileZone() = default;
		RF_ProfileZone(const RF_ProfileZone&) = default;
		RF_ProfileZone(RF_ProfileZone&&) = default;
		RF_ProfileZone& operator=(const RF_ProfileZone&) = default;
		RF_ProfileZone& operator=(RF_ProfileZone&&) = default;

		[[nodiscard]] const ams::iface::mel::UCI_ID& getProfileID() const
		{
			return this->profileID;
		}
		void setProfileID(const ams::iface::mel::UCI_ID& newValue)
		{
			this->profileID = newValue;
		}
		[[nodiscard]] TimedZone getTimedZone() const
		{
			return this->timedZone;
		}
		void setTimedZone(const TimedZone& newValue)
		{
			this->timedZone = newValue;
		}

	private:
		/// @brief Refers to a previously defined RF_Profile object
		ams::iface::mel::UCI_ID profileID;
		/// @brief Indicates the geopspatial zone and optionally time/date span(s) when the profile is active.
		TimedZone timedZone;
	};
} // namespace ams::iface::rfmel
