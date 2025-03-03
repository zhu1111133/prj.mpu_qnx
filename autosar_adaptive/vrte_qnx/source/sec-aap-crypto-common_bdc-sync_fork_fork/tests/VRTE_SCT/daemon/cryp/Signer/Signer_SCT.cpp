#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "datastore/DataStore.hpp"
#include "handlers/Signer.hpp"
#include "providers/wolfcrypt_provider/SignerImpl.hpp"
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
using namespace api::utils;

class SctDaemonCrypSigner : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::Signer handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::SignerImpl>(ksp,
                                                                    CtxAlgId::RSASSA_PSS_RSA_2048)};
};

static const std::vector<std::uint8_t> kKey{api::utils::bytes::fromHex(
    "308204a40201000282010100e0b14b99cd61cd3db9c2073938841324fa3174f33ce39ffd514394d34178d29a494932"
    "76b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae43df88eb563f6db137a9f6b175a"
    "112e0eda8368e88e45efe1ce14bc6016d52639627033af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b"
    "0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c44c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b546"
    "7f3ade375f802ec07293f1236efa3068bc91b158551c875c4dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed"
    "8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a80490203010001028201001dbca92e42"
    "45c2d57bfba76210cc06029b502753b7c821a32b799fbd33c98b49db10226b1eac0143c8574ef652833b96374d034e"
    "f84daa5559c693f3f028d49716b82e87a3f682f25424563bd9409dcf9d08110500f73f74076f28e75e0199b1f29fa2"
    "f70b9a31190dec54e872a740e7a1b1e38c3d11bca8267deb842cef4262237ac875725068f32563b478aca8d6a99f34"
    "cb8876b97145b2e8529ec8adea83ead4ec63e3ff2d17a2ffefb05c902ca7a92138378c89f75c928fc4f0707e43487a"
    "4f47df70cae87e24272c136d3e98cf59073d41a3d038857d073d8b4d2c27b8f0ea6bfa50d263091a4a18c63f446bc9"
    "a61e8c4a688347b2435ec8e72eddaea702818100ea758d47882feccf4826a11d4e808fa02138144caf142e3591d7e2"
    "5c91b8dec869145dd9ce604bdaad61a9d5b59f34ab151741638730ecc38df0711dfa70da6cb58ddba0bae1fa3561f2"
    "f20ae3a85a711a05828288109eb69b1226b12f057c5e554ad041539df3b5558d59c062a5f22f47c9bc9796a0c604e2"
    "f936fa5fb3b8db02818100f55608a0bbf228a3cac2075fcd51cee8dd77fe482592b5bc43052d21f2a585a9e132c4d2"
    "f8c31b9983c56aea0ee6065c2b7dba1b9e4c0b25c258c0ba29f9a20d832d8140c131778f7a5371cc8d02ea0b0827fa"
    "9e48b890446289fb9dc298b0e1126047d25e68b603e6c7b47070847dc829e431ba4b46f5b0ae47a9f54c6df2ab0281"
    "8100e3e023f53c5f6029c2f590a85c5145c71c22565085e5f657a8ad8bdbeee220dde68b9e0000bec55b0023291f86"
    "4bfbb3c032feedce4af603c72407bd5c596d62353f705492eee9f212863f4be8230bec5b9f394ec7126840110e1e3f"
    "1df5960055a3c62f8826bfe4e206e551c04f8bc8fa5c1009c1a3f7726e6c4c4c22d219fb02818100c1f40120295599"
    "615bf326e74b27a8bf1a01c9777a14d10e03a1fcfb409c30de8f9f77e11def093bc51bf69911ac324cfda908cfbac6"
    "7d6d9d8692deda3e5b29f991a9046b7753012001060f634f717dc535ee00e296de9ee1941a52af14863379569a912a"
    "47f7d57fc653d52c6ee20db3688f13ab5d6ef0fde6f3eb543ffbbf02818015db5a4df68597f27d1b85a9a580797e5d"
    "a9f4c8cab81acf444b7b7bfe455f3cae97b82b99375cd994100e816b6ef033cdd87dcf12e215fe6a9ea3bb51572b52"
    "f82db695950f605e0aff91477003e4f4b7d8717327282bb69b691cf10f8adba8c751f008e5a8f77c6a49f0160cd6fe"
    "9571cf5ff90d144543aa3cce2c907a3e12")};

static const auto kHashedMsg = bytes::fromHex("f5d30e60d87452d902dd03a5fd530b3e60fe22d5");

static const auto kMsg = bytes::fromHex(
    "f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be"
    "3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e"
    "9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813");

static const std::uint8_t kZeros[256]{0};

TEST_F(SctDaemonCrypSigner, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypSigner, SCT2_Sign)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider= ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    shm.buffType.inOutSz_1 = kMsg.size();
    memcpy(shm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());

    memcpy(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Sign});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

TEST_F(SctDaemonCrypSigner, SCT3_SignPreHashedWithValue)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider= ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    shm.KeyHandleId = 1;
    shm.buffType.inOutSz_1 = kHashedMsg.size();
    memcpy(shm.buffType.inOut_1.data(), kHashedMsg.data(), kHashedMsg.size());

    memcpy(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SignPreHashedWithHashValue});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypSigner, SCT4_SignPreHashedWithHashCtx)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider= ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const std::uint64_t hashId = 1;
    datastore::GetInstance().HashFunc.Add(hashId);
    datastore::GetInstance().HashFunc.Get(hashId)->SetDigest(kHashedMsg);

    shm.KeyHandleId = 3;
    shm.Id_1 = hashId;

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SignPreHashedWithHashCtx});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
