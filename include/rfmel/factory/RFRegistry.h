#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

namespace ams::iface::rfmel
{
	/// @brief Data structure that maps an ID to symbols from a shared object (MEL implementation)
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	using LibraryMap = std::map<int, void*>;

	/// @brief Class for Registry Entry
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	class RegistryEntry
	{
	public:
		RegistryEntry(const std::basic_string<char>& config, const std::basic_string<char>& libFilepath) : mConfig(config), mLibFilepath(libFilepath)
		{
		}

		[[nodiscard]] const std::basic_string<char>& getConfig() const
		{
			return this->mConfig;
		}

		[[nodiscard]] const std::basic_string<char>& getLibFilepath() const
		{
			return this->mLibFilepath;
		}

	private:
		std::string mConfig;
		std::string mLibFilepath;
	};

	/// @brief Data structure that maps an ID to a tuple containing shared object file and implementations of the MEL
	/// @Required This definition is required to be included as-is in all RF MEL implementations.
	using RegistryMap = std::map<int, RegistryEntry>;

	/// @brief Registry that stores different MEL implementations by ID to allow the Factory to generate
	/// different MEL objects through different MEL implementations.
	/// @Required This class defines the method for organizing MEL type objects and must be included as-is in all RF MEL implementations.
	class RFRegistry
	{
	public:
		RFRegistry() = default;
		~RFRegistry();
		RFRegistry(const RFRegistry&) = default;
		RFRegistry(RFRegistry&&) = default;
		RFRegistry& operator=(const RFRegistry&) = default;
		RFRegistry& operator=(RFRegistry&&) = default;

		/// @brief Determines whether the registry has been initialized
		/// @return bool: true if initialized, false if not
		[[nodiscard]] bool IsInitialized() const;

		/// @brief Populates the registry container with IDs to a corresponding MEL implementation (shared ojbect)
		/// @throws RFFactoryException if the registry file does not exist
		/// @param filename Name of the file that contains the registry data
		void ReadRegistry(std::string_view filename);

		/// @brief Populates the library container with IDs to a corresponding symbol from a MEL implementation (shared object)
		/// @throws RFFactoryException if the library fails to load or there is no registry entry for the given ID
		/// @param id The ID to load the symbol for
		/// @return bool: true if successful, false if not
		bool LoadLibrary(int id);

		/// @brief Retrieves a symbol from the library map
		/// @param id The ID of the symbol
		/// @param name The name of the symbol from the MEL implementation (shared object)
		/// @return Function pointer that points to the definition
		void* GetSymbol(int id, const char* name);

		/// @brief Retrieves configuration file path for given ID
		std::basic_string<char> GetConfig(int id);

	private:
		/// @brief Container that maps an ID to a shared object containing implementations of the MEL
		RegistryMap registryMap;

		/// @brief Container that maps an ID to symbols from a shared object (MEL implementation)
		LibraryMap libraryMap;
	};

} // namespace ams::iface::rfmel
