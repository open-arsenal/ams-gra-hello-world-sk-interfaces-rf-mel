#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <cstdint>
#include <functional>
#include <set>

namespace ams::iface::rfmel
{
	/// @brief Class to provide context of RF Activity happening on an MFA
	/// @Required Implementation required for all RF MEL implementations
	class RfActivity
	{
	public:
		/// @brief Indicates the current state of the RF activity
		/// @Required This enumeration provides data definition associated with RF activity
		/// and must be included as-is in all RF MEL implementations
		enum class State
		{
			PENDING,
			EXECUTING,
			COMPLETED
		};

		/// @brief Default constructor for the RfActivity class
		RfActivity() = default;

		/// @brief Set ID of the RF Activity
		void setID(uint64_t id_in)
		{
			this->id = id_in;
		}

		/// @brief Set the state of the RF Activity
		void setState(State state_in)
		{
			this->state = state_in;
		}

		/// @brief Set the start time of the RF Activity
		void setTimeStart(ams::util::math::UTCTime timeStart_in)
		{
			this->timeStart = timeStart_in;
		}

		/// @brief Set the stop time of the RF Activity
		void setTimeStop(ams::util::math::UTCTime timeStop_in)
		{
			this->timeStop = timeStop_in;
		}

		/// @brief Set the priority of the RF Activity
		void setPriority(Priority priority_in)
		{
			this->priority = priority_in;
		}

		/// @brief Set the capability ID of the RF Activity
		void setCapabilityID(ams::iface::mel::UCI_ID capabilityID_in)
		{
			this->capabilityID = capabilityID_in;
		}

		/// @brief Set the activity ID of the RF Activity
		void setActivityID(ams::iface::mel::UCI_ID activityID_in)
		{
			this->activityID = activityID_in;
		}

		/// @brief Set the mode of the RF Activity
		void setMode(ams::iface::rfmel::Mode mode_in)
		{
			this->mode = mode_in;
		}

		/// @brief Set the center frequencies of the RF Activity
		void setCenterFrequencies(const std::set<ams::iface::rfmel::Frequency>& centerFrequencies_in)
		{
			this->centerFrequencies = centerFrequencies_in;
		}

		/// @brief Set the bandwidth of the RF Activity. This bandwidith is applied to each center
		/// frequency contained in the RF Activity
		void setMaxRfBandwidth(ams::iface::rfmel::Frequency maxRfBandwidth_in)
		{
			this->maxRfBandwidth = maxRfBandwidth_in;
		}

		/// @brief Set the duty factor of the RF Activity
		void setDutyfactor(ams::iface::rfmel::DutyFactor dutyFactor_in)
		{
			this->dutyFactor = dutyFactor_in;
		}

		/// @brief Get the ID of the RF Activity
		[[nodiscard]] uint64_t getID() const
		{
			return this->id;
		}

		/// @brief Get the state of the RF Activity
		[[nodiscard]] State getState() const
		{
			return this->state;
		}

		/// @brief Get the start time of the RF Activity
		[[nodiscard]] ams::util::math::UTCTime getTimeStart() const
		{
			return this->timeStart;
		}

		/// @brief Get the stop time of the RF Activity
		[[nodiscard]] ams::util::math::UTCTime getTimeStop() const
		{
			return this->timeStop;
		}

		/// @brief Get the priority of the RF Activity
		[[nodiscard]] Priority getPriority() const
		{
			return this->priority;
		}

		/// @brief Get the associated capability ID of the RF Activity
		[[nodiscard]] ams::iface::mel::UCI_ID getCapabilityID() const
		{
			return this->capabilityID;
		}

		/// @brief Get the associated activity ID of the RF Activity
		[[nodiscard]] ams::iface::mel::UCI_ID getActivityID() const
		{
			return this->activityID;
		}

		/// @brief Get the mode of the RF Activity
		[[nodiscard]] ams::iface::rfmel::Mode getMode() const
		{
			return this->mode;
		}

		/// @brief Get the center frequencies of the RF Activity
		[[nodiscard]] std::set<ams::iface::rfmel::Frequency> getCenterFrequencies() const
		{
			return this->centerFrequencies;
		}

		/// @brief Get the bandwidth of the RF Activity. This bandwidith is applied to each center
		/// frequency contained in the RF Activity
		[[nodiscard]] ams::iface::rfmel::Frequency getMaxRfBandwidth() const
		{
			return this->maxRfBandwidth;
		}

		/// @brief Get the DutyFactor
		[[nodiscard]] ams::iface::rfmel::DutyFactor getDutyFactor() const
		{
			return this->dutyFactor;
		}

	private:
		/// @brief RF Activity ID
		uint64_t id{0};

		/// @brief RF Activity state
		State state{0};

		/// @brief RF Activity start time
		ams::util::math::UTCTime timeStart;

		/// @brief RF Activity stop time
		ams::util::math::UTCTime timeStop;

		/// @brief RF Activity priority
		Priority priority{0};

		/// @brief Capability ID associated with the RF Activity
		ams::iface::mel::UCI_ID capabilityID;

		/// @brief Activity ID associated with the RF Activity
		ams::iface::mel::UCI_ID activityID;

		/// @brief RF Activity mode
		ams::iface::rfmel::Mode mode{0};

		/// @brief RF Activity center frequencies
		std::set<ams::iface::rfmel::Frequency> centerFrequencies;

		/// @brief RF Activity bandwidth
		ams::iface::rfmel::Frequency maxRfBandwidth{0.0};

		/// @brief RF Activity duty factor
		ams::iface::rfmel::DutyFactor dutyFactor{0.0};
	};

	/// @brief RF Activity Callback
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	using RfActivityCallback = std::function<void(RfActivity)>;

	/// @brief RF Activity ID
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	using RfActivityCallbackId = uint32_t;

} // namespace ams::iface::rfmel
