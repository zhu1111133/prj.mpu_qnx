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
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DEBUG_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DEBUG_H_

#include "ucm/lib/log/ref_logger.h"

#include "ucm/app/pkg/bin/v03xx/bitable.h"
#include "ucm/app/pkg/bin/v03xx/auth_block.h"
#include "ucm/app/pkg/bin/v03xx/data_block.h"

//#include "ucm/app/pkg/bin/v0102/auth_block.h"
//#include "ucm/app/pkg/bin/v0102/data_block.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

namespace v03xx {

std::ostream& operator<<(std::ostream&, const BITable::Fields&) noexcept;
std::ostream& operator<<(std::ostream&, const DataBlock&) noexcept;
std::ostream& operator<<(std::ostream&, const AuthBlock&) noexcept;

}  // namespace v03xx

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DEBUG_H_
