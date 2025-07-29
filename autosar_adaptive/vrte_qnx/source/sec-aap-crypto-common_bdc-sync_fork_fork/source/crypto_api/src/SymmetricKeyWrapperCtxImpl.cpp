/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "SymmetricKeyWrapperCtxImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "IpcConnectionHelper.hpp"
#include "SymmetricKeyImpl.hpp"
#include "ObjectAllocator.hpp"
#include "SecretSeedImpl.hpp"
#include "cryobj/restricted_use_object.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

SymmetricKeyWrapperCtxImpl::SymmetricKeyWrapperCtxImpl(AlgId iAlgId,
                                                       CryptoProvider* cryptoProvider,
                                                       ipc::Connection::Uptr&& conn) noexcept:
    SymmetricKeyWrapperCtx(),
    m_DirectTransform{CryptoTransform::kEncrypt},
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_ExtensionService},
    m_Provider{cryptoProvider}
{
    m_ExtensionService.getServiceData().setMinKeyBitLength(128U);
    m_ExtensionService.getServiceData().setMaxKeyBitLength(256U);
}

//----------Inherited member functions
bool SymmetricKeyWrapperCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.getServiceData().isKeyAvailable();
}

ExtensionService::Uptr SymmetricKeyWrapperCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service =
        std::make_unique<ExtensionServiceImpl>(m_ExtensionService.getServiceData().getAlgId());
    service->getServiceData().setMinKeyBitLength(m_ExtensionService.GetMinKeyBitLength());
    service->getServiceData().setMaxKeyBitLength(m_ExtensionService.GetMaxKeyBitLength());
    service->getServiceData().setKeyAvailable(m_ExtensionService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_ExtensionService.GetActualKeyCOUID());
    service->getServiceData().setAllowedFlags(m_ExtensionService.GetAllowedUsage());

    return service;
}

CryptoPrimitiveId::Uptr SymmetricKeyWrapperCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

std::size_t SymmetricKeyWrapperCtxImpl::GetTargetKeyGranularity() const noexcept
{
    return 0U;
}

std::size_t SymmetricKeyWrapperCtxImpl::GetMaxTargetKeyLength() const noexcept
{
    return 0U;
}

std::size_t
SymmetricKeyWrapperCtxImpl::CalculateWrappedKeySize(std::size_t keyLength) const noexcept
{
    // Length is in bits hence convert to bytes
    const size_t keyLengthBytes{keyLength / 8U};
    // AES-KeyWrap always appends 8-Byte IV
    return keyLengthBytes + api::utils::AES_KEYWRAP_BLOCK_SIZE;
}

core::Result<core::Vector<core::Byte>>
SymmetricKeyWrapperCtxImpl::WrapKeyMaterial(const RestrictedUseObject& key) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateWrapKeyMaterial(key);
    if (!err)
    {
        return err;
    }
    return m_handler.Wrap(key.GetObjectId().mHandleId);
}

core::Result<SecretSeed::Uptrc>
SymmetricKeyWrapperCtxImpl::UnwrapSeed(ReadOnlyMemRegion wrappedSeed,
                                       AlgId targetAlgId,
                                       SecretSeed::Usage allowedUsage) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUnwrapSeed(wrappedSeed, targetAlgId, allowedUsage);
    if (!err)
    {
        return err;
    }

    std::size_t outSeedSize{};
    CryptoObject::COIdentifier coid{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto unwrapErr =
        m_handler.UnwrapSeed(wrappedSeed, targetAlgId, allowedUsage, coid, outSeedSize);
    if (!unwrapErr)
    {
        LOG_ERROR << "unwrap failed";
        return ara::core::Result<SecretSeed::Uptrc>::FromError(unwrapErr.Error());
    }

    LOG_DEBUG << "outSeedSize =" << outSeedSize;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto seed = std::make_unique<SecretSeedImpl>(targetAlgId,
                                                 allowedUsage,
                                                 m_Provider,
                                                 std::move(conn).Value());

    coid.mCOType = CryptoObjectType::kSecretSeed;

    seed->setCOIdentifier(coid);
    seed->setActualKeySize(outSeedSize);
    seed->setExportable(false);
    seed->setSession(true);

    return core::Result<SecretSeed::Uptrc>::FromValue(std::move(seed));
}

core::Result<RestrictedUseObject::Uptrc>
SymmetricKeyWrapperCtxImpl::UnwrapKey(ReadOnlyMemRegion wrappedKey,
                                      AlgId algId,
                                      AllowedUsageFlags allowedUsage) const noexcept
{
    // TODO: How to determine which key type is expected.
    // For now we check the input AlgId although the comment from API is refering to
    // Symmetric Algo, but I assume is wrong: SymmetricKeyWrapperCtx::UnwrapKey()
    ///// @param[in] algId  an identifier of the target symmetric crypto algorithm

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUnwrapKey(wrappedKey, algId, allowedUsage);
    if (!err)
    {
        return err;
    }

    CryptoObject::COIdentifier keyCoid{};
    std::size_t keySize{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errUnwrap = m_handler.UnwrapKey(wrappedKey, algId, allowedUsage, keyCoid, keySize);
    if (!errUnwrap)
    {
        LOG_ERROR << "unwrap failed";
        return core::Result<RestrictedUseObject::Uptrc>::FromError(errUnwrap.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::CryptoObject, m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<RestrictedUseObject::Uptrc>::FromError(conn.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto key = std::make_unique<SymmetricKeyImpl>(algId, allowedUsage, std::move(conn).Value());

    keyCoid.mCOType = CryptoObjectType::kSymmetricKey;
    key->setCOIdentifier(keyCoid);
    key->setActualKeySize(keySize);
    key->setExportable(false);
    key->setSession(true);

    return RestrictedUseObject::Uptrc(std::move(key));
}

core::Result<void> SymmetricKeyWrapperCtxImpl::SetKey(const SymmetricKey& key,
                                                      CryptoTransform transform) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_ExtensionService.getServiceData().setKeyAvailable(true);
    m_ExtensionService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    m_DirectTransform = transform;

    return {};
}

core::Result<void> SymmetricKeyWrapperCtxImpl::Reset() noexcept
{
    m_ExtensionService.getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

CryptoProvider& SymmetricKeyWrapperCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

std::uint64_t SymmetricKeyWrapperCtxImpl::GetConnectionID() const noexcept
{
    return m_handler.ConnectionID();
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SymmetricKeyWrapperCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SymmetricKeyWrapperCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
