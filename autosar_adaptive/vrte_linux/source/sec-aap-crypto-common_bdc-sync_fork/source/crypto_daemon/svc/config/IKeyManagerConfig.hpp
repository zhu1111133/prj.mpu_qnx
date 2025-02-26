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

///	@brief Interface class for key manager config
/// @details provides methods to handle key management configuration
/// as described TPS manifest specification  in AUTOSASR AP manifest , vrte specific config
class IKeyManagerConfig
{
protected:
    /* RULECHECKER_comment(5, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty constructor should not be  \
    considered as a rule violation anyway", false) */
    IKeyManagerConfig() = default;

public:
    /* RULECHECKER_comment(5, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty destructor should not be  \
    considered as a rule violation anyway", false) */
    virtual ~IKeyManagerConfig() = default;

    IKeyManagerConfig(const IKeyManagerConfig&) = delete;
    IKeyManagerConfig& operator=(const IKeyManagerConfig&) = default;
    IKeyManagerConfig(IKeyManagerConfig&&) = delete;
    IKeyManagerConfig& operator=(IKeyManagerConfig&&) = delete;

    ///	@brief Method to parse keyslot config
    ///
    ///	@details
    ///	@return  result of the parse operation , no value but some errors propogated by layers below
    virtual ara::core::Result<void> parse() = 0;

    using KeySlotIdVecType = ara::core::Vector<keystore::KeySlotIdType>;
    ///	@brief Method get all key slot IDs
    ///
    ///	@details
    ///	@param[in] cryptoProvider : crypto provider
    ///	@return  container of keyslot id type
    virtual ara::core::Result<const KeySlotIdVecType>
    getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProvider) = 0;

    // Needed for updating keyslot(e.g. Import usecase)
    ///	@brief Method Needed for updating keyslot(e.g. Import usecase)
    ///
    ///	@details
    ///	@param[in] keyslotId : key slot id
    ///	@param[in] contentProps : content properties
    ///	@param[in] keyMaterial : key material
    ///	@param[in] keyMaterialSize : size of key material
    ///	@param[in] updateCounter : update counter
    ///	@return  ara::core::Result<void> : result of the update operation , no value but some errors
    virtual ara::core::Result<void>
    update(keystore::KeySlotIdType keyslotId,
           const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
           const std::uint8_t* keyMaterial,
           std::size_t keyMaterialSize,
           std::uint32_t updateCounter = static_cast<std::uint32_t>(0)) = 0;

    ///	@brief Method to get key slot ID based on instance specifier
    ///
    ///	@details
    ///	@param[in] instanceSpec  : instance specifier
    ///	@param[in] uid   : uid of the process making call related to key management
    ///	@return  keyslot id
    virtual ara::core::Result<keystore::KeySlotIdType>
    getKeySlotId(const ara::core::InstanceSpecifier& instanceSpec, uid_t uid) const = 0;

    ///	@brief Method to get associated provider handle of a keyslot
    ///
    ///	@details
    ///	@param[in] keyslotId : id of a keyslot
    ///	@return  crypto provider
    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const = 0;

    ///	@brief Method to check whether keyslot is empty
    ///
    ///	@details
    ///	@param[in] keyslotId : id of a keyslot
    ///	@return  binary value whether keyslot is empty or not
    virtual ara::core::Result<bool> isKeySlotEmpty(keystore::KeySlotIdType keyslotId) const = 0;

    ///	@brief Method to clear keyslot
    ///
    ///	@details
    ///	@param[in] keySlotId : id of a keyslot
    ///	@return  ara::core::Result<void> : result of the parse operation , no value but some errors
    virtual ara::core::Result<void> Clear(keystore::KeySlotIdType keySlotId) = 0;

    ///	@brief getter for prototype props
    ///
    ///	@details
    ///	@param[in] keyslotId  : id of a keyslot
    ///	@return  keyslot prototype properties
    virtual ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(keystore::KeySlotIdType keyslotId) const = 0;

    ///	@brief getter for content props
    ///
    ///	@details
    ///	@param[in] keyslotId: id of a keyslot
    ///	@return  crypto material content properties
    virtual ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    getContentProps(keystore::KeySlotIdType keyslotId) const = 0;

    ///	@brief Method to get Key Material
    ///
    ///	@details
    ///	@param[in] keyslotId: id of a keyslot
    ///	@param[out] buf : pointer to keyslot buffer
    ///	@param[in] bufSize : size of keyslot buffer
    ///	@return   ara::core::Result<void>  : result of the getKeyMaterial operation , no value but
    /// some errors
    virtual ara::core::Result<void> getKeyMaterial(keystore::KeySlotIdType keyslotId,
                                                   std::uint8_t* buf,
                                                   std::size_t bufSize) const = 0;

    ///	@brief Getter for update counter,this is just a counter on how many times a
    /// key slot can be updated using import or other similar apis
    ///
    ///	@details
    ///	@param[in] keyslotId : id of a keyslot
    ///	@return  update counter
    virtual ara::core::Result<const std::uint32_t>
    getUpdateCounter(const keystore::KeySlotIdType keyslotId) const = 0;

    ///	@brief Get the mapping between application rport instance specifier and CryptoProvider name
    ///
    ///	@details
    ///	@return  Map of instance specifier string to crypto provider name
    virtual ara::core::Result<CryptoProviderConfigMapping>
    GetCryptoProviderConfigMapping() const = 0;
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IKEYMANAGERCONFIG */
