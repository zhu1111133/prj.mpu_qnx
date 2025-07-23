#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/EncryptorPublic.hpp"
#include "providers/wolfcrypt_provider/EncryptorPublicImpl.hpp"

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
const auto kKey = bytes::fromHex(
    "30820122300d06092a864886f70d01010105000382010f003082010a0282010100e0b14b99cd61cd3db9c207666884"
    "1324fa3174f33ce66ffd514394d34178d29a49493276b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48d"
    "df68685867ee2ae66df88eb563f6db137a9f6b175a112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c7"
    "2f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c"
    "565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b5467f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0"
    "a9d6fa321bf9421f08deac910e35c1c28549ee8eed8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a"
    "39feb38b0a80490203010001");
}

class SctDaemonCrypEncryptorPublic : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::EncryptorPublic handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::EncryptorPublicImpl>(ksp),
    };
};

TEST_F(SctDaemonCrypEncryptorPublic, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypEncryptorPublic, SCT2_SetKeyAndEncrypt)
{
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
            }));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    // with padding
    shm.flag_1 = true;

    // set input size
    shm.buffType.inOutSz_1 = 200;

    constexpr size_t outSize = 256;

    // reset output buf
    const uint8_t zeros[outSize]{0};
    memcpy(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlock});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_EQ(shm.buffType.inOutSz_2, outSize);
    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros)) != 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
