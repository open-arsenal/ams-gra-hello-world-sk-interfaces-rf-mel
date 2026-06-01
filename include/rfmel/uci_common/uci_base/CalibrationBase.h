#pragma once

#include <mel/library/CalibrationStatus.h>
#include <mel/library/SubsystemCalibration.h>
#include <functional>

namespace ams::iface::rfmel
{
	/// @brief API to command the MFA Calibration and retrieve its status and results.
	/// @Required This class provides required RF MEL functionality for MFA Calibration, and
	/// must be provided by the implementer in all RF MEL implementations. See individual members
	/// for details.
	class CalibrationBase
	{
	public:
		virtual ~CalibrationBase() = default;
		CalibrationBase(const CalibrationBase &) = delete;
		CalibrationBase(CalibrationBase &&) = delete;
		CalibrationBase &operator=(const CalibrationBase &) = delete;
		CalibrationBase &operator=(CalibrationBase &&) = delete;

		/// Observer Methods:

		/// @brief Indicates the Calibration messaging interfaces and specific tests supported by an MFA.
		/// @Required This function passes  MFA Calibration data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual CalibrationConfiguration getCalibrationConfiguration() const = 0;

		/// @brief Registers an OMS Adapter function to handle Calibration Configuration updates.
		/// @Required This function passes  MFA Calibration data and must be provided by the implementer for all RF MEL implementations.
		virtual void setCallback(std::function<void(const CalibrationConfiguration &)> cb) = 0;

		/// @brief Indicates the current status and results of Calibration.
		/// @Required This function passes  MFA Calibration data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual CalibrationStatus getCalibrationStatus() const = 0;

		/// @brief Registers an OMS Adapter function to handle Calibration Status updates.
		/// @Required This function passes  MFA Calibration data and must be provided by the implementer for all RF MEL implementations.
		virtual void setCallback(std::function<void(const CalibrationStatus &)> cb) = 0;

	protected:
		CalibrationBase() = default;
	};
} // namespace ams::iface::rfmel
