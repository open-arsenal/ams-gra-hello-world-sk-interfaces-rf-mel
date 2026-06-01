#pragma once

#include <rfmel/uci_common/uci_base/PNT_Base.h>

namespace ams::iface::rfmel
{
	/// @brief Defines API for reporting of Precision Navigation and Timing (PNT) data
	/// @Required This class provides required RF MEL functionality for
	/// handelling platform positional data, and must be provided by the
	/// implementer in all RF MEL implementations. See individual
	/// members for details.
	class PNT_Monitor : public PNT_Base
	{
	public:
		virtual ~PNT_Monitor() = default;
		PNT_Monitor(const PNT_Monitor &) = delete;
		PNT_Monitor(PNT_Monitor &&) = delete;
		PNT_Monitor &operator=(const PNT_Monitor &) = delete;
		PNT_Monitor &operator=(PNT_Monitor &&) = delete;

	protected:
		PNT_Monitor() = default;
	};
}
