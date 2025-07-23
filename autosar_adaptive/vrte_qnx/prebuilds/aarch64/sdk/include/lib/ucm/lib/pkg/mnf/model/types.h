//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/model/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__TYPES_H_

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/fbs/flat_buff.h"

// RULECHECKER_comment(1, 4, check_pragma_usage, "AZB-59047 - suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include "ucm/gen/flatc/upd_flatcfg_generated.h"
#pragma GCC diagnostic pop

/// @addtogroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Wraps generated flatbuffer handler to the flatbuffer binary data container
using FBuffType = lib::fbs::FBuff<UPDFlatBuffer::UPDEcuCfg>;

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__TYPES_H_
