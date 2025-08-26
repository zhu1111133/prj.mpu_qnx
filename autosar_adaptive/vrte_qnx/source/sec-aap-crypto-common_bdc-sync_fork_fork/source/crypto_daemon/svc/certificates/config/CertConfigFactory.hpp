//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef CERTCONFIGFACTORY_HPP
#define CERTCONFIGFACTORY_HPP

#include <mutex>

#include "ICertManagerConfig.hpp"
#include "certificates/certlib/ICertLib.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

/// @brief initializes key parser type
/// @param[in] keyParserType
/// @param[in] rootPath
/// @returns @c true if key parser is initialized
bool Init(const std::string& keyParserType, const std::string& rootPath);

ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib);

/// @brief verifies if EcuCfg configuration is selected
/// @returns @c true if EcuCfg configuration is selected
bool IsEcuCfgConfigSelected();

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CERTCONFIGFACTORY_HPP */
