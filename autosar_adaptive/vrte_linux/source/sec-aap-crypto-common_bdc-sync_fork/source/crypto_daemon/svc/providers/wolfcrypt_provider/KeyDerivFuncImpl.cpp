#include "KeyDerivFuncImpl.hpp"

#include "AlgId.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/pwdbased.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
KeyDerivFuncImpl::KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                   keystore::IKeyStorageProvider& ksp):
    KeyDerivFunc(),
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mBlockCipher{ksp}
{
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::Init(std::uint64_t algId, std::size_t keySize)
{
    mDataWrapper->SetAlgId(algId);
    mDataWrapper->SetKeySize(keySize);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::AddSalt(const std::uint8_t* salt,
                                                  const std::size_t saltSize)
{
    mDataWrapper->SetSalt(salt, saltSize);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::AddSecretSalt(const std::uint32_t id)
{
    auto salt = mKsp.GetCryptoObjectData(id);
    if (!salt)
    {
        CLOG_ERROR("salt guid is not valid");
        return static_cast<ara::crypto::CryptoErrc>(salt.Error().Value());
    }

    mDataWrapper->SetSalt(salt->data(), salt->size());

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::ConfigIterations(std::uint32_t iterations)
{
    mDataWrapper->SetIterations(iterations);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::SetSourceKeyMaterial(const std::uint32_t keyGuid)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyGuid);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyGuid,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    mDataWrapper->SetSrcKMId(keyGuid);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyDerivFuncImpl::Derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version)
{
    auto data = mDataWrapper->Get();

    if (data.Salt.empty())
    {
        CLOG_ERROR("salt is empty");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (data.AlgId == ara::crypto::CtxAlgId::AES_MP)
    {
        return deriveMP(data, keyId, generator, version);
    }

    return derivePBKDF2(data, keyId, generator, version);
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::deriveMP(datastore::kdf::Data& data,
                                                   std::uint32_t& keyId,
                                                   ara::crypto::Guid& generator,
                                                   std::uint64_t& version)
{
    // AES Miyaguchi-Preneel output key size is one block of 16 bytes

    auto dataSrcKM = mKsp.GetCryptoObjectData(data.SrcKmId);
    if (!dataSrcKM)
    {
        CLOG_ERROR("sourceKM not found ");
        return static_cast<ara::crypto::CryptoErrc>(dataSrcKM.Error().Value());
    }

    if (dataSrcKM->empty())
    {
        CLOG_ERROR("sourceKM is empty ");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const std::array<std::uint8_t, api::utils::AES_BLOCK_SIZE_16> sheConst{{
        0x01U,
        mSheConst,
        0x53U,
        0x48U,
        0x45U,
        0x00U,
        0x80U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0xb0U,
    }};

    std::vector<uint8_t> paddedMessage;
    paddedMessage.resize(dataSrcKM->size() + sheConst.size());

    static_cast<void>(memcpy(paddedMessage.data(), dataSrcKM->data(), dataSrcKM->size()));
    static_cast<void>(
        memcpy(paddedMessage.data() + dataSrcKM->size(), sheConst.data(), sheConst.size()));

    std::vector<uint8_t> out;
    out.resize(api::utils::SYMM_KEY_SIZE_16);

    CLOG_INFO("MP Salt1 %s", api::utils::bytes::toHex(data.Salt).c_str());

    auto err = mBlockCipher.SetKey(data.Salt.data(), data.Salt.size(), nullptr, true);

    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetKey failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    static_cast<void>(mBlockCipher.ProcessBlock(paddedMessage.data(), out.data()));

    // xor results
    for (size_t i = 0U; i < AES_BLOCK_SIZE; i++)
    {
        data.Salt[i] = out[i] ^ paddedMessage[i] ^ data.Salt[i];
    }

    CLOG_INFO("MP Salt2 %s", api::utils::bytes::toHex(data.Salt).c_str());

    err = mBlockCipher.SetKey(data.Salt.data(), data.Salt.size(), nullptr, true);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetKey failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    static_cast<void>(
        mBlockCipher.ProcessBlock(paddedMessage.data() + api::utils::AES_BLOCK_SIZE_16,
                                  out.data()));

    // xor results
    for (size_t i = 0U; i < AES_BLOCK_SIZE; i++)
    {
        out[i] = (out[i] ^ paddedMessage[i + 16U]) ^ data.Salt[i];
    }

    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    outKeyContentProps.mObjectSize = api::utils::SYMM_KEY_SIZE_16;
    outKeyContentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    outKeyContentProps.mAlgId = 0ULL;
    outKeyContentProps.mObjectUid.mGeneratorUid = generator;
    outKeyContentProps.mObjectUid.mVersionStamp = version;
    outKeyContentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), out.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    mDataWrapper->SetSalt(data.Salt.data(), data.Salt.size());

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::derivePBKDF2(const datastore::kdf::Data& data,
                                                       std::uint32_t& keyId,
                                                       ara::crypto::Guid& generator,
                                                       std::uint64_t& version)
{
    if (data.KeySize == 0U)
    {
        CLOG_ERROR("keyDerivedSize size is 0");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto dataSrcKM = mKsp.GetCryptoObjectData(data.SrcKmId);
    if (!dataSrcKM)
    {
        CLOG_ERROR("sourceKM not found ");
        return static_cast<ara::crypto::CryptoErrc>(dataSrcKM.Error().Value());
    }

    const std::uint8_t* sourceKMVal = dataSrcKM->data();
    size_t sourceKMSize = dataSrcKM->size();

    auto dataSrcKMContentProps = mKsp.GetCryptoObjectContentProps(data.SrcKmId);
    if (!dataSrcKMContentProps)
    {
        CLOG_ERROR("sourceKM not found ");
        return static_cast<ara::crypto::CryptoErrc>(dataSrcKMContentProps.Error().Value());
    }

    ara::crypto::CryptoObjectType sourceKMType = dataSrcKMContentProps->mObjectType;
    ara::crypto::AllowedUsageFlags sourceKMUsage = dataSrcKMContentProps->mContentAllowedUsage;

    CLOG_INFO("iterations = %d", data.Iterations);
    CLOG_INFO("shaAlg = %d", static_cast<int>(util::GetHashType(data.AlgId)));
    CLOG_INFO("data.AlgId = %lu", data.AlgId);
    CLOG_INFO("keySize = %zu", data.KeySize);
    CLOG_INFO("sourceKM %s", api::utils::bytes::toHex(sourceKMVal, sourceKMSize).c_str());
    CLOG_INFO("salt %s", api::utils::bytes::toHex(data.Salt.data(), data.Salt.size()).c_str());

    std::vector<uint8_t> out;
    out.resize(data.KeySize);

    // RULECHECKER_comment(1, 8, check_underlying_cvalue_conversion, "False positive: same type in wolfssl, see PWI #39591 #43427", false);
    int rc = wc_PBKDF2(out.data(),
                       sourceKMVal,
                       static_cast<int>(sourceKMSize),
                       data.Salt.data(),
                       static_cast<int>(data.Salt.size()),
                       static_cast<int>(data.Iterations),
                       static_cast<int>(data.KeySize),
                       util::GetHashType(data.AlgId));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_PBKDF2", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;
    outKeyContentProps.mObjectType = sourceKMType;
    outKeyContentProps.mObjectSize = data.KeySize;
    outKeyContentProps.mContentAllowedUsage = sourceKMUsage;
    outKeyContentProps.mAlgId = 0ULL;
    outKeyContentProps.mObjectUid.mGeneratorUid = generator;
    outKeyContentProps.mObjectUid.mVersionStamp = version;
    outKeyContentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), data.KeySize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
