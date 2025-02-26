#ifndef KSP_STATIC_DEPLOYMENT_IPERSISTANTKEYMANAGER_HPP
#define KSP_STATIC_DEPLOYMENT_IPERSISTANTKEYMANAGER_HPP

#include "ara/core/result.h"

#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/IRuntimeKeyContainer.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
class IPersistantKeyManager
{
public:
    using Sptr = std::shared_ptr<IPersistantKeyManager>;

    virtual ~IPersistantKeyManager() = default;

    /**
     * @brief The function is used for updating or saving
     * crypto object to a keyslot. The actual object to be
     * saved to the keyslot is identfied by the keyHandle
     * and the actual object is obtained by runtimeKeyContainer
     * APIs. The necessary deployment conversion and hence
     * the modification of the content props is done if
     * possible and a new object will be inserted into the
     * runtimeKeyContainer in such case.
     *
     * @param keyslotId
     * @param runtimeKeyContainer
     * @param keyHandle
     * @param isExportable
     * @param updateCounter
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void>
    UpdateKeySlot(ksp::KeySlotId keyslotId,
                  ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                  ksp::CryptoObjectHandleType& keyHandle,
                  bool isExportable,
                  std::uint32_t updateCounter = 0) = 0;

    /**
     * @brief This API will copy the crypto object specified
     * and save to the keyslot. The copying of object will
     * create new object if needed and same will be inserted
     * into the runtimeKeyContainer. Other that, all behaviour
     * remains same with respect to updateKEyslot API
     *
     * @param keyslotId
     * @param runtimeKeyContainer
     * @param copyHandle
     * @param isExportable
     * @param updateCounter
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void>
    CopyToKeySlot(ksp::KeySlotId keyslotId,
                  ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                  ksp::CryptoObjectHandleType& copyHandle,
                  bool isExportable,
                  std::uint32_t updateCounter = 0) = 0;

    /**
     * @brief Import Key is used for importing the key in the
     * defined format which may be provider specific depending
     * on the underlying implementation and provider. Here it
     * is not considered as the normal plaintext key import and
     * is considered as the opposite of the export API which
     * exports the key in secured format. After the key is
     * inserted, the new entry is created in the runtimeKeyContainer
     * for the inserted key with the modified content Props. The
     * import data along with the content props are retrieved
     * from the Ramkey container and is identified by the
     * importHandle
     *
     * @param keyslotId
     * @param runtimeKeyContainer
     * @param importHandle
     * @param isExportable
     * @param updateCounter
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void>
    ImportKey(ksp::KeySlotId keyslotId,
              ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
              ksp::CryptoObjectHandleType& importHandle,
              bool isExportable,
              std::uint32_t updateCounter = 0) = 0;

    virtual ara::core::Result<bool> IsKeySlotEmpty(ksp::KeySlotId keyslotId) const = 0;

    virtual ara::core::Result<void> Clear(ksp::KeySlotId keySlotId) = 0;

    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(ksp::KeySlotId keyslotId) const = 0;

    /**
     * @brief Get the Crypto Material object. This can be used
     * for crypto operation and handled further in runtime. This
     * is exactly the payload content stored in the filessystem
     * which may be the plaintext key or the metadata which
     * identifies the key in the hardware
     *
     * @param keyslotId
     * @param buffer
     * @param bufferSize
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void> GetCryptoMaterial(ksp::KeySlotId keyslotId,
                                                      std::uint8_t* buffer,
                                                      std::size_t bufferSize) const = 0;

    /**
     * @brief Get the Plain Text Key object for exporting as
     * public object. The call will succeed only if it is
     * possible to export the underlying key object in plain
     * text format
     *
     * @param keyslotId
     * @param plainTextObject
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void>
    GetPlainTextKey(ksp::KeySlotId keyslotId,
                    ksp::IKeyStorageProvider::CryptoObject& plainTextObject) const = 0;

    /**
     * @brief The api exports the underlying crypto object in
     * a secured fashion which can later be used for importing
     * in the secured way. However the security depends on the
     * underlying provider and implementation
     *
     * @param keyslotId
     * @param exportObject
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void>
    ExportKey(ksp::KeySlotId keyslotId,
              ksp::IKeyStorageProvider::CryptoObject& exportObject) const = 0;

    virtual ara::core::Result<const std::uint32_t>
    GetUpdateCounter(const ksp::KeySlotId keyslotId) const = 0;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
