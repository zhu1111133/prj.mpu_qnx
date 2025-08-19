#include "HashFuncImpl.hpp"

#include "providers/wolfcrypt_provider/util/Conversions.hpp"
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
HashFuncImpl::HashFuncImpl(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                           keystore::IKeyStorageProvider& ksp):
    HashFunc(),
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mShaType{WC_HASH_TYPE_NONE}
{
}

ara::crypto::CryptoErrc
HashFuncImpl::Start(std::uint64_t shaAlg, const std::uint8_t* in, const size_t inSize)
{
    mShaType = util::GetHashType(shaAlg);

    int rc = wc_HashInit(&mHashAlg, mShaType);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashInit", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (inSize > 0U)
    {
        rc = wc_HashUpdate(&mHashAlg, mShaType, in, static_cast<word32>(inSize));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_HashUpdate", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Start(std::uint64_t shaAlg, std::uint32_t id)
{
    auto data = mKsp.GetCryptoObjectData(id);
    if (!data)
    {
        CLOG_ERROR("failed to get object data: %s", data.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }
    return Start(shaAlg, data->data(), data->size());
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const std::uint8_t* in, size_t inSize)
{
    int rc = wc_HashUpdate(&mHashAlg, mShaType, in, static_cast<word32>(inSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const std::uint32_t id)
{
    auto data = mKsp.GetCryptoObjectData(id);
    if (!data)
    {
        CLOG_ERROR("failed to get object data: %s", data.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }
    return Update(data->data(), data->size());
}

ara::crypto::CryptoErrc HashFuncImpl::Finish()
{
    int rc = wc_HashGetDigestSize(mShaType);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashGetDigestSize", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::vector<std::uint8_t> digest(static_cast<size_t>(rc));

    rc = wc_HashFinal(&mHashAlg, mShaType, digest.data());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashFinal", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = wc_HashFree(&mHashAlg, mShaType);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashFree", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    CLOG_INFO("digest of size=%zu %s", digest.size(), api::utils::bytes::toHex(digest).c_str());

    mDataWrapper->SetDigest(digest);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    if (!mDataWrapper->GetDigest(out, outSize))
    {
        CLOG_ERROR("failed to get hash digest");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
HashFuncImpl::Compare(const std::uint8_t* in, const size_t inSize, bool& result)
{
    auto data = mDataWrapper->Get();
    CLOG_INFO("in: %s", api::utils::bytes::toHex(in, inSize).c_str());
    CLOG_INFO("m_HashDigest: %s", api::utils::bytes::toHex(data.Digest).c_str());
    result = api::utils::bytes::eq(in, inSize, data.Digest.data(), data.Digest.size());
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
