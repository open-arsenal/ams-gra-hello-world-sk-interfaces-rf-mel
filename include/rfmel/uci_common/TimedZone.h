#pragma once

#include <rfmel/uci_common/Polygon.h>
#include <chrono>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

namespace ams::iface::rfmel
{
	/// @brief Specifies a period of time. The format is (min,max).
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	using TimeSpan = std::pair<std::chrono::system_clock::time_point, std::chrono::system_clock::time_point>;

	/// @brief TBD
	/// @Required This class provides data definition associated with UCI and must be included as-is in all RF MEL implementations.
	class TimedZone
	{
	public:
		TimedZone() = default;
		TimedZone(std::variant<Polygon>& cat, double min, double max, std::vector<TimeSpan>& sch)
			: category{cat}, minAltitude{min}, maxAltitude{max}, schedule{sch}
		{
		}
		~TimedZone() = default;
		TimedZone(const TimedZone&) = default;
		TimedZone(TimedZone&&) = default;
		TimedZone& operator=(const TimedZone&) = default;
		TimedZone& operator=(TimedZone&&) = default;

		[[nodiscard]] const std::variant<Polygon>& getCategory() const
		{
			return this->category;
		}
		void setCategory(const std::variant<Polygon>& newValue)
		{
			this->category = newValue;
		}
		[[nodiscard]] std::optional<double> getMinAltitude() const
		{
			return this->minAltitude;
		}
		void setMinAltitude(std::optional<double> newValue)
		{
			this->minAltitude = newValue;
		}
		[[nodiscard]] std::optional<double> getMaxAltitude() const
		{
			return this->maxAltitude;
		}
		void setMaxAltitude(std::optional<double> newValue)
		{
			this->maxAltitude = newValue;
		}
		[[nodiscard]] const std::vector<TimeSpan>& getSchedule() const
		{
			return this->schedule;
		}
		// replace the existing vector with a new vector
		void setSchedule(const std::vector<TimeSpan>& newValue)
		{
			this->schedule = newValue;
		}
		// add a new element to the vector
		void addSchedule(const TimeSpan& ts)
		{
			this->schedule.push_back(ts);
		}

	private:
		std::variant<Polygon> category; // This will evolve to include other types over time
		std::optional<double> minAltitude;
		std::optional<double> maxAltitude;
		std::vector<TimeSpan> schedule;
	};
} // namespace ams::iface::rfmel
