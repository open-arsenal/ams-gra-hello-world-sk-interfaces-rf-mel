#pragma once

#include <rfmel/uci_common/uci_base/CalibrationBase.h>
namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Calibration and retrieve its status and results.
	/// @Required This class provides required RF MEL functionality for MFA Calibration, and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class CalibrationControl : public CalibrationBase
	{
	public:
		~CalibrationControl() override = default;
		CalibrationControl(const CalibrationControl &) = delete;
		CalibrationControl(CalibrationControl &&) = delete;
		CalibrationControl &operator=(const CalibrationControl &) = delete;
		CalibrationControl &operator=(CalibrationControl &&) = delete;

		/// @brief Commands Calibration or Calibration-related functions.
		/// @return true if command was accepted, false otherwise.
		/// @Required This function passes  MFA Calibration data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual bool commandCalibration() = 0;

	protected:
		CalibrationControl() = default;
	};
} // namespace ams::iface::rfmel
