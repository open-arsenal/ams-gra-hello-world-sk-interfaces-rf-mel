#pragma once

#include <rfmel/rfmeltypes/RFMEL.h>

#include <exception>
#include <string>
#include <utility>

namespace ams::iface::rfmel
{
	/// @class RFFactoryException
	/// @brief Exception for use in RFRegistry and RFFactory errors
	class RFFactoryException : public std::exception
	{
	public:
		/// @param message based on the context of where/why the exception was thrown
		explicit RFFactoryException(std::string message) : errorMessage(std::move(message))
		{
		}
		~RFFactoryException() override = default;
		RFFactoryException(const RFFactoryException&) = default;
		RFFactoryException(RFFactoryException&&) = default;
		RFFactoryException& operator=(const RFFactoryException&) = default;
		RFFactoryException& operator=(RFFactoryException&&) = default;
		/// @return Custom error message based on the context of where/why the exception was thrown
		[[nodiscard]] const char* what() const noexcept override
		{
			return errorMessage.c_str();
		}

	private:
		std::string errorMessage;
	};
} // namespace ams::iface::rfmel
