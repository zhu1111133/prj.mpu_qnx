#ifndef ARA_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED
#define ARA_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED

#include <cstdint>

namespace ara {
namespace diag {

enum class DiagUdsNrcErrc : int32_t
{
   kIncorrectMessageLengthOrInvalidFormat                 = 0x13,
   kConditionsNotCorrect                                   = 0x22,
   kRequestSequenceError                                   = 0x24,
   kRequestOutOfRange                                      = 0x31,
   kGeneralProgrammingFailure                               = 0x72,
};

} // namespace diag
} // namespace ara

#endif