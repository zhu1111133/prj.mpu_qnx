/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
TEST(CrypSigEncodeMsgRecovery, EncodePrivRecoverPub)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t sigAlgId = cryptoProvider->ConvertToAlgId("SIG/RSA-2048");
    std::uint64_t recAlgId = cryptoProvider->ConvertToAlgId("REC/RSA-2048");

    auto encoder = cryptoProvider->CreateSigEncodePrivateCtx(sigAlgId);
    auto recovery = cryptoProvider->CreateMsgRecoveryPublicCtx(recAlgId);

    // CreateSigEncodePrivateCtx() will return kUnsuporrted untill a correct implementation will be available
    ASSERT_TRUE(encoder.CheckError(CryptoErrc::kUnsupported));

    // CreateMsgRecoveryPublicCtx() will return kUnsuporrted untill a correct implementation will be available
    ASSERT_TRUE(recovery.CheckError(CryptoErrc::kUnsupported));


    // Uncomment the below steps when a correct implementation will be available
    /*
        auto privateKey = util::LoadKeyFromInstance<cryp::PrivateKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_private_key");
    ASSERT_TRUE(privateKey);
    auto publicKey = util::LoadKeyFromInstance<cryp::PublicKey>(
        *cryptoProvider,
        *ksp,
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_public_key");
    ASSERT_TRUE(publicKey);

    {
        auto res = encoder->SetKey(*privateKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();

        res = recovery->SetKey(*publicKey.Value());
        ASSERT_TRUE(res) << res.Error().Message();
    }

    const std::vector<std::uint8_t> msg = {
        0x7b, 0xac, 0x2b, 0x25, 0x2d, 0xb4, 0x47, 0xaf, 0x09, 0xb6, 0x7a,
        0x55, 0xa4, 0xe9, 0x55, 0x84, 0x0a, 0xe1, 0xd6, 0x73, 0x10, 0x75,
        0xd9, 0xeb, 0x2a, 0x93, 0x75, 0x78, 0x3e, 0xd5, 0x53, 0xff,
    };

    // Sign encode message
    ReadOnlyMemRegion msgMem(msg.data(), msg.size());
    auto outSig = encoder->SignAndEncode(msgMem);
    ASSERT_TRUE(outSig) << outSig.Error().Message();
    ASSERT_NE(outSig->size(), 0);

    // Recover the message
    ReadOnlyMemRegion sigMem(reinterpret_cast<const std::uint8_t*>(outSig->data()), outSig->size());
    auto outMsg = recovery->DecodeAndVerify(sigMem);
    ASSERT_TRUE(outMsg) << outMsg.Error().Message();
    ASSERT_NE(outMsg->size(), 0);

    bool status = api::utils::bytes::eq(*outMsg, msg);
    ASSERT_TRUE(status);

    */

}

} // namespace qt
} // namespace crypto
} // namespace ara
