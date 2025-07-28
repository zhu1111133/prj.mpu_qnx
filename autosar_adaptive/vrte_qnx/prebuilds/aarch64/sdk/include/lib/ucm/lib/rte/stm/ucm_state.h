//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/stm/ucm_state.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_stm

#ifndef UCMS_PLATFORM__UCM_LIB_RTE_STM__UCM_STATE_H_
#define UCMS_PLATFORM__UCM_LIB_RTE_STM__UCM_STATE_H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/observer_subject.h"
#include "ucm/lib/utl/observer_client.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

using ucm_state_type = ara::ARATypes::PackageManagementStatusType;

using UCM_State = lib::utl::ObserverSubject<ucm_state_type>;

const char* state_type_cstr(const ucm_state_type& type) noexcept;

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_RTE_STM__UCM_STATE_H_
