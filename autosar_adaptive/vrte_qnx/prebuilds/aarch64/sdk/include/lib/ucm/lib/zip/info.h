//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/zip/info.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ZIP__INFO_H_
#define UCMS_PLATFORM__UCM_LIB_ZIP__INFO_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/zip/types.h"

/// @addtogroup bosch_vrte_ucm_lib_zip
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace zip {

// To be replaced by utl::DataCounter after re-factoring.
struct Counter
{
    int i_{0};
};

/// @class Info info.h ucm/lib/zip/info.h
/// @ingroup bosch_vrte_ucm_lib_zip
/// @brief Information about the compressed artefact.
///
struct Info
{
    int c_level_{0};        /// Compression level
    Counter c_counter_{};   /// Compression counters
    Counter d_counter_{};   /// Decompression counters
    usize_type c_size_{0U};  /// Compressed size
    usize_type d_size_{0U};  /// De-compressed size
};

/// @}

}  // namespace zip
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ZIP__INFO_H_
