//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_ERRNO_TO_RETURN_CODE_HPP
#define PIPC_SA_UTILS_ERRNO_TO_RETURN_CODE_HPP

#include "pipc_sa/ReturnCode.hpp"

namespace pipc_sa
{
namespace utils
{
/** @brief Translate a posix errno to a PIPC return code. */
static inline ReturnCode ErrnoToReturnCode(int error)
{
    ReturnCode returnCode = ReturnCode::kGeneralError;
    switch (error)
    {
    case EPERM:
    case EACCES:
        returnCode = ReturnCode::kPermissionDenied;
        break;
    case ECONNREFUSED:
        returnCode = ReturnCode::kNotAvailable;
        break;
    case EINVAL:
        returnCode = ReturnCode::kInvalidInput;
        break;
    case ENOENT:
        returnCode = ReturnCode::kNoSuchFileOrDirectory;
        break;
    case EEXIST:
        returnCode = ReturnCode::kExists;
        break;
    case ENFILE:
    case EMFILE:
        returnCode = ReturnCode::kTooManyOpenFiles;
        break;
    case EBUSY:
        returnCode = ReturnCode::kBusy;
        break;
    case ENOMEM:
        returnCode = ReturnCode::kOutOfMemory;
        break;
    case EBADF:
        returnCode = ReturnCode::kBadFileDescriptor;
        break;
    case ESRCH:
        returnCode = ReturnCode::kNoSuchProcess;
        break;
    default:
        break;
    }
    return returnCode;
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_ERRNO_TO_RETURN_CODE_HPP
