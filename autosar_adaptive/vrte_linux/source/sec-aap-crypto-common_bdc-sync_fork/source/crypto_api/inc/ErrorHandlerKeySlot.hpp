#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLIUDE_ERRORHANDLERKEYSLOT
#define ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLIUDE_ERRORHANDLERKEYSLOT

#include "ErrorHandlerCommon.hpp"
#include "key_slot_content_props.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ErrorHandlerKeySlot : public ErrorHandlerCommon
{
public:
    /// @brief ErrorHandlerKeySlot ctor
    ErrorHandlerKeySlot();
};
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_API_INCLIUDE_ERRORHANDLERKEYSLOT
