#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "crypto_error_domain.h"
#include "entry_point.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
StreamCipherImpl::StreamCipherImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

StreamCipherImpl::~StreamCipherImpl()
{
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrEncrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrDecrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetKey(const uint32_t iKeyId,
                                                    ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetIV(const uint8_t* iIV, const size_t sizeIV)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetIV(const uint32_t iKeyId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSeek(const int64_t offset, bool fromBegin)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcEncrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcDecrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetKey(const uint32_t iKeyId,
                                                    ara::crypto::CryptoTransform transform)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetIV(const uint8_t* iIV, const size_t sizeIV)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetIV(const uint32_t iKeyId)
{
    return ara::crypto::CryptoErrc::kNoError;
}

CtrIV::~CtrIV()
{
}
CtrIV::CtrIV()
{
}

ara::crypto::CryptoErrc CtrIV::Init(const uint8_t* iv, size_t ivSize)
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Reset()
{
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Update(int64_t offset)
{
    return ara::crypto::CryptoErrc::kNoError;
}

std::vector<uint8_t> CtrIV::Bytes()
{
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
