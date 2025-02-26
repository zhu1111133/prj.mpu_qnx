/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
/// @brief Parent class for CryptoHandlerCommon
class CryptoHandlerIf
{
public:
    /// @brief Constructor
    CryptoHandlerIf() = default;

    /// @brief Copy-constructor for creating new object from an existing CryptoPrimitiveId object.
    CryptoHandlerIf(const CryptoHandlerIf&) = delete;
    /// @brief Copy-assign another CryptoPrimitiveId to this instance.
    CryptoHandlerIf& operator=(const CryptoHandlerIf&) = delete;
    /// @brief Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    CryptoHandlerIf(CryptoHandlerIf&&) = delete;
    /// @brief Move-assign another CryptoPrimitiveId to this instance.
    CryptoHandlerIf& operator=(CryptoHandlerIf&&) = delete;

    /// @brief Destructor
    virtual ~CryptoHandlerIf() noexcept = default;

    /// @brief Sends an expected result to be compared agains a digest.
    virtual core::Result<bool> digestCompare(const ipc::ReqID iReqID,
                                             ReadOnlyMemRegion expected,
                                             std::size_t offset) const = 0;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
