//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v03xx/debug.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX_DEBUG_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX_DEBUG_H_

#include "ucm/lib/log/ref_logger.h"

#include "ucm/app/pkg/bin/v03xx/bitable.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

namespace v03xx {

std::ostream& operator<<(std::ostream&, const BITable::Fields&) noexcept;

}  // namespace v03xx

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX_DEBUG_H_
