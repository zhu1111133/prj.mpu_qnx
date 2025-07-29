#include "QT_Utils.hpp"
#include "deps/json.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

/*
| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "wolfssl"
|   C2) StringView = "SIG/RSA-2048"
|   C3) :ref:`KeyData-50`
|   C4) :ref:`KeyData-48`
|   C5) :ref:`KeyData-51`
|   C6) ReadOnlyMemRegion message = "msg"
|   C7) ReadOnlyMemRegion empty = ""
|   C8) ReadOnlyMemRegion expectedEncodedMsg
"9526cd4e364249ee2a666cfecc41d5c25cfd1091f43474a04dd6497434f1800c679882e7d2144f83d575b3c1ba534694a19e6cf665535f8226d181cf61da2a48be83f7e65e838b6ff6adbfb7e2a60fd640703a873c0d81627b61f5e79317bf35ed8ff631c5fa264d7d6a2c9b3a0170e554d6282236c03ed85d08d7b3b0d33c8d85685e44ecccc579f0745c61f2f92f4402bdfe47f9e6e912e46444f7e7ee3a4298ca9409163c2f778de77c586573b4e296253db9a0c585ccc84a629302cf386258f3c5efd46d0dfb7a231e64417150cdbc3825b2f6ffadc88aecd04fdf2c0700d8c12b9235c986c7f2c86eace9d4aeec2c7b6b376e47faca0f338dc7d9255efc"
|   C9) std::size_t validSize = 240;
*/
using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{
// C1
const ara::core::InstanceSpecifier kC1InstanceSpecifier{"wolfssl"};
// C2
#define C2ALGID "SIG/RSA-2048"
// C3
const std::string kC3keyDataFile = "import_data/txt/cmac_aes_128.txt";
// C4
const std::string kC4keyDataFile = "import_data/txt/cmac_aes_128.txt";
// C5
const std::string kC5keyDataFile = "import_data/txt/cmac_aes_128.txt";
// C6
const std::vector<std::uint8_t> kC6Message{api::utils::bytes::fromHex("msg")};
// C7
ReadOnlyMemRegion kc7emptyMemRegion{};
// C8
const std::vector<std::uint8_t> kC8ExpectedEncMsg{api::utils::bytes::fromHex(
    "9526cd4e364249ee2a666cfecc41d5c25cfd1091f43474a04dd6497434f1800c679882e7d2144f83d575b3c1ba5346"
    "94a19e6cf665535f8226d181cf61da2a48be83f7e65e838b6ff6adbfb7e2a60fd640703a873c0d81627b61f5e79317"
    "bf35ed8ff631c5fa264d7d6a2c9b3a0170e554d6282236c03ed85d08d7b3b0d33c8d85685e44ecccc579f0745c61f2"
    "f92f4402bdfe47f9e6e912e46444f7e7ee3a4298ca9409163c2f778de77c586573b4e296253db9a0c585ccc84a6293"
    "02cf386258f3c5efd46d0dfb7a231e64417150cdbc3825b2f6ffadc88aecd04fdf2c0700d8c12b9235c986c7f2c86e"
    "ace9d4aeec2c7b6b376e47faca0f338dc7d9255efc")};
// C9
const std::size_t kC9validSize = 240;

// Tests are disabled due to missing/incorrect implementation.
// A new feature will be created to cover the above.

TEST(SigEncode, DISABLED_QT_1)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctxRes = provider->CreateSigEncodePrivateCtx(algId);
    ASSERT_TRUE(ctxRes.HasValue());
    auto& ctx = ctxRes.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto privKeyUsageViolation =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC4keyDataFile);
    ASSERT_TRUE(privKeyUsageViolation);
    ASSERT_TRUE(privKeyUsageViolation.HasValue());

    //[TS4]
    auto setKeyRes = ctx->SetKey(*privKeyUsageViolation.Value());
    ASSERT_FALSE(setKeyRes);
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    //[TS5]
    auto privKeyIncompatibleObject =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC5keyDataFile);
    ASSERT_TRUE(privKeyIncompatibleObject);
    ASSERT_TRUE(privKeyIncompatibleObject.HasValue());

    //[TS6]
    setKeyRes = ctx->SetKey(*privKeyIncompatibleObject.Value());
    ASSERT_FALSE(setKeyRes);
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(SigEncode, DISABLED_QT_2)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctxRes = provider->CreateSigEncodePrivateCtx(algId);
    ASSERT_TRUE(ctxRes.HasValue());
    auto& ctx = ctxRes.Value();

    //[TS3]
    auto sigEncodeRes = ctx->SignAndEncode(kC6Message);
    ASSERT_FALSE(sigEncodeRes);
    ASSERT_TRUE(sigEncodeRes.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    //[TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto privKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC3keyDataFile);
    ASSERT_TRUE(privKey);
    ASSERT_TRUE(privKey.HasValue());

    //[TS5]
    auto setKeyRes = ctx->SetKey(*privKey.Value());
    ASSERT_TRUE(setKeyRes.HasValue());

    //[TS6]
    sigEncodeRes = ctx->SignAndEncode(kc7emptyMemRegion);
    ASSERT_FALSE(sigEncodeRes);
    ASSERT_TRUE(sigEncodeRes.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST(SigEncode, DISABLED_QT_3)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(C2ALGID);
    ASSERT_NE(algId, kAlgIdUndefined);

    //[TS3]
    auto ctxRes = provider->CreateSigEncodePrivateCtx(algId);
    ASSERT_TRUE(ctxRes.HasValue());
    auto& ctx = ctxRes.Value();

    //[TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto privKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*provider, *ksp, kC3keyDataFile);
    ASSERT_TRUE(privKey);
    ASSERT_TRUE(privKey.HasValue());

    //[TS5]
    auto setKeyRes = ctx->SetKey(*privKey.Value());
    ASSERT_TRUE(setKeyRes.HasValue());

    //[TS6]
    auto sigEncodeRes = ctx->SignAndEncode(kC6Message);
    ASSERT_TRUE(sigEncodeRes.HasValue());

    //[TS7]
    ASSERT_TRUE(bytes::eq(sigEncodeRes.Value(), kC8ExpectedEncMsg));

    //[TS8]
    auto resExtService = ctx->GetExtensionService();
    ASSERT_NE(nullptr, resExtService);

    //[TS9]
    ASSERT_EQ(ctx->GetMaxInputSize(), kC9validSize);

    //[TS10]
    ASSERT_EQ(ctx->GetMaxOutputSize(), kC9validSize);

    //[TS11]
    auto resReset = ctx->Reset();
    ASSERT_TRUE(resReset);
    ASSERT_FALSE(ctx->IsInitialized());
}

} // namespace qt
} // namespace crypto
} // namespace ara
