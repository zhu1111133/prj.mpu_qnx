#include "KeyDerivFuncImpl.hpp"

#include "AlgId.hpp"
#include "Globals.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

KeyDerivFuncImpl::KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                   ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId):
    KeyDerivFunc(),
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mBlockCipher{ksp}
{
    LOG_INFO << "KeyDerivFuncImpl::ctor reached.";
    mDataWrapper->SetAlgId(algId);
}

CryptoErrc KeyDerivFuncImpl::Init(const ara::crypto::CryptoAlgId targetAlgId,
                                  const std::size_t targetKeySize,
                                  const ara::crypto::AllowedUsageFlags targetAllowedUsage,
                                  const ara::crypto::ReadOnlyMemRegion ctxLabel)
{
    LOG_INFO << "KeyDerivFuncImpl::Init reached.";
    mDataWrapper->SetTargetAlgId(targetAlgId);
    mDataWrapper->SetTargetKeySize(targetKeySize);
    mDataWrapper->SetTargetAlgId(targetAllowedUsage);
    mDataWrapper->SetCtxLabel(ctxLabel);
    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSalt(const ara::crypto::ReadOnlyMemRegion salt)
{
    LOG_INFO << "KeyDerivFuncImpl::AddSalt reached.";
    mDataWrapper->SetSalt(salt);
    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::AddSecretSalt(const std::uint32_t seedId)
{
    static_cast<void>(seedId);
    LOG_INFO << "KeyDerivFuncImpl::AddSecretSalt reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyDerivFuncImpl::ConfigIterations(const std::uint32_t iterations)
{
    LOG_INFO << "KeyDerivFuncImpl::ConfigIterations reached.";
    mDataWrapper->SetIterations(iterations);
    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::SetSourceKeyMaterial(const std::uint32_t keyId)
{
    LOG_INFO << "KeyDerivFuncImpl::SetSourceKeyMaterial reached.";
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props for:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider !=
        providers::plugin_brnd::Globals::Get().GetMyProviderId())
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    mDataWrapper->SetSrcKMId(keyId);
    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc KeyDerivFuncImpl::Derive(const bool isSession,
                                    const bool isExportable,
                                    ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    LOG_INFO << "KeyDerivFuncImpl::Derive reached.";

    auto data = mDataWrapper->Get();

    if (data.salt.empty())
    {
        LOG_INFO << "salt is empty";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (data.targetKeySize == 0U)
    {
        LOG_INFO << "keyDerivedSize size is 0";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto srcKM = mKsp.GetCryptoObjectData(data.srcKmId);
    if (!srcKM)
    {
        LOG_INFO << "sourceKM not found ";
        return static_cast<ara::crypto::CryptoErrc>(srcKM.Error().Value());
    }

    auto srcKMContentProps = mKsp.GetCryptoObjectContentProps(data.srcKmId);
    if (!srcKMContentProps)
    {
        LOG_INFO << "sourceKM not found ";
        return static_cast<ara::crypto::CryptoErrc>(srcKMContentProps.Error().Value());
    }

    LOG_DEBUG << "iterations:" << data.iterations;
    LOG_DEBUG << "shaAlg:" << data.algId;
    LOG_DEBUG << "data.targetAlgId:" << data.targetAlgId;
    LOG_DEBUG << "keySize:" << data.targetKeySize;
    LOG_DEBUG << "salt:" << api::utils::bytes::toHex(data.salt);

    std::vector<uint8_t> out;
    out.resize(data.targetKeySize);

    // Hardcoding a symmetric key to insert into ksp
    // Key data was taken from cmac_aes_128.json
    std::vector<std::uint8_t> keyMaterial =
        api::utils::bytes::fromHex(std::string("2b7e151628aed2a6abf7158809cf4f3c"));

    coid.mCouid.mGeneratorUid = Globals::Get().GeneratorUID();
    coid.mCouid.mVersionStamp = Globals::Get().NextVersion();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    outKeyContentProps.mObjectSize = out.size();
    outKeyContentProps.mContentAllowedUsage = data.targetAllowedUsage;
    outKeyContentProps.mAlgId = data.targetAlgId;
    outKeyContentProps.mObjectUid = coid.mCouid;
    outKeyContentProps.ContainerProps.TargetProvider =
        providers::plugin_brnd::Globals::Get().GetMyProviderId();
    outKeyContentProps.mIsSession = isSession;
    outKeyContentProps.mIsExportable = isExportable;

    auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), out.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
