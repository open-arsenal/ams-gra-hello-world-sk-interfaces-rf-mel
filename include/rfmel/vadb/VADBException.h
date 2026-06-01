#pragma once

#include <stdexcept>

#include <exception>

namespace ams::iface::rfmel::vadb
{
	/// @brief Reports an error condition in the VADBException.
	/// @Required This error class supports Virtual Apertures and must be included as-is in all RF MEL implementations
	class VADBException : public std::runtime_error
	{
	public:
		/// @brief Inherit constructors, etc.
		using std::runtime_error::runtime_error;
	};
} // namespace ams::iface::rfmel::vadb
