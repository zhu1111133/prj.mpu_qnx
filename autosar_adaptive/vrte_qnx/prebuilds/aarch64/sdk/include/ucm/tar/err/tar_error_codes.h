//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/err/tar_error_codes.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_CODES_H_
#define SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_CODES_H_

#include "ucm/tar/err/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace err {

enum class TARCode : value_type
{
    kNoError,                    ///< no error
    kLinkOrTypeFlagUnsupported,  ///< File type is not supported.
    kPlausibilityCheck,          ///< Invalid values in supported TAR format.
    kChecksumError,              ///< Failure in checksum calculation of header.
    kFormatUnsupported,    ///< TAR format not supported(e.g.: extension .gz)
    kIntegrityCheckError,  ///< Data block of the file is corrupted
    kInitInvalidNameOfLinkedFile,  ///< Invalid Name Of Linked File
    kInitInvalidFileSize,          ///< invalid file size
    kInitInvalidFileMode,          ///< invalid file mode
    kInitInvalidUserId,            ///< invalid user ID
    kInitInvalidGroupId,           ///< invalid group ID
    kInitInvalidLastModTime,       ///< invalid Last Mode Time
    kInitInvalidName,              ///< invalid name
    kFailure,                      ///< Failure
    kNoBuffSpace,                  ///< No space in the designated buffer
    kGeneralError                  ///< Generic error which is not categorized
};

}  // namespace err
}  // namespace  tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_ERR__TAR_ERROR_CODES_H_
