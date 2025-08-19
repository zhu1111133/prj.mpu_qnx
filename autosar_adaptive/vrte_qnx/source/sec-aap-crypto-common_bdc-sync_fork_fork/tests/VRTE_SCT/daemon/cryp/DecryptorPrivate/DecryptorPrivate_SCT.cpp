#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/DecryptorPrivate.hpp"
#include "providers/wolfcrypt_provider/DecryptorPrivateImpl.hpp"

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
    "308204a50201000282010100e0b14b99cd61cd3db9c2076668841324fa3174f33ce66ffd514394d34178d29a494932"
    "76b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a"
    "112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b"
    "0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b546"
    "7f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed"
    "8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a80490203010001028201001dbca92e42"
    "45c2d57bfba76210cc06029b502753b7c821a32b799fbd33c98b49db10226b1eac0143c8574ef652833b96374d034e"
    "f84daa5559c693f3f028d49716b82e87a3f682f25424563bd9409dcf9d08110500f73f74076f28e75e0199b1f29fa2"
    "f70b9a31190dec54e872a740e7a1b1e38c3d11bca8267deb842cef4262237ac875725068f32563b478aca8d6a99f34"
    "cb8876b97145b2e8529ec8adea83ead4ec63e3ff2d17a2ffefb05c902ca7a92168378c89f75c928fc4f0707e43487a"
    "4f47df70cae87e24272c136d3e98cf59066d41a3d038857d073d8b4d2c27b8f0ea6bfa50d263091a4a18c63f446bc9"
    "a61e8c4a688347b2435ec8e72eddaea702818100f55608a0bbf228a3cac2075fcd51cee8dd66fe482592b5bc43052d"
    "21f2a585a9e662c4d2f8c31b9983c56aea0ee6065c2b7dba1b9e4c0b25c258c0ba29f9a20d832d8140c131778f7a53"
    "71cc8d02ea0b0827fa9e48b890446289fb9dc266b0e1126047d25e68b603e6c7b47070847dc829e431ba4b46f5b0ae"
    "47a9f54c6df2ab02818100ea758d47882feccf4826a11d4e808fa02138144caf142e3591d7e25c91b8dec869145dd9"
    "ce604bdaad61a9d5b59f34ab151741638730ecc38df0711dfa70da6cb58ddba0bae1fa3561f2f20ae3a85a711a0582"
    "8288109eb69b1226b12f057c5e554ad041539df3b5558d59c062a5f22f47c9bc9796a0c604e2f936fa5fb3b8db0281"
    "8100c1f40120295599615bf326e74b27a8bf1a01c9777a14d10e03a1fcfb409c30de8f9f77e11dff093bc51bf69911"
    "ac324cfda908cfbac67d6d9d8692deda3e5b29f991a9046b7753012001060f634f717dc535ee00e296de9ee1941a52"
    "af14863379569a912a47f7d57fc653d52c6ee20db3688f13ab5d6ef0fde6f3eb543ffbbf02818100e3e066f53c5f60"
    "29c2f590a85c5145c71c22565085e5f657a8ad8bdbeee220dde68b9e0000bec55b0023291f864bfbb3c066feedce4a"
    "f603c72407bd5c596d62353f705492eee9f212863f4be8230bec5b9f394ec7126840110e1e3f1df5960055a3c62f88"
    "26bfe4e206e551c04f8bc8fa5c1009c1a3f7726e6c4c4c22d219fb02818100de771ad9f8e5eeaf72e8328735c2ea5e"
    "0c40a6aadc8b1a598537a96eb108c00caaf7e7ec1ab95c7d42464cca239be9724923486380705bd3cd99bc43862e97"
    "eca4e91decad472721cd468e66babac4e288199633879c14b477c28ab7b8a2086d1ee99b22498661623c0a0933c827"
    "7541dac29788c7cdb28de686a227e3bed40c");

}

class SctDaemonCrypDecryptorPrivate : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::DecryptorPrivate handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::DecryptorPrivateImpl>(ksp),
    };
};

TEST_F(SctDaemonCrypDecryptorPrivate, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GeneratePrivateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypDecryptorPrivate, SCT1_SetKeyAndDecrypt)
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

    const auto ciphertext = bytes::fromHex(
        "00C208427286694544C0D09F23B27A2627B9402ECD2502A4DE2FF75E4432B7F69506031A60624F5252E0A4791F"
        "C962CF9EAAF2EF3E3AC5556C22AC6D7B6A625DDF53B6B53FE4581A278284420E443511F584982D263924144B03"
        "BDFDB6CD1A5D3BD60C44B3A9F7469D052C116CF418133B2EAEFB723BD7653F8ED299FCA749AE6A69544A227B95"
        "9514E95C89E0AEEA5A262AE88B03F4FA2C4B51F9C704311253A4FF60AD28DA6E81445771CAD78DD8C2A5334F68"
        "1F9D184289F468B34AED421AE173C296F47110192A4397B9A2A9414526FE3ECD76A0D2EAD473E77F43BF3F47F9"
        "4E18D0A2119F24778130988DF42CF04E3BF6208E7BDBC6C79394C90B43C1E7");

    // set input size
    memcpy(shm.buffType.inOut_1.data(), ciphertext.data(), ciphertext.size());
    shm.buffType.inOutSz_1 = ciphertext.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlock});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const auto expectedPlaintext = bytes::fromHex(
        "73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f"
        "968268ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c297"
        "0728029304f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e00560"
        "04c00560043002e0031003100320032003300330034003400350035003600360037003700380038308201bc060"
        "92a864886f70d010701a08201ad048201a930820");

    ASSERT_TRUE(bytes::eq(shm.buffType.inOut_2.data(),
                          shm.buffType.inOutSz_2,
                          expectedPlaintext.data(),
                          expectedPlaintext.size()));
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
