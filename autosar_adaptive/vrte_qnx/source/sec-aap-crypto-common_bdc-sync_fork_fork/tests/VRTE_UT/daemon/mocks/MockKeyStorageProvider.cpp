#include "MockKeyStorageProvider.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
MockKeyStorageProvider::MockKeyStorageProvider()
{
    // set default return values

    ON_CALL(*this, GetCryptoObjectData)
        .WillByDefault(Return(core::Result<const CryptoMaterialDataType>::FromValue()));
    ON_CALL(*this, InsertCryptoObject).WillByDefault(Return(core::Result<ResourceId>::FromValue()));
    ON_CALL(*this, DecrementRefCountCryptoObject)
        .WillByDefault(Return(core::Result<void>::FromValue()));
    ON_CALL(*this, GetCryptoObjectContentProps)
        .WillByDefault(Return(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));
    ON_CALL(*this, GetIOInterfaceContentProps)
        .WillByDefault(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));
    ON_CALL(*this, IsIOInterfaceValid)
        .WillByDefault(Return(ara::core::Result<bool>::FromValue(true)));
    ON_CALL(*this, LoadFromIOInterface)
        .WillByDefault(Return(core::Result<CryptoObjectHandleType>::FromValue()));
    ON_CALL(*this, ExportCryptoObject)
        .WillByDefault(Return(core::Result<core::Vector<core::Byte>>::FromValue()));
    ON_CALL(*this, FindPublicKey).WillByDefault(Return(core::Result<ResourceId>::FromValue()));
    ON_CALL(*this, ClearKeySlot).WillByDefault(Return(core::Result<void>::FromValue()));
}

MockKeyStorageProvider::~MockKeyStorageProvider() = default;
} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
