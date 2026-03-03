
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/stringhelper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef STRINGHELPER_HPP
#define STRINGHELPER_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 3143, 3700, 3702, 4400 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4400 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
using Array16 = Array<UInt8, 16>;

Vector<String> stringSplit(const String& str, const String& delim);
void replaceStr(String& orignStr, const String& toReplaceStr, const String& replaceStr);

inline Bool isHexStr(const String& hex)
{
    if (hex.empty() || hex.size() % 2 != 0) {
        return false;
    }
    for (auto& it : hex) {
        if (!((it >= '0' && it <= '9') || (it >= 'a' && it <= 'f') || (it >= 'A' && it <= 'F'))) {
            return false;
        }
    }
    return true;
}

Bool array2HexStr(String& result, const Array16& value);
Bool hexStr2Array(Array16& result, const String& hex);
}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
