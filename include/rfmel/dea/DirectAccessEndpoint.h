#pragma once

#include <rfmel/endpoints/BaseEndpoint.h>
#include <rfmel/rfmeltypes/RFMELTypes.h>

#include <functional>

namespace ams::iface::rfmel
{
	/// @brief Provides direct communication with the MFA over an abstracted communications bus,
	/// for both command and data packets.
	/// @RequiredIfDEA This class provides required RF MEL functionality for Direct Endpoint
	/// Access (DEA), and must be provided by the implementer in all RF MEL implementations if the
	/// associated MFA supports DEA. See individual members for details.
	class DirectAccessEndpoint : public BaseEndpoint
	{
	public:
		/// @brief Indicates whether the given DirectAccessEndpoint is used for
		/// command and status or data payload packets.
		/// @RequiredIfDEA This enumeration provides data definition associated with Direct Endpoint Access (DEA)
		/// and must be included as-is in all RF MEL implementations for RF MFAs that support DEA.
		enum class Type
		{
			Control,
			Data
		};

		~DirectAccessEndpoint() override = default;

		DirectAccessEndpoint(const DirectAccessEndpoint &) = delete;
		DirectAccessEndpoint &operator=(DirectAccessEndpoint &) = delete;
		DirectAccessEndpoint(DirectAccessEndpoint &&other) = delete;
		DirectAccessEndpoint &operator=(DirectAccessEndpoint &&other) = delete;

		/// @brief Gets the type of DirectAccessEndpoint which Indicates whether it is used for
		/// command and status or data payload packets.
		/// @RequiredIfDEA This function supports Direct Endpoint Access (DEA) and must be provided by
		/// the implementer for all RF MEL implementations for RF MFAs that support DEA.
		[[nodiscard]] virtual Type getType() const = 0;

		/// @brief Returns whether or not the data ready callback is enabled.
		/// @RequiredIfDEA This function supports Direct Endpoint Access (DEA) and must be provided by
		/// the implementer for all RF MEL implementations for RF MFAs that support DEA.
		[[nodiscard]] virtual bool isDataReadyCallbackEnabled() const = 0;

		/// @brief Sends data to the endpoint.
		/// @RequiredIfDEA This function supports Direct Endpoint Access (DEA) and must be provided by
		/// the implementer for all RF MEL implementations for RF MFAs that support DEA.
		virtual ssize_t send(unsigned char *buf, size_t len) = 0;

		/// @brief Registers the given function object as the callback for newly
		/// arrived data. Only one callback may be registered to an endpoint.
		/// @RequiredIfDEA This function supports Direct Endpoint Access (DEA) and must be provided by
		/// the implementer for all RF MEL implementations for RF MFAs that support DEA.
		virtual void setDataReadyCallback(std::function<void(EndpointID, unsigned char *, size_t)> &cb) = 0;

	protected:
		DirectAccessEndpoint() = default;
	};

} // end namespace ams::iface::rfmel
