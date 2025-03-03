/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_ERRNO_TO_RETURN_CODE_HPP
#define PIPC_UTILS_ERRNO_TO_RETURN_CODE_HPP

#include "pipc/ReturnCode.hpp"

#include <errno.h>

namespace pipc
{
namespace utils
{

/** @brief Translate a posix errno to a PIPC return code. */
static inline ReturnCode ErrnoToReturnCode(int error)
{
    switch (error)
    {
    case EPERM:
    case EACCES:
        return ReturnCode::kPermissionDenied;
    case ECONNREFUSED:
        return ReturnCode::kNotAvailable;
    case EINVAL:
    case ENOENT:
        return ReturnCode::kInvalidInput;
    case EMFILE:
    case ENFILE:
        return ReturnCode::kBusy;
    default:
        return ReturnCode::kGeneralError;
    }
}

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_ERRNO_TO_RETURN_CODE_HPP
