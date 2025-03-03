#ifndef EXM_PIPC_UTILS_ERROR_TYPE_HPP
#define EXM_PIPC_UTILS_ERROR_TYPE_HPP

#include <stdint.h>

namespace exmpipc
{
namespace utils
{
/** @brief Types of errors. */
enum class ErrorType : uint8_t
{
    kGeneral = 0,
    kPosix
};

} // namespace utils
} // namespace exmpipc

#endif // PIPC_UTILS_ERROR_TYPE_HPP
