#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <cstdint>

namespace ams::iface::rfmel
{
	/// @brief Describes the parameters needed to setup an external Endpoint with an MFA when that Endpoint supports RDMA.
	/// If RDMA is unsupported, the reported region size will be zero.
	/// @RequiredIfRDMA This class provides data definition in support of required RF MEL functionality to setup an external
	/// Endpoint and must be included as-is in all RF MEL implementations if the associated MFA supports RDMA.
	class RDMAExternalEndpointParams
	{
	public:
		/// @brief Get the virtual address for the endpoint.
		[[nodiscard]] VirtualAddress getVirtualAddress() const
		{
			return this->virtualAddress;
		}

		/// @brief Get the MAC address for the endpoint.
		[[nodiscard]] auto getMACAddress() const
		{
			return this->macAddress;
		}

		/// @brief Get the subnet prefix for the endpoint.
		[[nodiscard]] auto getSubnetPrefix() const
		{
			return this->subnetPrefix;
		}

		/// @brief Get the interface ID for the endpoint.
		[[nodiscard]] auto getInterfaceID() const
		{
			return this->interfaceID;
		}

		/// @brief Get the QPair ID for the endpoint.
		[[nodiscard]] auto getQPairID() const
		{
			return this->QPairID;
		}

		/// @brief Get the remote key for the endpoint.
		[[nodiscard]] auto getRemoteKey() const
		{
			return this->remoteKey;
		}

		/// @brief Get the region size for the endpoint.
		[[nodiscard]] auto getSize() const
		{
			return this->size;
		}

		/// @brief Set the virtual address for the endpoint.
		void setVirtualAddress(VirtualAddress virtualAddress_in)
		{
			this->virtualAddress = virtualAddress_in;
		}

		/// @brief Set the MAC address for the endpoint.
		void setMACAddress(uint64_t macAddress_in)
		{
			this->macAddress = macAddress_in;
		}

		/// @brief Set the subnet prefix for the endpoint.
		void setSubnetPrefix(uint64_t subnetPrefix_in)
		{
			this->subnetPrefix = subnetPrefix_in;
		}

		/// @brief Set the interface ID for the endpoint.
		void setInterfaceID(uint64_t interfaceID_in)
		{
			this->interfaceID = interfaceID_in;
		}

		/// @brief Set the QPair ID for the endpoint.
		void setQPairID(uint32_t QPairID_in)
		{
			this->QPairID = QPairID_in;
		}

		/// @brief Set the remote key for the endpoint.
		void setRemoteKey(uint32_t remoteKey_in)
		{
			this->remoteKey = remoteKey_in;
		}

		/// @brief Set the region size for the endpoint.
		void setSize(uint64_t size_in)
		{
			this->size = size_in;
		}

	private:
		// The virtual address for the endpoint.
		VirtualAddress virtualAddress{0};

		// The MAC address for the endpoint.
		uint64_t macAddress{0};

		// The subnet prefix for the endpoint.
		uint64_t subnetPrefix{0};

		// The interface ID for the endpoint.
		uint64_t interfaceID{0};

		// The QPair ID for the endpoint.
		uint32_t QPairID{0};

		// The remote key for the endpoint.
		uint32_t remoteKey{0};

		// The region size for the endpoint.
		uint64_t size{0};
	};
} // namespace ams::iface::rfmel
