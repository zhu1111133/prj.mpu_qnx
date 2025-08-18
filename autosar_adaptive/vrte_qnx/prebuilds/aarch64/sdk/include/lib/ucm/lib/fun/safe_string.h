//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/fun/safe_string.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__SAFE_STRING_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__SAFE_STRING_H_

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

/// @brief Trim the string str up to the last occurence of ch.
const char* trim_rchr(const char* str, char ch) noexcept;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* UCMS_PLATFORM__UCM_LIB_FUN__SAFE_STRING_H_ */
