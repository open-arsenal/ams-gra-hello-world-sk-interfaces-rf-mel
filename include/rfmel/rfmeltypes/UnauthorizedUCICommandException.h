#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>
#include <exception>

namespace ams::iface::rfmel
{
	/// @brief Defines the Exception used after an unautoherized Service call
	/// @Required This class provides definition in support of required RF MEL control functionality
	/// and must be included as-is in all RF MEL implementations.
	class UnauthorizedUCICommandException : public std::exception
	{
	public:
		/// @brief Returns a null terminated character sequence indicating that the
		/// caller service is not authoerized to get UCI control.
		[[nodiscard]] const char *what() const noexcept override
		{
			return "Exception if the caller Service is not authorized.";
		}
	};
} // namespace ams::iface::rfmel
