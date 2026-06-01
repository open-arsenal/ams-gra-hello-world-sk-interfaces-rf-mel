#pragma once

#include <math/geometry/Geometry.h>
#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <vector>

#include <set>

namespace ams::iface::rfmel::vadb
{
	/// @brief Describes the attributes of the selected Virtual Aperture Instance,
	/// including its constituent element groups.
	/// @Required Implementation required for all RF MEL implementations. See individual class members for additional details.
	class VirtualApertureInstanceDescriptor
	{
	public:
		VirtualApertureInstanceDescriptor() = default;
		~VirtualApertureInstanceDescriptor() = default;

		VirtualApertureInstanceDescriptor(const VirtualApertureInstanceDescriptor&) = default;
		VirtualApertureInstanceDescriptor(VirtualApertureInstanceDescriptor&&) = default;
		VirtualApertureInstanceDescriptor& operator=(const VirtualApertureInstanceDescriptor&) = default;
		VirtualApertureInstanceDescriptor& operator=(VirtualApertureInstanceDescriptor&&) = default;

		/// @brief Returns a set of the faces associated with this Instance.
		/// The instance may exist on a single face or may span multiple faces.
		/// @Required Implementation required for all RF MEL implementations
		[[nodiscard]] std::set<ams::iface::rfmel::FaceID> getVAInstanceFaceIDs() const
		{
			return faceIndicesSet;
		}

		/// @brief Returns the offset from the origin of the MFA Face coordinate reference frame
		/// for the requested Tx element group.
		/// @RequiredIfTransmit Implementation required if the MFA supports transmit.
		[[nodiscard]] Vector3d getTxPhaseCenter(size_t elementGroupNum) const
		{
			return txPhaseCenter[elementGroupNum];
		}

		/// @brief Returns the offset from the origin of the MFA Face coordinate reference frame
		/// for the requested Rx element group.
		/// @RequiredIfReceive Implementation required if the MFA supports receive.
		[[nodiscard]] Vector3d getRxPhaseCenter(size_t elementGroupNum) const
		{
			return rxPhaseCenter[elementGroupNum];
		}

		/// @brief Returns the number of Transmit element groups contained in this instance of the Virtual Aperture.
		/// @RequiredIfTransmit Implementation required if the MFA supports transmit.
		[[nodiscard]] size_t getNumTxElementGroups() const
		{
			return 0;
		}

		/// @brief Returns the number of Receive element groups contained in this instance of the Virtual Aperture.
		/// @RequiredIfTransmit Implementation required if the MFA supports transmit.
		[[nodiscard]] size_t getNumRxElementGroups() const
		{
			return 0;
		}

		/// @brief Sets the Virtual Aperture face indices or identifiers.
		void setVAInstanceFaceIDs(const std::set<ams::iface::rfmel::FaceID>& faceIndices)
		{
			this->faceIndicesSet = faceIndices;
		}

		/// @brief Sets the Transmit element phase center.
		/// @RequiredIfTransmit Implementation required if the MFA supports transmit.
		void setTxPhaseCenter(const std::vector<Vector3d>& centers)
		{
			this->txPhaseCenter = centers;
		}

		/// @brief Sets the Receive element phase center.
		/// @RequiredIfReceive Implementation required if the MFA supports receive.
		void setRxPhaseCenter(const std::vector<Vector3d>& centers)
		{
			this->rxPhaseCenter = centers;
		}

	private:
		std::set<ams::iface::rfmel::FaceID> faceIndicesSet{};
		std::vector<Vector3d> txPhaseCenter{};
		std::vector<Vector3d> rxPhaseCenter{};
	};
} // namespace ams::iface::rfmel::vadb
