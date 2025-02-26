/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "HashFuncImpl.hpp"

#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BitwiseUtil.hpp"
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
                           ksp::IKeyStorageProvider& ksp,
                           ara::crypto::CryptoAlgId algId):
    HashFunc(),
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mAlgId{algId},
    mShaType{util::GetHashType(algId)}
{
}

ara::crypto::CryptoErrc HashFuncImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    int rc = wc_HashInit(&mHashAlg, mShaType);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashInit", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (!in.empty())
    {
        rc = wc_HashUpdate(&mHashAlg,
                           mShaType,
                           in.data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
                           static_cast<word32>(in.size()));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_HashUpdate", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Start(std::uint32_t id)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto data = mKsp.GetCryptoObjectData(id);
    if (!data)
    {
        LOG_ERROR << "failed to get object data:" << data.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }
    return Start(*data);
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_HashUpdate(&mHashAlg,
                            mShaType,
                            in.data(),
                            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
                            static_cast<word32>(in.size()));
    // clang-format on
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::Update(const std::uint32_t id)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto data = mKsp.GetCryptoObjectData(id);
    if (!data)
    {
        LOG_ERROR << "failed to get object data:" << data.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }
    return Update(*data);
}

ara::crypto::CryptoErrc HashFuncImpl::Finish()
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_HashGetDigestSize(mShaType);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HashGetDigestSize", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::vector<std::uint8_t> digest{};
    digest.resize(static_cast<size_t>(rc));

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

    LOG_DEBUG << "digest:" << digest.size() << api::utils::bytes::toHex(digest);

    mDataWrapper->SetDigest(digest);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc HashFuncImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    if (!mDataWrapper->GetDigest(out, outSize))
    {
        LOG_ERROR << "failed to get hash digest";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
HashFuncImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto data = mDataWrapper->Get();

    LOG_DEBUG << "in:" << api::utils::bytes::toHex(in);
    LOG_DEBUG << "m_HashDigest:" << api::utils::bytes::toHex(data.Digest);

    if (offset >= in.size())
    {
        return ara::crypto::CryptoErrc::kAboveBoundary;
    }

    const auto input = in.subspan(offset);

    result = api::utils::bytes::eq(input.data(),
                                   input.size(),
                                   data.Digest.data(),
                                   data.Digest.size() - offset);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<std::size_t>
HashFuncImpl::Hash(ara::crypto::ReadOnlyMemRegion dataIn,
                   std::size_t truncationLength,
                   ara::crypto::ReadWriteMemRegion dataOut,
                   ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    // Start
    {
        const auto err = Start((iv) ? *iv : ara::crypto::ReadOnlyMemRegion{});
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to start";
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    {
        const auto err = Update(dataIn);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to update";
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    {
        const auto err = Finish();
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to finish";
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    if (truncationLength == 0U)
    {
        // no copy => return 0
        return {0U};
    }

    const auto dw = mDataWrapper->Get();

    return ara::crypto::BitwiseCopy(dataOut, dw.Digest, truncationLength);
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
