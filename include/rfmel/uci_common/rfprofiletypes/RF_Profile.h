#pragma once

#include <mel/library/UCI_ID.h>
#include <rfmel/uci_common/rfprofiletypes/RF_ProfileBand.h>
#include <vector>

namespace ams::iface::rfmel
{

	/// @brief TBD
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class RF_Profile
	{
	public:
		RF_Profile() = default;
		RF_Profile(ams::iface::mel::UCI_ID& id, std::vector<RF_ProfileBand>& b) : profileID{id}, bands{b}
		{
		}
		~RF_Profile() = default;
		RF_Profile(const RF_Profile&) = default;
		RF_Profile(RF_Profile&&) = default;
		RF_Profile& operator=(const RF_Profile&) = default;
		RF_Profile& operator=(RF_Profile&&) = default;

		[[nodiscard]] const ams::iface::mel::UCI_ID& getProfileID() const
		{
			return this->profileID;
		}
		void setProfileID(const ams::iface::mel::UCI_ID& newValue)
		{
			this->profileID = newValue;
		}
		[[nodiscard]] const std::vector<RF_ProfileBand>& getBands() const
		{
			return this->bands;
		}
		// replace the existing vector with a new vector
		void setBands(const std::vector<RF_ProfileBand>& newValue)
		{
			this->bands = newValue;
		}
		// add a new element to the vector
		void addBand(const RF_ProfileBand& band)
		{
			this->bands.push_back(band);
		}

	private:
		ams::iface::mel::UCI_ID profileID;
		std::vector<RF_ProfileBand> bands;
	};
} // namespace ams::iface::rfmel
