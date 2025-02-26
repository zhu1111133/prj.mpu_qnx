#include "BytesUtil.hpp"
#include "ara/core/initialization.h"
#include "ara/core/string_view.h"
#include "ara/crypto/common/entry_point.h"
#include "assert.hpp"

namespace ara
{
namespace crypto
{

namespace
{

using namespace api::utils;

// Test vectors: https://datatracker.ietf.org/doc/html/rfc8032#section-7.3, TEST abc
void RunTest()
{
    const auto message = bytes::fromHex("616263");

    const auto signature = bytes::fromHex(
        "98a70222f0b8121aa9d30f813d683f80"
        "9e462b469c7ff87639499bb94e6dae41"
        "31f85042463c2a355a2003d062adf5aa"
        "a10b8c61e636062aaad11c2a26083406");

    auto ksp = LoadKeyStorageProvider();
    ASSERT(ksp != nullptr);

    auto ksIpec = core::InstanceSpecifier{"UCM/Key"};
    auto ks = ksp->LoadKeySlot(ksIpec);
    if (!ks)
    {
        printf("error: %s\n", ks.Error().Message().data());
    }
    ASSERT(ks.HasValue());
    ASSERT(ks->get() != nullptr);

    auto ioi = ks.Value()->Open();
    if (!ioi)
    {
        printf("error: %s\n", ioi.Error().Message().data());
    }
    ASSERT(ioi.HasValue());
    ASSERT(ioi->get() != nullptr);

    const core::InstanceSpecifier cpIspec{"CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"};

    auto cp = LoadCryptoProvider(cpIspec);
    ASSERT(cp != nullptr);

    auto key = cp->LoadPublicKey(*ioi.Value());
    if (!key)
    {
        printf("error: %s\n", key.Error().Message().data());
    }
    ASSERT(key.HasValue());
    ASSERT(key->get() != nullptr);

    const auto hashCtxAlgId = cp->ConvertToAlgId("SHA-512");

    auto hashCtx = cp->CreateHashFunctionCtx(hashCtxAlgId);
    if (!hashCtx)
    {
        printf("error: %s\n", hashCtx.Error().Message().data());
    }
    ASSERT(hashCtx.HasValue());
    ASSERT(hashCtx->get() != nullptr);

    // hash start
    {
        auto res = hashCtx.Value()->Start();
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
    }

    // hash update
    {
        auto res = hashCtx.Value()->Update(message);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
    }

    core::Vector<uint8_t> messageDigest{};
    messageDigest.resize(hashCtx.Value()->GetDigestService()->GetDigestSize());

    // hash finish
    {
        auto res = hashCtx.Value()->Finish(messageDigest);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
    }

    // hash get digest
    {
        auto res = hashCtx.Value()->GetDigest(messageDigest);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
    }

    const auto verifierCtxAlgId = cp->ConvertToAlgId("EDDSA/ED25519");

    auto verifierCtx = cp->CreateVerifierPublicCtx(verifierCtxAlgId);
    if (!verifierCtx)
    {
        printf("error: %s\n", verifierCtx.Error().Message().data());
    }
    ASSERT(verifierCtx.HasValue());
    ASSERT(verifierCtx->get() != nullptr);

    // verifier set key
    {
        auto res = verifierCtx.Value()->SetKey(*key.Value());
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
    }

    // create signture object
    cryp::Signature::Uptrc signatureObj{};
    {
        auto res = cp->CreateSignature(verifierCtxAlgId, signature, *key.Value());
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
        signatureObj = std::move(res).Value();
    }

    // VerifyPreHashed hash ctx + signature value
    {
        auto res = verifierCtx.Value()->VerifyPrehashed(*hashCtx.Value(), signature);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
        ASSERT(*res);
    }

    // VerifyPreHashed hash ctx + signature object
    {
        auto res = verifierCtx.Value()->VerifyPrehashed(*hashCtx.Value(), *signatureObj);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
        ASSERT(*res);
    }

    // VerifyPreHashed hash value + signature object
    {
        auto res = verifierCtx.Value()->VerifyPrehashed(hashCtxAlgId, messageDigest, *signatureObj);
        if (!res)
        {
            printf("error: %s\n", res.Error().Message().data());
        }
        ASSERT(res.HasValue());
        ASSERT(*res);
    }
}

} // namespace

} // namespace crypto
} // namespace ara

int main()
{
    // init
    {
        auto res = ara::core::Initialize();
        if (!res)
        {
            printf("error: ara::core::Initialize() failed: %s\n", res.Error().Message().data());
            return 1;
        }
    }

    ara::crypto::RunTest();

    ara::core::Deinitialize();

    return 0;
}
