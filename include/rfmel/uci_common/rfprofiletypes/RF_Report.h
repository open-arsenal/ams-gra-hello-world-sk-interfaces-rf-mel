#pragma once

#include <rfmel/rfmeltypes/RFMELStatusEnums.h>
#include <rfmel/uci_common/rfprofiletypes/RF_Operation.h>
#include <rfmel/uci_common/rfprofiletypes/RF_ProfileZone.h>
#include <vector>

namespace ams::iface::rfmel
{

	/// @brief Indicates information about the past, current and/or future RF usage of a Capability.
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class RF_Report
	{
	public:
		RF_Report() = default;
		RF_Report(const MessageState& state, std::vector<RF_Operation>& oper, std::vector<RF_ProfileZone>& act)
			: rfReportState{state}, rfOperation{oper}, activeProfiles{act}
		{
		}
		~RF_Report() = default;
		RF_Report(const RF_Report&) = default;
		RF_Report(RF_Report&&) = default;
		RF_Report& operator=(const RF_Report&) = default;
		RF_Report& operator=(RF_Report&&) = default;

		[[nodiscard]] const MessageState& getRFReportState() const
		{
			return this->rfReportState;
		}
		void setRFReportState(MessageState newValue)
		{
			this->rfReportState = newValue;
		}
		[[nodiscard]] const std::vector<RF_Operation>& getRFOperation() const
		{
			return this->rfOperation;
		}
		// replace the existing vector with a new vector
		void setRFOperation(const std::vector<RF_Operation>& newValue)
		{
			this->rfOperation = newValue;
		}
		// add a new element to the vector
		void addRFOperation(const RF_Operation& oper)
		{
			this->rfOperation.push_back(oper);
		}
		[[nodiscard]] const std::vector<RF_ProfileZone>& getActiveProfiles() const
		{
			return this->activeProfiles;
		}
		// replace the existing vector with a new vector
		void setActiveProfiles(const std::vector<RF_ProfileZone>& newValue)
		{
			this->activeProfiles = newValue;
		}
		// add a new element to the vector
		void addActiveProfile(const RF_ProfileZone& profile)
		{
			this->activeProfiles.push_back(profile);
		}

	private:
		/// @brief Identifies whether the report is new, updated, or removed.
		MessageState rfReportState{MessageState::NotSet};
		/// @brief For each waveform used, an RF_Operation block
		std::vector<RF_Operation> rfOperation;
		/// @brief Indicates an RF_Profile that is currently active due to RF_Control message.
		std::vector<RF_ProfileZone> activeProfiles;
	};
} // namespace ams::iface::rfmel
