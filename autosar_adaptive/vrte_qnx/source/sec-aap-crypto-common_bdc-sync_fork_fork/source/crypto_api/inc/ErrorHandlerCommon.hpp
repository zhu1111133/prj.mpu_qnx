/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERCOMMON_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERCOMMON_HPP_

#include "ara/core/result.h"
#include "ara/crypto/common/base_id_types.h"

#define CRY_CHECK_ERR(ERR) \
    do                     \
    {                      \
        if (!(ERR))        \
        {                  \
            return (ERR);  \
        }                  \
    } while (false)

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief The base class for all the Error Handlers from Crypto API
class ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    explicit ErrorHandlerCommon(CryptoAlgId algId);

    virtual ~ErrorHandlerCommon() = default;

    /// @brief Validate key usage against context allowed usage flags
    /// @param[in] checkUsage  context allowed usage flags
    /// @param[in] usage  key usage flags
    static core::Result<void> ValidateSetKeyUsage(AllowedUsageFlags checkUsage,
                                                  AllowedUsageFlags usage) noexcept;

protected:
    /// @brief Copy-constructor for creating new object from an existing ErrorHandlerCommon object.
    ErrorHandlerCommon(const ErrorHandlerCommon&) = default;
    /// @brief Copy-assign another ErrorHandlerCommon to this instance.
    ErrorHandlerCommon& operator=(const ErrorHandlerCommon&) = default;
    /// @brief Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    ErrorHandlerCommon(ErrorHandlerCommon&&) = default;
    /// @brief Move-assign another ErrorHandlerCommon to this instance.
    ErrorHandlerCommon& operator=(ErrorHandlerCommon&&) = default;

    /// @brief identifier of the target crypto algorithm
    CryptoAlgId m_AlgId{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
