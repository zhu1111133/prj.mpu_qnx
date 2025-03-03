#include "providers/wolfcrypt_provider/MacImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

MacImpl::MacImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

MacImpl::~MacImpl()
{
}

ara::crypto::CryptoErrc
MacImpl::SetKey(std::uint32_t id, std::uint64_t algId, ara::crypto::CryptoTransform transform)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Start(const std::uint8_t* in, const size_t inSize)
{
    return CryptoErrc::kNoError;
    ;
}

ara::crypto::CryptoErrc MacImpl::Start(std::uint32_t objId)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint8_t* in, size_t inSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint32_t objId)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Finish(bool makeSignature,
                                        std::uint32_t& outKeyId,
                                        size_t& outSize,
                                        ara::crypto::Guid& generator,
                                        std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::Compare(const std::uint8_t* in, const size_t inSize, bool& result)
{
    return CryptoErrc::kNoError;
    ;
}

ara::crypto::CryptoErrc MacImpl::aesCmacSetKey()
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacSetKey()
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(std::uint32_t objId)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(const std::uint8_t* iv, size_t ivSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const std::uint8_t* in, size_t inSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const std::uint32_t objId)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const std::uint8_t* in, const size_t inSize)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const std::uint32_t objId)
{
    return CryptoErrc::kNoError;
    ;
}

ara::crypto::CryptoErrc MacImpl::aesCmacFinish(bool makeSignature,
                                               std::uint32_t& outKeyId,
                                               size_t& outSize,
                                               ara::crypto::Guid& generator,
                                               std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacFinish(bool makeSignature,
                                               std::uint32_t& outKeyId,
                                               size_t& outSize,
                                               ara::crypto::Guid& generator,
                                               std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::createSignature(std::uint32_t& outKeyId,
                                                 size_t& outSize,
                                                 ara::crypto::Guid& generator,
                                                 std::uint64_t& version)
{
    return CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
