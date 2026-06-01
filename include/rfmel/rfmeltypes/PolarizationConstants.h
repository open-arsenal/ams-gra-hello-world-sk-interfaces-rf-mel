#pragma once

#include <rfmel/rfmeltypes/RFMELTypes.h>

namespace ams::iface::rfmel
{
	namespace polarization
	{
		// clang-format off
        constexpr StokesVector Unpolarized = { +1,  0,  0,  0 };
        constexpr StokesVector Horizontal  = { +1, +1,  0,  0 };
        constexpr StokesVector Vertical    = { +1, -1,  0,  0 };
        constexpr StokesVector Plus45      = { +1,  0, +1,  0 };
        constexpr StokesVector Minus45     = { +1,  0, -1,  0 };
        constexpr StokesVector RHC         = { +1,  0,  0, +1 }; // Right-hand circular
        constexpr StokesVector LHC         = { +1,  0,  0, -1 }; // Left-hand circular
		// clang-format on
	} // namespace polarization
} // namespace ams::iface::rfmel
