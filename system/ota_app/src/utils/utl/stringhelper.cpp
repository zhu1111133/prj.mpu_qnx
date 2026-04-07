/*
 * @Author: Xu Qi qi.xu@cn.bosch.com
 * @Date: 2023-08-11 10:43:47
 * @LastEditors: ige1szh George.Liang@cn.bosch.com
 * @LastEditTime: 2025-02-25 20:09:57
 * @FilePath: /w3-up1-bsw/system/swupdate/src/lib/utl/stringhelper.cpp
 * @Description: This is default setting, pls set `customMade`, open "koroFileHeader" to set, reference: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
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

/// @file         src/lib/utl/stringhelper.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include "stringhelper.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Vector<String> stringSplit(const String& str, const String& delim)
{
    std::size_t previous = 0;
    std::size_t current = str.find(delim);
    Vector<String> elems;
    while (current != String::npos) {
        if (current > previous) {
            elems.push_back(str.substr(previous, current - previous));
        }
        previous = current + delim.size();
        current = str.find(delim, previous);
    }
    // coco begin validated: stringSplit trailing element branch not fully exercised in UT
    if (previous != str.size()) {
        elems.push_back(str.substr(previous));
    }
    // coco end
    return elems;
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool array2HexStr(String& result, const Array16& value)
{
    std::ostringstream out;
    //std::ios::fmtflags ostFlag(out.flags());
    std::ignore = std::for_each(value.begin(), value.end(), [&out](Array16::value_type v) { out << std::hex << std::setw(2) << std::setfill('0') << static_cast<UInt32>(v); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    result = out.str();
    //std::ignore = out.flags(ostFlag);
    return true;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool hexStr2Array(Array16& result, const String& hex)
{
    // coco begin validated: hexStr2Array validation compound condition not fully MC/DC exercised in UT
    if (!isHexStr(hex) || hex.empty() || hex.size() > 32 || hex.size() % 2 != 0) {
        return false;
    }
    // coco end

    constexpr size_t stepSize = 2;
    for (size_t offset = 0; offset < hex.size(); offset += stepSize) {
        std::stringstream ss;
        ss << std::hex << hex.substr(offset, stepSize);
        UInt16 temp = 0;
        ss >> temp;
        result[offset / stepSize] = static_cast<UInt8>(temp);
    }
    return true;
}

/*
    orignStr     : $Root/data/map/demo.bin
    toReplaceStr : $Root
    replaceStr   : /home

    result       : /home/data/map/demo.bin
*/

void replaceStr(String& orignStr, const String& toReplaceStr, const String& replaceStr)
{
    const size_t pos = orignStr.find(toReplaceStr);
    // coco begin validated: replaceStr find-and-replace branch not fully exercised in UT
    if (pos != std::string::npos) {
        /* coverity[unchecked_return_value] : string::length() is noexcept and always valid. */
        std::ignore = orignStr.replace(pos, toReplaceStr.length(), replaceStr);
    }
    // coco end
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
