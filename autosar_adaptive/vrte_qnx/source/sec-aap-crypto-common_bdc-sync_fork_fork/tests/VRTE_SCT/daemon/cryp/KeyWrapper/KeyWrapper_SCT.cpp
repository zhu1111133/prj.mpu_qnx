#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/KeyWrapper.hpp"
#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"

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

class SctDaemonCrypKeyWrapper : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    datastore::keywrapper::DataWrapper::Sptr dw{
        std::make_shared<datastore::keywrapper::DataWrapper>()};

    handlers::KeyWrapper handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::KeyWrapperImpl>(dw, ksp),
    };
};

TEST_F(SctDaemonCrypKeyWrapper, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypKeyWrapper, SCT2_Wrap)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    constexpr uint32_t kekId = 1;
    constexpr uint32_t keyId = 2;

    shm.KeyHandleId = kekId;
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.KeyHandleId = keyId;

    const auto kek = bytes::fromHex("000102030405060708090A0B0C0D0E0F");
    const auto key = bytes::fromHex("00112233445566778899AABBCCDDEEFF");

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([&kek, &key](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                if (resourceId == kekId)
                {
                    return IKeyStorageProvider::CryptoMaterialDataType{kek.data(), kek.size()};
                }
                if (resourceId == keyId)
                {
                    return IKeyStorageProvider::CryptoMaterialDataType{key.data(), key.size()};
                }
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kRuntimeFault);
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyWrap});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const auto expected = bytes::fromHex("1FA68B0A8112B447AEF34BD8FB5A7B829D3E862371D2CFE5");

    ASSERT_EQ(shm.buffType.inOutSz_2, expected.size());
    ASSERT_TRUE(bytes::eq(shm.buffType.inOut_2.data(),
                          shm.buffType.inOutSz_2,
                          expected.data(),
                          expected.size()))
        << "expected = " << bytes::toHex(expected) << "\n"
        << "actual   = " << bytes::toHex(shm.buffType.inOut_2.data(), shm.buffType.inOutSz_2);
}

TEST_F(SctDaemonCrypKeyWrapper, SCT3_Unwrap)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    for (auto reqId: std::vector<ipc::ReqID>{ipc::ReqID::KeyUnwrap, ipc::ReqID::KeyUnwrapSeed})
    {
        const auto kek = bytes::fromHex("000102030405060708090A0B0C0D0E0F");
        EXPECT_CALL(ksp, GetCryptoObjectData)
            .WillRepeatedly(
                Invoke([&kek](ResourceId resourceId)
                           -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                    return IKeyStorageProvider::CryptoMaterialDataType{kek.data(), kek.size()};
                }));

        const auto input = bytes::fromHex("1FA68B0A8112B447AEF34BD8FB5A7B829D3E862371D2CFE5");
        shm.buffType.inOutSz_1 = input.size();
        memcpy(shm.buffType.inOut_1.data(), input.data(), input.size());

        // set alg id
        shm.Id_1 = KeyAlgId::kAes128;

        std::vector<uint8_t> output;
        EXPECT_CALL(ksp, InsertCryptoObject)
            .WillRepeatedly(Invoke(
                [&output](
                    const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                    const std::uint8_t* keyData,
                    size_t keyDataSize = 0) -> core::Result<ResourceId> {
                    output.assign(keyData, keyData + keyDataSize);
                    return {0};
                }));

        rc = handler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << ipc::ReqID_toString(reqId);
        ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
            << ipc::ReqID_toString(reqId) << ": " << MakeErrorCode(shm.ErrorCode, 0);

        const auto expected = bytes::fromHex("00112233445566778899AABBCCDDEEFF");

        ASSERT_EQ(output.size(), expected.size()) << ipc::ReqID_toString(reqId);
        ASSERT_TRUE(bytes::eq(output, expected)) << ipc::ReqID_toString(reqId) << ":\n "
                                                 << "expected = " << bytes::toHex(expected) << "\n"
                                                 << "actual   = " << bytes::toHex(output);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
