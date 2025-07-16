#include "providers/wolfcrypt_provider/MacImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
MacImpl::MacImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Mac(),
    mKsp{ksp},
    mAlgId{algId}
{
}

MacImpl::~MacImpl()
{
}

ara::crypto::CryptoErrc MacImpl::SetKey(std::uint32_t id, ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Start(std::uint32_t objId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint32_t objId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Finish(bool makeSignature,
                                        size_t& outSize,
                                        ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
MacImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<bool>
MacImpl::Verify(ara::crypto::ReadOnlyMemRegion dataIn,
                std::size_t truncationLength,
                ara::crypto::ReadOnlyMemRegion expectedMAC,
                ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    return {};
}

ara::core::Result<std::size_t>
MacImpl::Generate(ara::crypto::ReadOnlyMemRegion dataIn,
                  std::size_t truncationLength,
                  ara::crypto::ReadWriteMemRegion out,
                  ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
