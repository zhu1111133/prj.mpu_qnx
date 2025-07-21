//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ucm/string.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_ucmcore

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN_UCM__STRING_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN_UCM__STRING_H_

#include <string>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

using string = std::string;

inline int stoi(string const& str, size_t* pos = 0, int base = 10)
{
    return std::stoi(str, pos, base);
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN_UCM__STRING_H_
