#include "MockKeyStorageProvider.hpp"
#include "handlers/KeyEncapsulator.hpp"
#include "providers/wolfcrypt_provider/KeyEncapsulatorImpl.hpp"
#include "util/BytesUtil.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;

class SctDaemonCrypKeyEncapsulator : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::KeyEncapsulator handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::KeyEncapsulatorImpl>(ksp),
    };
};

TEST_F(SctDaemonCrypKeyEncapsulator, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypKeyEncapsulator, SCT2_KeyEncapsulation)
{
    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kEncrypt);

    auto const pubKeyId = 1;
    shm.KeyHandleId = pubKeyId;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyEncapsulateSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const auto keyingDataId = 2;
    shm.KeyHandleId = keyingDataId;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyEncapsulateAddKeyingData});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    const std::uint64_t kdfId = 1;
    const std::vector<std::uint8_t> salt{api::utils::bytes::fromHex(
        "73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74")};

    shm.KeySz_1 = 3;
    shm.Id_1 = kdfId;

    datastore::GetInstance().Kdf.Add(kdfId);
    datastore::GetInstance().Kdf.Get(kdfId)->SetSalt(salt.data(), salt.size());
    datastore::GetInstance().Kdf.Get(kdfId)->SetAlgId(CtxAlgId::PBKDF2_SHA_224);
    datastore::GetInstance().Kdf.Get(kdfId)->SetIterations(9);
    datastore::GetInstance().Kdf.Get(kdfId)->SetKeySize(16);

    const std::vector<std::uint8_t> pubKey{api::utils::bytes::fromHex(
        "30820122300d06092a864886f70d01010105000382010f003082010a0282010100e0b14b99cd61cd3db9c20766"
        "68841324fa3174f33ce66ffd514394d34178d29a49493276b6777233e7d46a3e68bc7ca7e899e901d54f6dee07"
        "49c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a112e0eda8368e88e45efe1ce14bc6016d5263962"
        "7066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b0f74352d101292cc464a7e7861bbeb86f6df"
        "6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b5467f3ade375f802ec07293f1236efa3068"
        "bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed8330cf70595ff70b94b49907e276"
        "98a9d911f7ac0706afcb1a4a39feb38b0a80490203010001")};

    const std::vector<std::uint8_t> keyingData{
        api::utils::bytes::fromHex("823fa3ef1690aabf84b3b6d16d5d47e3")};

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&pubKey, keyingData](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            if (resourceId == pubKeyId)
            {
                return IKeyStorageProvider::CryptoMaterialDataType{pubKey.data(), pubKey.size()};
            }

            if (resourceId == keyingDataId)
            {
                return IKeyStorageProvider::CryptoMaterialDataType{keyingData.data(),
                                                                   keyingData.size()};
            }

            return IKeyStorageProvider::CryptoMaterialDataType{keyingData.data(),
                                                               keyingData.size()};
        }));

    constexpr size_t inSize = 256; // size of RSA KEY

    const uint8_t zeros[inSize]{0};
    memcpy(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyEncapsulateWrapMaterial});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros)) != 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
