#ifndef RAMKEYCONTAINER_HPP
#define RAMKEYCONTAINER_HPP

#include <limits>
#include <memory>
#include <mutex>

#include "IMemoryManager.hpp"
#include "IRamKeyContainer.hpp"
#include "config/ConfigFactory.hpp"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "KeyStorageProviderHandles.hpp"
#include <fstream>

namespace svc
{
namespace crypto
{
namespace keystore
{
class RamKeyContainer : public IRamKeyContainer
{
public:
    // Constructors and destructors
    RamKeyContainer(std::shared_ptr<IMemoryManager> pMemoryManager);
    ~RamKeyContainer() override;
    bool init();

    // Insert existing elements
    ara::core::Result<ResourceId> Insert(const CryptoMaterialContentProps& contentProps,
                                         const std::uint8_t* keyData,
                                         size_t keyDataSize,
                                         bool isReadOnly) override;
    ara::core::Result<ResourceId> DuplicateElement(ResourceId resourceId, bool isReadOnly) override;

    // Find key material (Only RO elements) ..
    ara::core::Result<const CryptoMaterialDataType> GetData(ResourceId resourceId) const override;
    ara::core::Result<ResourceId> FindPublicKey(ResourceId privKeyResourceId) const override;

    /// @brief: add a new row in ram table
    ara::core::Result<ResourceId> AllocateElement(size_t len = 0) override;

    // Modify elements (Only RW elements) ..
    ara::core::Result<void>
    SetValue(ResourceId resourceId, const std::uint8_t* v, size_t len) override;
    ara::core::Result<void> PopulateFromKeySlot(
        ResourceId resourceId,
        KeySlotIdType keySlotId,
        IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps) override;
    ara::core::Result<void> SetContentProps(ResourceId resourceId,
                                            const CryptoMaterialContentProps& props) override;

    ara::core::Result<void> CopyElement(ResourceId destResourceId,
                                        ResourceId srcResourceId) override;
    ara::core::Result<void> Clear(ResourceId resourceId) override;

    // RW / RO state handling ..
    ara::core::Result<void> MarkElementReadOnly(ResourceId resourceId) override;
    ara::core::Result<bool> IsElementReadOnly(ResourceId resourceId) const override;

    // Management operations ..
    ara::core::Result<void> IncrementRefCount(ResourceId resourceId) override;
    ara::core::Result<void> DecrementRefCount(ResourceId resourceId) override;
    ara::core::Result<std::size_t> GetPayloadCapacity(ResourceId resourceId) const override;

    // New ..
    ara::core::Result<bool> IsElementEmpty(ResourceId resourceId) const override;
    ara::core::Result<CryptoMaterialContentProps>
    GetContentProps(ResourceId resourceId) const override;

private:
    using ResourceReferenceCounterType = std::uint32_t;
    struct ResourceTableRowType
    {
        ResourceReferenceCounterType refCount{};
        CryptoMaterialContentProps contentProps{};
        IMemoryManager::MemoryHandleType data{};

        // aburdulescu: what is the meaning of this field?
        // - the size(i.e. how many bytes are set into data)
        // - or the capacity(how many bytes can be set into data)
        // I think both need to be tracked.
        std::size_t size{};

        bool readOnly{};
    };

    ara::core::Map<ResourceId, ResourceTableRowType> m_ResourceTable;

    static constexpr ResourceId MAX_ALLOWED_HANDLEID = 0x7FFF'FFFF;

    ResourceId m_runningResourceIdCounter = 0;
    ResourceId getNextFreeHandle();

    std::shared_ptr<IMemoryManager> m_pMemoryManager;
    config::IKeyManagerConfig& m_keyMConfig;
    mutable std::recursive_mutex m_mutex;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
