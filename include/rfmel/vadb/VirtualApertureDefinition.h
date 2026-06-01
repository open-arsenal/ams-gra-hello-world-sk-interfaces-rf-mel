#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>

#include <math/geometry/Geometry.h>
#include <math/units/UTCTime.h>
#include <rfmel/vadb/VirtualApertureInstanceDescriptor.h>

#include <map>
#include <set>
#include <cstdint>

namespace ams::iface::rfmel::vadb
{
	/// @brief Defines a Virtual Aperture.
	/// @Required Implementation required for all RF MEL implementations. See individual class members for additional details.
	class VirtualApertureDefinition
	{
	public:
		virtual ~VirtualApertureDefinition() = default;

		VirtualApertureDefinition(const VirtualApertureDefinition&) = delete;
		VirtualApertureDefinition(VirtualApertureDefinition&&) = delete;
		VirtualApertureDefinition& operator=(const VirtualApertureDefinition&) = delete;
		VirtualApertureDefinition& operator=(VirtualApertureDefinition&&) = delete;

		/// @brief Returns the maximum RF bandwidth supported for the given number of beams.
		/// Beams must be in the range of 1 to getMaxNumBeams().
		/// @Required This function Returns RF bandwidth data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual double getMaxInstantaneousRFBandwidth(size_t nBeams) const = 0;

		/// @brief Returns the maximum output channel bandwidth supported for the given number of beams.
		/// Beams must be in the range of 1 to getMaxNumBeams().
		/// @Required This function Returns output channel bandwidth data and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual double getMaxInstantaneousChannelBandwidth(size_t nBeams) const = 0;

		/// @brief Returns the maximum number of beams that can be formed
		/// regardless of bandwidth.
		/// @Required This function Returns maximum allowable beams formed and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual size_t getMaxNumBeams() const = 0;

		/// @brief Returns the maximum number of beams that can be formed for the
		/// requested RF bandwidth.
		/// @Required This function Returns maximum allowable RF beams formed and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual size_t getMaxNumBeams(double bandwidth) const = 0;

		/// @brief Returns the combined maximum number of beams and bandwidth that can
		/// be formed, expressed as the product of beams with bandwith.
		/// @Required This function Returns the combined maximum allowable RF beams formed and must be provided by the implementer for all RF MEL
		/// implementations.
		[[nodiscard]] virtual double getMaxBeamBandwidthProduct() const = 0;

		/// @brief Returns the Maximum Sampling Frequency available.
		/// @Required This function Returns the Maximum Sampling Frequency and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual double getMaxSampleFrequency() const = 0;

		/// @brief Returns the Minimum Sampling Frequency available.
		/// @Required This function Returns the Minimum Sampling Frequency and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual double getMinSampleFrequency() const = 0;

		/// @brief Returns the duration required for the MFA to process a single vector of
		/// JobIntervals when flush or finalize is called. The time includes front end
		/// software compute processing, safety checking, and transferring, distributing,
		/// and loading controls in the MFA hardware.
		/// @Required This function Returns the MFA process duration required and must be provided by the implementer for all RF MEL implementations.
		[[nodiscard]] virtual ams::util::math::Femtoseconds getJobIntervalSetupTime() const = 0;

		/// @brief Returns the Minimum allowable receive event duration.
		/// @RequiredIfReceive This function Returns the Minimum allowable receive event duration and must be provided by the implementer for all RF
		/// MEL implementations, if the associated  MFA supports receive.
		[[nodiscard]] virtual ams::util::math::Femtoseconds getMinRxEventDuration() const = 0;

		/// @brief Returns the Maximum allowable receive event duration.
		/// @RequiredIfReceive This function returns the Maximum allowable receive event duration and must be provided by the implementer for all RF
		/// MEL implementations, if the associated MFA supports receive.
		[[nodiscard]] virtual ams::util::math::Femtoseconds getMaxRxEventDuration() const = 0;

		/// @brief Returns the DCM mapping from the IMU reference frame to the references frame
		/// of the indicated array face.
		/// @Required This function returns the DCM mapping from the IMU reference frame and must be provided by the implementer for all RF MEL
		/// implementations, if the associated  MFA supports receive.
		[[nodiscard]] virtual Matrix3d getImuToFaceDcm(size_t imuIndex, size_t faceIndex) const = 0;

		/// @brief Returns the offset vector from the platform origin to the IMU mount point.
		/// @Required This function returns the offset vector and must be provided by the implementer.
		[[nodiscard]] virtual Vector3d getImuMountingPoint(size_t imuIndex) const = 0;

		/// @brief Returns the number of possible instances that might be selected by the scheduler.
		/// For large MFAs, this number can be thousands.
		/// @Required This function returns scheduler data and must be provided by the implementer.
		[[nodiscard]] virtual size_t getNumInstances() const = 0;

		/// @brief Returns a description of the selected Instance of the Virtual Aperture.
		/// @Optional Implementation optional if desired by the MFA Provider, i.e., if there is
		/// any MFA-unique data that cannot be reported with other messages.
		[[nodiscard]] virtual VirtualApertureInstanceDescriptor getInstanceDescriptor(size_t VirtualApertureInstanceID) const = 0;

		/// @brief Returns the set of allowable output packets supported by the Virtual Aperture.
		/// @Required This function returns packet data and must be provided by the implementer.
		[[nodiscard]] virtual std::set<DataPacketType> getSupportedPacketTypes() const = 0;

		/// @brief Returns whether the Virtual Aperture supports Transmit operations.
		/// @Required This function returns Virtual Aperture data and must be provided by the implementer.
		[[nodiscard]] virtual bool isTxSupported() const = 0;

		/// @brief Returns whether the Virtual Aperture supports Receive operations.
		/// @Required This function returns Virtual Aperture data and must be provided by the implementer.
		[[nodiscard]] virtual bool isRxSupported() const = 0;

		/// @brief Returns whether the Virtual Aperture supports simultaneous Transmit and Receive operations.
		/// @Required This function returns Virtual Aperture data and must be provided by the implementer.
		[[nodiscard]] virtual bool isSimultaneousTxRxSupported() const = 0;

		/// @brief Returns a list of IDs Instances of this Virtual Aperture.
		/// @Optional Implementation optional if desired by the MFA Provider, i.e., if there is
		/// any MFA-unique data that cannot be reported with other messages.
		[[nodiscard]] virtual std::set<ams::iface::rfmel::VirtualApertureInstanceID> getVAInstanceIDs() = 0;

		/// @brief Returns the minimum duration of a vector of JobIntervals added to the JobDetail.
		/// This time includes intervalStartingGap and intervalEndingGap.
		/// @Required This function returns JobIntervals data and must be provided by the implementer.
		[[nodiscard]] virtual ams::util::math::Femtoseconds getMinJobIntervalVectorTime() const = 0;

		/// @brief Returns the maximum number of vectors of JobIntervals that can be added
		/// to the JobDetail when flush or finalize is called.
		/// @Required This function returns JobIntervals data and must be provided by the implementer.
		[[nodiscard]] virtual uint32_t getMaxNumJobIntervalVectors() const = 0;

		/// @brief Returns the maximum number of Job Intervals when calling addJobIntervals()
		/// @Required This function returns JobIntervals data and must be provided by the implementer.
		[[nodiscard]] virtual uint32_t getMaxNumJobInterval() const = 0;

		/// @brief returns an associative container where each key value is
		/// the type ID of a LF associated with this VA, and the mapped
		/// value indicates the number of instances of the given type
		/// contained within each instance of the VA.
		/// The LF Instance indexing will start at 0 and go to numInstances - 1 for each
		/// LocalFunctionTypeID within the Virtual Aperture Instance.
		/// @RequiredIfLFSupport This function returns associative container data and must be provided by the implementer if the MFA supports Local
		/// Functions.
		[[nodiscard]] virtual std::map<LocalFunctionTypeID, size_t> getLocalFunctions() const = 0;

		/// @brief Returns scan limits of the array in azimuth, radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getAzScanLimit() const
		{
			return AzScanLimit;
		}
		/// @brief Returns scan limits of the array in elevation, radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getElScanLimit() const
		{
			return ElScanLimit;
		}
		/// @brief Returns receive azimuth beam width in radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getRxAzBeamWidth() const
		{
			return RxAzBeamWidth;
		}
		/// @brief Returns transmit azimuth beam width in radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getTxAzBeamWidth() const
		{
			return TxAzBeamWidth;
		}
		/// @brief Returns receive elevation beam width in radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getRxElBeamWidth() const
		{
			return RxElBeamWidth;
		}
		/// @brief Returns transmit elevation beam width in radians.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] const auto getTxElBeamWidth() const
		{
			return TxElBeamWidth;
		}
		/// @brief Returns an indication if the face can be scanned in azimuth.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] bool getScanableInAz() const
		{
			return ScanableInAz;
		}
		/// @brief Returns an indication if the face can be scanned in elevation.
		/// @Required Implementation required for all RF MEL implementations.
		[[nodiscard]] bool getScanableInEl() const
		{
			return ScanableInEl;
		}
		/// @brief Sets the azimuth scan limit.
		/// @Required Implementation required for all RF MEL implementations.
		void setAzScanLimit(const double AzScanLimit_in)
		{
			this->AzScanLimit = AzScanLimit_in;
		}
		/// @brief Sets the elevation scan limit.
		/// @Required Implementation required for all RF MEL implementations.
		void setElScanLimit(const double ElScanLimit_in)
		{
			this->ElScanLimit = ElScanLimit_in;
		}
		/// @brief Sets the receive azimuth beam width.
		/// @Required Implementation required for all RF MEL implementations.
		void setRxAzBeamWidth(const double RxAzBeamWidth_in)
		{
			this->RxAzBeamWidth = RxAzBeamWidth_in;
		}
		/// @brief Sets the transmit azimuth beam width.
		/// @Required Implementation required for all RF MEL implementations.
		void setTxAzBeamWidth(const double TxAzBeamWidth_in)
		{
			this->TxAzBeamWidth = TxAzBeamWidth_in;
		}
		/// @brief Sets the receive elevation beam width.
		/// @Required Implementation required for all RF MEL implementations.
		void setRxElBeamWidth(const double RxElBeamWidth_in)
		{
			this->RxElBeamWidth = RxElBeamWidth_in;
		}
		/// @brief Sets the transmit elevation beam width.
		/// @Required Implementation required for all RF MEL implementations.
		void setTxElBeamWidth(const double TxElBeamWidth_in)
		{
			this->TxElBeamWidth = TxElBeamWidth_in;
		}
		/// @brief Sets the ability to be scanned in azimuth.
		/// @Required Implementation required for all RF MEL implementations.
		void setScanableInAz(bool ScanableInAz_in)
		{
			this->ScanableInAz = ScanableInAz_in;
		}
		/// @brief Sets the ability to be scanned in elevation.
		/// @Required Implementation required for all RF MEL implementations.
		void setScanableInEl(bool ScanableInEl_in)
		{
			this->ScanableInEl = ScanableInEl_in;
		}

	private:
		double AzScanLimit{0.0};   // scan limits of array in azimuth,  radians
		double ElScanLimit{0.0};   // scan limits of array in elevation, radians
		double RxAzBeamWidth{0.0}; // receive azimuth beam width, radians
		double TxAzBeamWidth{0.0}; // transmit azimuth beam width, radians
		double RxElBeamWidth{0.0}; // receive elevation beam width, radians
		double TxElBeamWidth{0.0}; // transmit elevation beam width, radians
		bool ScanableInAz{false};  // indicates if this face can be scanned in azimuth
		bool ScanableInEl{false};  // indicates if this face can be scanned in elevation

	protected:
		VirtualApertureDefinition() = default;
	};
} // namespace ams::iface::rfmel::vadb
