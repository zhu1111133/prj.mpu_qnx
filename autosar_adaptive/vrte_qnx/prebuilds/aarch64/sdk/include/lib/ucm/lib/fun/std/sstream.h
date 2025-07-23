//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/std/sstream.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_stdlibc

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN_STD__SSTREAM_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN_STD__SSTREAM_H_

#include <sstream>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

using stringstream = std::basic_stringstream<
        char, std::char_traits<char>, std::allocator<char>>;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN_STD__SSTREAM_H_
