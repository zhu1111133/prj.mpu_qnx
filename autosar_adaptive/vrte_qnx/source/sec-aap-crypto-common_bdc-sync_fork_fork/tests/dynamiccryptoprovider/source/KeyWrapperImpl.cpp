#include "KeyWrapperImpl.hpp"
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

KeyWrapperImpl::KeyWrapperImpl(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                               ksp::IKeyStorageProvider& ksp):
    mKsp{ksp},
    mDataWrapper{dataWrapper}
{
}

KeyWrapperImpl::~KeyWrapperImpl()
{
}

CryptoErrc KeyWrapperImpl::SetKey(std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "KeyWrapperImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyWrapperImpl::WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize)
{
    static_cast<void>(objId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "KeyWrapperImpl::WrapKeyMaterial reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyWrapperImpl::UnwrapSeed(const ara::crypto::ReadOnlyMemRegion in,
                                      const ara::crypto::CryptoAlgId algId,
                                      const ara::crypto::AllowedUsageFlags allowedUsage,
                                      ara::crypto::CryptoObjectUid& couid,
                                      std::uint32_t& seedId,
                                      std::size_t& seedSize)
{
    static_cast<void>(in);
    static_cast<void>(algId);
    static_cast<void>(allowedUsage);
    static_cast<void>(seedId);
    static_cast<void>(couid);
    static_cast<void>(seedSize);
    LOG_INFO << "KeyWrapperImpl::UnwrapSeed reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyWrapperImpl::UnwrapKey(const ara::crypto::ReadOnlyMemRegion in,
                                     const ara::crypto::CryptoAlgId algId,
                                     const ara::crypto::AllowedUsageFlags allowedUsage,
                                     ara::crypto::CryptoObjectUid& couid,
                                     std::uint32_t& keyId,
                                     std::size_t& keySize)
{
    static_cast<void>(in);
    static_cast<void>(algId);
    static_cast<void>(allowedUsage);
    static_cast<void>(keyId);
    static_cast<void>(couid);
    static_cast<void>(keySize);
    LOG_INFO << "KeyWrapperImpl::UnwrapKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyWrapperImpl::UnwrapData(const ara::crypto::ReadOnlyMemRegion in,
                                      std::uint8_t* out,
                                      size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "KeyWrapperImpl::UnwrapData reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc KeyWrapperImpl::WrapData(const ara::crypto::ReadOnlyMemRegion in,
                                    std::uint8_t* out,
                                    size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "KeyWrapperImpl::WrapData reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
