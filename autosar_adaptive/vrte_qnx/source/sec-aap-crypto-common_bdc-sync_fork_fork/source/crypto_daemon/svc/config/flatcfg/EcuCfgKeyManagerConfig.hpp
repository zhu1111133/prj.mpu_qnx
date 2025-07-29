//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      EcuCfgKeyManagerConfig.hpp
/// @brief     Key manager config realization for flatcfg
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef ECUCFGKEYMANAGERCONFIG_HPP
#define ECUCFGKEYMANAGERCONFIG_HPP

#include <unordered_map>

#include "config/IKeyManagerConfig.hpp"
#include "ara/core/map.h"

#include "FlatCfgParser.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
///	@brief Concrete class for key manager config , realization for flatcfg
/// @details provides methods to handle key management configuration
/// @implements IKeyManagerConfig
/// as described TPS manifest specification  in AUTOSASR AP manifest  and vrte specific config
class EcuCfgKeyManagerConfig : public IKeyManagerConfig
{
public:
/* RULECHECKER_comment(5, 1, check_min_instructions,
"check_min_instructions is not a required rule in PWI. Empty constructor and destructor should not be  \
considered as a rule violation anyway", false) */
    EcuCfgKeyManagerConfig() = default;
    ~EcuCfgKeyManagerConfig() override = default;

    EcuCfgKeyManagerConfig(const EcuCfgKeyManagerConfig&) = delete;
    EcuCfgKeyManagerConfig& operator=(const EcuCfgKeyManagerConfig&) = delete;
    EcuCfgKeyManagerConfig(EcuCfgKeyManagerConfig&&) = delete;
    EcuCfgKeyManagerConfig& operator=(EcuCfgKeyManagerConfig&&) = delete;

    ara::core::Result<void> parse() override;

    ara::core::Result<ksp::KeySlotId>
    getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const override;

    ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>
    getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId HandleType) override;

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(ksp::KeySlotId keyslotId) const override;

    ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(ksp::KeySlotId keyslotId) const override;

    ara::core::Result<const ksp::KeyDeploymentProperties>
    getKeyDeployment(const ksp::KeySlotId keyslotId) const override;

    ara::core::Result<CryptoProviderConfigMapping> GetCryptoProviderConfigMapping() const override;

    ara::core::Result<CryptoProviderIdMapping> 
    GetCryptoProviderIdMapping() const override;

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetCryptoProviderId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const override;

private:
    using KeySlotMapType =
        ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>;

    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId> mIspecToKeySlotIdMap;

    ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration> mCryptoProviderConfiguration;
    
    ///	@brief Gets RW UID mapped to the requested KeySlot
    ///	@param[in] keyslotId  : Key Slot Id
    ///	@return  UID mapped to the KeySlotId
    ara::core::Result<uid_t> getRWAccessUid(const ksp::KeySlotId keyslotId) const;
    
    ///	@brief Gets RO UIDs mapped to the requested KeySlot
    ///	@param[in] keyslotId  : Key Slot Id
    ///	@return  Vector of uids mapped to the KeySlot Id  
    ara::core::Result<ara::core::Vector<uid_t>>
    getROAccessUids(const ksp::KeySlotId keyslotId) const;

    ara::core::Map<ksp::KeySlotId, FlatCfgParser::KeySlotConfigurationType>
        keySlotConfiguration{};
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* ECUCFGKEYMANAGERCONFIG_HPP */
