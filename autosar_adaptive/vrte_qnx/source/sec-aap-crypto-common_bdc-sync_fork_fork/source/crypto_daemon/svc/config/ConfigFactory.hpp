/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

#ifndef CONFIGFACTORY_HPP
#define CONFIGFACTORY_HPP

#include <mutex>

#include "IKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
/// @brief seccfg parser type
extern const char* kSeccfgParser;

/// @brief ecucfg parser type
extern const char* kEcucfgParser;

/// @brief initializes key parser type
/// @param[in] keyParserType
/// @param[in] rootPath
/// @returns @c true if key parser is initialized
bool Init(const std::string& keyParserType, const std::string& rootPath);

/// @brief gets a key management configuration instance
/// @returns @c ecucfg key manager config object 
IKeyManagerConfig& GetInstance();

/// @brief verifies if EcuCfg configuration is selected
/// @returns @c true if EcuCfg configuration is selected
bool IsEcuCfgConfigSelected();

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* CONFIGFACTORY_HPP */
