#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "ara/crypto/common/uuid.h"
#include "datastore/DataStore.hpp"
#include "datastore/Kdf.hpp"
#include "datastore/KeyWrapper.hpp"
#include "handlers/CryptoProvider.hpp"
#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"
#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"
#include "providers/wolfcrypt_provider/MacImpl.hpp"
#include "providers/wolfcrypt_provider/RngImpl.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/UUID.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"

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

namespace
{
constexpr uint8_t kKey[16]{42};
}

class SctDaemonCrypCryptoProvider : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::CryptoProvider handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::CryptoProviderImpl>(ksp),
    };

    void SetUp() override
    {
        EXPECT_CALL(ksp, GetCryptoObjectData)
            .WillRepeatedly(
                Invoke([](ResourceId resourceId)
                           -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                    return IKeyStorageProvider::CryptoMaterialDataType{kKey, sizeof(kKey)};
                }));
    }
};

TEST_F(SctDaemonCrypCryptoProvider, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacGetSignature});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT2_GenerateSignature)
{
    constexpr size_t inSize = 64;

    const uint8_t sign[inSize]{1};
    shm.buffType.inOutSz_1 = inSize;
    memcpy(shm.buffType.inOut_1.data(), sign, inSize);

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SignatureGenerate});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT3_CreateHashDigest)
{
    shm.Id_1 = CtxAlgId::SHA_256;

    constexpr size_t inSize = 256;

    const uint8_t v[inSize]{1};
    shm.buffType.inOutSz_1 = inSize;
    memcpy(shm.buffType.inOut_1.data(), v, inSize);

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CreateHashDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}
TEST_F(SctDaemonCrypCryptoProvider, SCT4_GeneratePrivateKey)
{
    shm.Id_1 = KeyAlgId::kRsa2048;
    shm.KeySz_1 = 256;

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GeneratePrivateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT5_GenerateSeed)
{
    shm.Id_1 = KeyAlgId::kAes128;
    shm.KeySz_1 = 256;

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT6_GenerateSymmKey)
{
    shm.Id_1 = KeyAlgId::kAes128;
    shm.KeySz_1 = 256;

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateSymmetricKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT7_AllocateVolatileContainer)
{
    EXPECT_CALL(ksp, AllocVolatileContainer)
        .WillOnce(Return(ara::core::Result<IOInterfaceHandleType>::FromValue()));

    auto rc =
        handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoProviderAllocateContainer});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT8_LoadObject)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoProviderLoadObject});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT9_ImportSecuredObject)
{
    const auto data = bytes::fromHex(
        "816994a494da3f8fbde481ba2a3c482a984779bde42e25e034445804048426dc9ce8930e9c78825de9e4caca9d"
        "ccd4cd965c8922460392841064b25bf29500cf64aa5adaf02c24b398f555e61a458cf5");

    shm.buffType.inOutSz_1 = data.size();
    memcpy(shm.buffType.inOut_1.data(), data.data(), data.size());

    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType> {
                IKeyStorageProvider::CryptoMaterialContentPropertiesType r;
                r.mContentAllowedUsage = kAllowKeyImporting;
                return r;
            }));

    const auto masterKey = bytes::fromHex("000102030405060708090a0b0c0d0e0f");
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([&masterKey](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{masterKey.data(), masterKey.size()};
        }));

    const uint64_t symmetricWrapperCtxId = 23;
    shm.Id_2 = symmetricWrapperCtxId;

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ImportPrivateObject});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypCryptoProvider, SCT10_ExportSecuredObjectFromCO)
{
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType> {
                IKeyStorageProvider::CryptoMaterialContentPropertiesType r;
                r.mContentAllowedUsage = kAllowKeyExporting;
                return r;
            }));

    const uint64_t symmetricWrapperCtxId = 23;
    shm.Id_2 = symmetricWrapperCtxId;

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    EXPECT_CALL(ksp, ExportCryptoObject)
        .WillOnce(Invoke([]() -> core::Result<core::Vector<core::Byte>> {
            uint8_t v[] = {1, 2, 3, 4, 5, 6, 7};
            core::Vector<core::Byte> r;
            r.assign((core::Byte*)v, (core::Byte*)v + sizeof(v));
            return r;
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPrivateCryptoObject});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypCryptoProvider, SCT11_ExportSecuredObjectFromIOI)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPrivateIOInterface});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kUnsupported);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT12_ImportPublicObject)
{
    constexpr size_t inSize = 256;

    const uint8_t v[inSize]{1};
    shm.buffType.inOutSz_1 = inSize;
    memcpy(shm.buffType.inOut_1.data(), v, inSize);

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ImportPublicObject});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(SctDaemonCrypCryptoProvider, SCT13_ExportPublicObject)
{
    core::Vector<core::Byte> result;
    result.resize(16);

    EXPECT_CALL(ksp, ExportFromIOInterface)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(result)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicObject});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypCryptoProvider, SCT14_SheLoadKey)
{
    const auto input = bytes::fromHex(
        "00000000000000000000000000000141"                                 // M1
        "2b111e2d93f486566bcbba1d7f7a9797c94643b050fc5d4d7de14cff682203c3" // M2
        "b9d745e5ace7d41860bc63c2b9f5bb46"                                 // M3
    );
    ASSERT_EQ(input.size(), 64);

    const auto authKey = bytes::fromHex("000102030405060708090a0b0c0d0e0f");

    constexpr uint64_t symmetricWrapperCtxId = 23;
    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    constexpr uint32_t symmetricWrapperKeyId = 1;
    datastore::GetInstance().KeyWrapper.Get(symmetricWrapperCtxId)->SetKey(symmetricWrapperKeyId);

    constexpr IOIHandle ioiHandle = 2;

    shm.buffType.inOutSz_1 = input.size();
    memcpy(shm.buffType.inOut_1.data(), input.data(), input.size());

    shm.Id_2 = symmetricWrapperCtxId;
    shm.KeyHandleId = ioiHandle;

    std::unordered_map<uint32_t, std::vector<uint8_t>> kspMap;
    uint32_t kspCounter = 500;

    EXPECT_CALL(ksp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&kspMap, &kspCounter](
                       const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize = 0) -> core::Result<ResourceId> {
                std::vector<uint8_t> data;
                data.assign(keyData, keyData + keyDataSize);
                ++kspCounter;
                kspMap.insert({kspCounter, data});
                return {kspCounter};
            }));

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&kspMap, &authKey](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            if (resourceId == symmetricWrapperKeyId)
            {
                return IKeyStorageProvider::CryptoMaterialDataType{authKey.data(), authKey.size()};
            }
            auto it = kspMap.find(resourceId);
            if (it == kspMap.end())
            {
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kUnreservedResource);
            }
            return IKeyStorageProvider::CryptoMaterialDataType{it->second.data(),
                                                               it->second.size()};
        }));

    CryptoObjectHandleType newKeyHandle = 0;

    EXPECT_CALL(ksp, SetIOInterfaceData)
        .WillRepeatedly(
            Invoke([&kspCounter, &kspMap, &newKeyHandle](
                       IOInterfaceHandleType& ioi,
                       const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       IKeyStorageProvider::CryptoMaterialDataType data) -> core::Result<void> {
                std::vector<uint8_t> d;
                d.assign(data.begin(), data.end());
                ++kspCounter;
                kspMap.insert({kspCounter, d});
                newKeyHandle = kspCounter;
                return {};
            }));

    EXPECT_CALL(ksp, LoadFromIOInterface)
        .WillRepeatedly(Invoke(
            [&newKeyHandle](const IOInterfaceHandleType& ioi,
                            CryptoObjectType expectedType) -> core::Result<CryptoObjectHandleType> {
                if (ioi.Id == ioiHandle)
                    return newKeyHandle;
                return core::Result<CryptoObjectHandleType>::FromError(
                    CryptoErrc::kUnreservedResource);
            }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SHE_LOAD_KEY});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    const auto expectedOutput = bytes::fromHex(
        "00000000000000000000000000000141b472e8d8727d70d57295e74849a27917" // M4
        "820d8d95dc11b4668878160cb2a4e23e"                                 // M5
    );
    ASSERT_EQ(expectedOutput.size(), 48);

    ASSERT_TRUE(bytes::eq(shm.buffType.inOut_2.data(),
                          shm.buffType.inOutSz_2,
                          expectedOutput.data(),
                          expectedOutput.size()));
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
