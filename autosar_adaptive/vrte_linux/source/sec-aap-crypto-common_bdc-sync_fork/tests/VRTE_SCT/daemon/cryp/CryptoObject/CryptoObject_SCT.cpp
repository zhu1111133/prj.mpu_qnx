#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/CryptoObject.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace svc::crypto;
using namespace api::utils;

class SctDaemonCrypCryptoObject : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::CryptoObject handler{ipc::crypto_providers::WOLFCRYPT_PROVIDER, &shm, ksp};
};

TEST_F(SctDaemonCrypCryptoObject, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypCryptoObject, SCT2_IncrementAndDecrementRefCount)
{
    const int initialRefCount = 23;

    int refCount = initialRefCount;

    EXPECT_CALL(ksp, IncrementRefCountCryptoObject)
        .WillOnce(Invoke([&refCount](ResourceId resourceId) -> core::Result<void> {
            ++refCount;
            return {};
        }));

    auto rc =
        handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectIncrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(refCount, initialRefCount + 1);

    EXPECT_CALL(ksp, DecrementRefCountCryptoObject)
        .WillOnce(Invoke([&refCount](ResourceId resourceId) -> core::Result<void> {
            --refCount;
            return {};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectDecrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(refCount, initialRefCount);
}

TEST_F(SctDaemonCrypCryptoObject, SCT3_ExportPublicly)
{
    shm.Id_3 = Serializable::kFormatDefault;

    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(
            Invoke([](ResourceId resourceId)
                       -> core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType> {
                IKeyStorageProvider::CryptoMaterialContentPropertiesType r;
                r.mObjectType = CryptoObjectType::kSignature;
                return r;
            }));

    constexpr uint8_t signature[16]{42};
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([&signature](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{signature, sizeof(signature)};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(shm.buffType.inOutSz_1, sizeof(signature));
    ASSERT_TRUE(memcmp(shm.buffType.inOut_1.data(), signature, sizeof(signature)) == 0)
        << "expected=" << bytes::toHex(signature, sizeof(signature)) << "\n"
        << "have    =" << bytes::toHex(shm.buffType.inOut_1.data(), sizeof(signature));
}

TEST_F(SctDaemonCrypCryptoObject, SCT4_Save)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectSave});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
