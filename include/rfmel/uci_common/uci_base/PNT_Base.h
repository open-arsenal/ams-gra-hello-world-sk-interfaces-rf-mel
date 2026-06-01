#pragma once

#include <mel/library/NavigationReport.h>

namespace ams::iface::rfmel
{
	/// @brief Defines API for reporting of Precision Navigation and Timing (PNT) data
	/// @Required This class provides required RF MEL functionality for
	/// handelling platform positional data, and must be provided by the
	/// implementer in all RF MEL implementations. See individual
	/// members for details.
	class PNT_Base
	{
	public:
		virtual ~PNT_Base() = default;
		PNT_Base(const PNT_Base &) = delete;
		PNT_Base(PNT_Base &&) = delete;
		PNT_Base &operator=(const PNT_Base &) = delete;
		PNT_Base &operator=(PNT_Base &&) = delete;

		/// @brief Indicates the location, speed, and direction of the ownship platform.
		/// Designed to provide positional information at a much higher frequency than PositionReport.
		/// @Required This function passes  platform positional data and must be provided by the implementer for all RF MEL implementations.
		virtual void reportDetailedPosition(const ams::iface::mel::NavigationReport &) = 0;

	protected:
		PNT_Base() = default;
	};
} // namespace ams::iface::rfmel
