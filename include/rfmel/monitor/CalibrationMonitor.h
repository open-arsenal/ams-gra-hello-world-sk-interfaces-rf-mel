#pragma once

#include <mel/library/CalibrationStatus.h>
#include <mel/library/SubsystemCalibration.h>
#include <rfmel/uci_common/uci_base/CalibrationBase.h>
#include <functional>

namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Calibration and retrieve its status and results.
	/// @Required This class provides required RF MEL functionality for MFA Calibration, and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class CalibrationMonitor : public CalibrationBase
	{
	public:
		~CalibrationMonitor() override = default;
		CalibrationMonitor(const CalibrationMonitor &) = delete;
		CalibrationMonitor(CalibrationMonitor &&) = delete;
		CalibrationMonitor &operator=(const CalibrationMonitor &) = delete;
		CalibrationMonitor &operator=(CalibrationMonitor &&) = delete;

	protected:
		CalibrationMonitor() = default;
	};
} // namespace ams::iface::rfmel
