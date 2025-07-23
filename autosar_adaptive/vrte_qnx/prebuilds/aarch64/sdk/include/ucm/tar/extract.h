//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/extract.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Rocco Lamberto
/// @version
/// @remarks

#ifndef UCMS_SAFE_TAR__UCM_TAR__EXTRACT_H_
#define UCMS_SAFE_TAR__UCM_TAR__EXTRACT_H_

#include <unistd.h>
#include <sys/stat.h>
#include <memory>
#include <dirent.h>
#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/archive.h"
#include "ucm/tar/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief API to Extracts all files from the tar archive
/// @param t contains the parameters to extract the archive
/// @return error value, see SWS_VRTE_SAFETAR_00109
err::Error safetar_extract_all(ConfPar* t) noexcept;

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_SAFE_TAR__UCM_TAR__EXTRACT_H_
