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
    ErrorHandlerCommon(const ErrorHandlerCommon&) = default;
    ErrorHandlerCommon& operator=(const ErrorHandlerCommon&) = default;
    ErrorHandlerCommon(ErrorHandlerCommon&&) = default;
    ErrorHandlerCommon& operator=(ErrorHandlerCommon&&) = default;

    CryptoAlgId m_AlgId{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
