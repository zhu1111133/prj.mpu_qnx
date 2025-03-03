#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOHANDLERIF_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOHANDLERIF_HPP_

#include "IpcCommonTypes.hpp"
#include "ara/core/result.h"
#include "mem_region.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class CryptoHandlerIf
{
public:
    CryptoHandlerIf() = default;

    CryptoHandlerIf(const CryptoHandlerIf&) = delete;
    CryptoHandlerIf& operator=(const CryptoHandlerIf&) = delete;
    CryptoHandlerIf(CryptoHandlerIf&&) = delete;
    CryptoHandlerIf& operator=(CryptoHandlerIf&&) = delete;

    virtual ~CryptoHandlerIf() noexcept = default;

    virtual core::Result<bool> digestCompare(const ipc::ReqID iReqID,
                                             ReadOnlyMemRegion expected) = 0;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
