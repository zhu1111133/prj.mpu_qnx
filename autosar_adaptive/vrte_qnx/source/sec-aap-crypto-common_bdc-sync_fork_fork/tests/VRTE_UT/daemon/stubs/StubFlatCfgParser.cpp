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

#include "config/flatcfg/FlatCfgParser.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

FlatCfgParser& FlatCfgParser::GetInstance()
{
   static FlatCfgParser instance{};
   return instance;
}

ara::core::Result<void> FlatCfgParser::Parse(
    std::string path,
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap)
{
    return {};
}

ara::core::Result<void> FlatCfgParser::GetCertSlotConfiguration(
    ara::core::Map<certstore::CertSlotId, config::CertConfigurationType::CertSlotConfiguration>&
        mCertSlotConfig)
{
    return {};
}

ara::core::InstanceSpecifier FlatCfgParser::getInstanceSpecifierFromIref(std::string& iref)
{
    // conversion from tool generated format to instance specifier
    std::replace(iref.begin(), iref.end(), '$', '/');
    // remove prefix and trailing forward slash "/" to make it valid instance specifier

    iref = iref.substr(1U, iref.length() - 2U);

    return ara::core::InstanceSpecifier(iref.c_str());
}

} // namespace config
} // namespace crypto
} // namespace svc
