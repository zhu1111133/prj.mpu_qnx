/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

#ifndef SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IKEYMANAGERCONFIG
#define SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IKEYMANAGERCONFIG

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"

#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "IpcCommonTypes.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
using CryptoProviderConfigMapping = ara::core::Map<ara::core::String, ara::core::String>;
using CryptoProviderIdMapping =
    ara::core::Map<ara::core::String, ara::crypto::ipc::crypto_providers::CryptoProviderId>;

///	@brief Interface class for key manager config
/// @details provides methods to handle key management configuration
/// as described TPS manifest specification  in AUTOSASR AP manifest , vrte specific config
class IKeyManagerConfig
{
protected:
    /// @brief Constructor
    /* RULECHECKER_comment(5, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty constructor should not be  \
    considered as a rule violation anyway", false) */
    IKeyManagerConfig() = default;

public:
    /// @brief Destructor
    /* RULECHECKER_comment(5, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty destructor should not be  \
    considered as a rule violation anyway", false) */
    virtual ~IKeyManagerConfig() = default;

    /// @brief Copy-constructor
    IKeyManagerConfig(const IKeyManagerConfig&) = delete;

    /// @brief Assignment operator
    IKeyManagerConfig& operator=(const IKeyManagerConfig&) = default;

    /// @brief Move-constructor
    IKeyManagerConfig(IKeyManagerConfig&&) = delete;

    /// @brief Move assignment operator
    IKeyManagerConfig& operator=(IKeyManagerConfig&&) = delete;

    ///	@brief parse keyslot configuration
    ///	@return  result of the parse operation , no value but some errors propogated by layers below
    virtual ara::core::Result<void> parse() = 0;

    using KeySlotIdVecType = ara::core::Vector<ksp::KeySlotId>;

    ///	@brief gets all key slot IDs
    ///	@param[in] cryptoProvider : crypto provider
    ///	@return  container of keyslot ids
    virtual ara::core::Result<const KeySlotIdVecType>
    getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProvider) = 0;

    ///	@brief gets key slot ID based on instance specifier
    ///	@param[in] instanceSpec  : instance specifier
    ///	@param[in] uid   : uid of the process making call related to key management
    ///	@return  keyslot id
    virtual ara::core::Result<ksp::KeySlotId>
    getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const = 0;

    ///	@brief gets associated provider handle of a keyslot
    ///	@param[in] keyslotId : keyslot id
    ///	@return  crypto provider id
    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(ksp::KeySlotId keyslotId) const = 0;

    ///	@brief getter for prototype props
    ///	@param[in] keyslotId  : id of a keyslot
    ///	@return  keyslot prototype properties
    virtual ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(ksp::KeySlotId keyslotId) const = 0;

    ///	@brief Getter for Key Slot Deployment Data
    ///	@param[in] keyslotId : id of a keyslot
    ///	@return   ara::core::Result<const ksp::DeploymentData>: Key Slot Deployment Data
    virtual ara::core::Result<const ksp::KeyDeploymentProperties>
    getKeyDeployment(const ksp::KeySlotId keyslotId) const = 0;

    ///	@brief Gets the mapping between application rport instance specifier and CryptoProvider name
    ///	@return  Map of instance specifier string to crypto provider name
    virtual ara::core::Result<CryptoProviderConfigMapping>
    GetCryptoProviderConfigMapping() const = 0;

    ///	@brief Gets the map of Crypto Provider Name (Key) and its ID (value)
    ///	@return  Map of Crypto Provider short name string to Crypto provider ID (uint16_t)
    virtual ara::core::Result<CryptoProviderIdMapping> GetCryptoProviderIdMapping() const = 0;

    ///	@brief Gets Crypto Provider ID based on RPortPrototype instance specifier
    ///	@param[in] instanceSpec  : instance specifier
    ///	@param[in] uid   : uid of the process making call related to key management
    ///	@return  Crypto Provider ID
    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetCryptoProviderId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const = 0;

};

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IKEYMANAGERCONFIG */
