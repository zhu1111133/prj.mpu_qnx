#include "MacImpl.hpp"

#include "IpcCommonTypes.hpp"
#include "SafeMemFunctions.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
MacImpl::MacImpl(keystore::IKeyStorageProvider& ksp): Mac(), mKsp{ksp}
{
}

MacImpl::~MacImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc
MacImpl::SetKey(std::uint32_t id, std::uint64_t algId, ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform); // static_cast added to avoid SCA warnings (unused_parameter)

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", id, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = id;
    mAlgId = algId;

    ara::crypto::CryptoErrc result;

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacSetKey();
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacSetKey();
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return result;
}

ara::crypto::CryptoErrc MacImpl::Start(const std::uint8_t* in, const size_t inSize)
{
    ara::crypto::CryptoErrc result;

    if ((mAlgId == ara::crypto::CtxAlgId::GMAC_AES_128) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_192) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_256))
    {
        result = aesGmacStart(in, inSize);
    }
    else
    {
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return result;
}

ara::crypto::CryptoErrc MacImpl::Start(std::uint32_t objId)
{
    ara::crypto::CryptoErrc result;

    if ((mAlgId == ara::crypto::CtxAlgId::GMAC_AES_128) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_192) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_256))
    {
        result = aesGmacStart(objId);
    }
    else
    {
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint8_t* in, size_t inSize)
{
    ara::crypto::CryptoErrc result;

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacUpdate(in, inSize);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacUpdate(in, inSize);
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return result;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint32_t objId)
{
    ara::crypto::CryptoErrc result;

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacUpdate(objId);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacUpdate(objId);
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return result;
}

ara::crypto::CryptoErrc MacImpl::Finish(bool makeSignature,
                                        std::uint32_t& outKeyId,
                                        size_t& outSize,
                                        ara::crypto::Guid& generator,
                                        std::uint64_t& version)
{
    ara::crypto::CryptoErrc result;

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacFinish(makeSignature, outKeyId, outSize, generator, version);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacFinish(makeSignature, outKeyId, outSize, generator, version);
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return result;
}

ara::crypto::CryptoErrc MacImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    const ara::core::Span<uint8_t> buf{out, outSize};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, mDigest, mDigest.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }
    outSize = mDigest.size();
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Compare(const std::uint8_t* in, const size_t inSize, bool& result)
{
    result = api::utils::bytes::eq(in, inSize, mDigest.data(), mDigest.size());
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacSetKey()
{
    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    int rc = wc_InitCmac(&mCmac, key->data(), static_cast<word32>(key->size()), 1, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitCmac", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacSetKey()
{
    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    int rc = wc_GmacSetKey(&mGmac, key->data(), static_cast<word32>(key->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_GmacSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(std::uint32_t objId)
{
    if (!mKsp.GetCryptoObjectData(objId))
    {
        CLOG_ERROR("invalid object id");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    mSeedId = objId;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(const std::uint8_t* iv, size_t ivSize)
{
    mIV.assign(iv, iv + ivSize);
    mSeedId = 0U;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const std::uint8_t* in, size_t inSize)
{
    mMsg.assign(in, in + inSize);

    if (mSeedId == 0U)
    {
        int rc = wc_GmacUpdate(&mGmac,
                               mIV.data(),
                               static_cast<word32>(mIV.size()),
                               mMsg.data(),
                               static_cast<word32>(mMsg.size()),
                               mDigest.data(),
                               static_cast<word32>(mDigest.size()));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_GmacUpdate", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        // Use SecretSeed as IV for GMAC

        auto iv = mKsp.GetCryptoObjectData(mSeedId);
        if (!iv)
        {
            CLOG_ERROR("failed to get key: %s", iv.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
        }

        int rc = wc_GmacUpdate(&mGmac,
                               iv->data(),
                               static_cast<word32>(iv->size()),
                               mMsg.data(),
                               static_cast<word32>(mMsg.size()),
                               mDigest.data(),
                               static_cast<word32>(mDigest.size()));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_GmacUpdate", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const std::uint32_t objId)
{
    auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        CLOG_ERROR("failed to get key: %s", obj.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }
    return aesGmacUpdate(obj->data(), obj->size());
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const std::uint8_t* in, const size_t inSize)
{
    mMsg.assign(in, in + inSize);

    int rc = wc_CmacUpdate(&mCmac, mMsg.data(), static_cast<word32>(mMsg.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_CmacUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const std::uint32_t objId)
{
    auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        CLOG_ERROR("failed to get key: %s", obj.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }
    return aesCmacUpdate(obj->data(), obj->size());
}

ara::crypto::CryptoErrc MacImpl::aesCmacFinish(bool makeSignature,
                                               std::uint32_t& outKeyId,
                                               size_t& outSize,
                                               ara::crypto::Guid& generator,
                                               std::uint64_t& version)
{
    word32 digestSize = static_cast<word32>(mDigest.size());
    int rc = wc_CmacFinal(&mCmac, mDigest.data(), &digestSize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_CmacFinal", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (!makeSignature)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }

    return createSignature(outKeyId, outSize, generator, version);
}

ara::crypto::CryptoErrc MacImpl::aesGmacFinish(bool makeSignature,
                                               std::uint32_t& outKeyId,
                                               size_t& outSize,
                                               ara::crypto::Guid& generator,
                                               std::uint64_t& version)
{
    if (!makeSignature)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }
    return createSignature(outKeyId, outSize, generator, version);
}

ara::crypto::CryptoErrc MacImpl::createSignature(std::uint32_t& outKeyId,
                                                 size_t& outSize,
                                                 ara::crypto::Guid& generator,
                                                 std::uint64_t& version)
{
    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    outKeyContentProps.mObjectSize = mDigest.size();
    outKeyContentProps.mContentAllowedUsage = ara::crypto::kAllowVerification;
    outKeyContentProps.mAlgId = mAlgId;
    outKeyContentProps.mObjectUid.mGeneratorUid = generator;
    outKeyContentProps.mObjectUid.mVersionStamp = version;
    outKeyContentProps.mIsSession = true;
    outKeyContentProps.mIsExportable = true;
    outKeyContentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(outKeyContentProps, mDigest.data(), mDigest.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outKeyId = *id;
    outSize = api::utils::AES_BLOCK_SIZE_16;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
