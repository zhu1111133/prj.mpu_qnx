#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "handlers/BlockCipher.hpp"
#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace svc::crypto;

namespace
{

constexpr uint8_t kKey[16]{42};

}

class SctDaemonCrypBlockCipher : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;

    handlers::BlockCipher handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::BlockCipherImpl>(ksp),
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

TEST_F(SctDaemonCrypBlockCipher, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypBlockCipher, SCT4_EncryptBlocks)
{
    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kEncrypt);

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    constexpr size_t inSize = 64;

    const uint8_t blocks[inSize]{1};
    shm.buffType.inOutSz_1 = inSize;
    memcpy(shm.buffType.inOut_1.data(), &blocks, inSize);

    const uint8_t zeros[inSize]{0};
    shm.buffType.inOutSz_2 = inSize;
    memcpy(shm.buffType.inOut_2.data(), &zeros, inSize);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(shm.buffType.inOutSz_2, inSize);
    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &zeros, inSize) != 0);
}

TEST_F(SctDaemonCrypBlockCipher, SCT5_DecryptBlocks)
{
    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kDecrypt);

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    constexpr size_t inSize = 64;

    const uint8_t blocks[inSize]{1};
    shm.buffType.inOutSz_1 = inSize;
    memcpy(shm.buffType.inOut_1.data(), &blocks, inSize);

    const uint8_t zeros[inSize]{0};
    shm.buffType.inOutSz_2 = inSize;
    memcpy(shm.buffType.inOut_2.data(), &zeros, inSize);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(shm.buffType.inOutSz_2, inSize);
    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &zeros, inSize) != 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
