#pragma once

#include <rfmel/factory/RFCreateFunctions.h>
#include <rfmel/factory/RFRegistry.h>
#include <memory>
#include <string_view>

namespace ams::iface::rfmel
{
	/// @brief Factory class for the RF MEL thats used to create the different MEL types.
	/// @Required This class defines the method for creating MEL type objects and must be included as-is in all RF MEL implementations.
	class RFFactory
	{
	public:
		RFFactory() = delete;
		~RFFactory() = delete;
		RFFactory(const RFFactory&) = delete;
		RFFactory(RFFactory&&) = delete;
		RFFactory& operator=(const RFFactory&) = delete;
		RFFactory& operator=(RFFactory&&) = delete;

		/// @brief Creates an Admin MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to an Admin MEL, created from a specific MEL implementation
		static std::shared_ptr<AdminMEL> createAdminMEL(int id);

		/// @brief Creates a C2 MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to a C2 MEL, created from a specific MEL implementation
		static std::shared_ptr<C2MEL> createC2MEL(int id);

		/// @brief Creates a COSITE MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to a COSITE MEL, created from a specific MEL implementation
		static std::shared_ptr<COSITEMEL> createCOSITEMEL(int id);

		/// @brief Creates a Data MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to a Data MEL, created from a specific MEL implementation
		static std::shared_ptr<DataMEL> createDataMEL(int id);

		/// @brief Creates a DEA MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to a DEA MEL, created from a specific MEL implementation
		static std::shared_ptr<DEAMEL> createDEAMEL(int id);

		/// @brief Creates a Monitor MEL object using a specific MEL implementation's ID
		/// @param id The ID associated with the desired MEL implementation
		/// @return Pointer to a Monitor MEL, created from a specific MEL implementation
		static std::shared_ptr<MonitorMEL> createMonitorMEL(int id);

		/// @brief Loads the registry mapped out in the desired file
		/// @param filePath File that assigns ids to paths to specific MEL implementations
		/// @return bool: true if successful, false if not
		static bool loadRegistry(std::string_view filePath);

	private:
		/// @brief Registry that maps an ID to shared objects (MEL implementations)
		static RFRegistry registry;

		/// @brief Registry that maps an ID to shared objects (MEL implementations)
		/// @throws RFFactoryException if the registry is uninitialized or if it fails to load MEL library
		/// @param id The ID associated with the desired MEL implementation
		/// @param fnSymbol Function symbol to look for in a MEL implementation
		/// @return Pointer to a specific MEL type, created from a specific MEL implementation
		template <class T, class F>
		static std::shared_ptr<T> baseCreateMEL(int id, std::string_view fnSymbol);
	};
} // namespace ams::iface::rfmel
