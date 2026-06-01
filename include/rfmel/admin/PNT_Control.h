#pragma once

#include <rfmel/uci_common/uci_base/PNT_Base.h>

namespace ams::iface::rfmel
{
	/// @brief Defines API for reporting of Precision Navigation and Timing (PNT) data
	/// @Required This class provides required RF MEL functionality for
	/// handelling platform positional data, and must be provided by the
	/// implementer in all RF MEL implementations. See individual
	/// members for details.
	class PNT_Control : public PNT_Base
	{
	public:
		~PNT_Control() override = default;
		PNT_Control(const PNT_Control &) = delete;
		PNT_Control(PNT_Control &&) = delete;
		PNT_Control &operator=(const PNT_Control &) = delete;
		PNT_Control &operator=(PNT_Control &&) = delete;

	protected:
		PNT_Control() = default;
	};
} // namespace ams::iface::rfmel
