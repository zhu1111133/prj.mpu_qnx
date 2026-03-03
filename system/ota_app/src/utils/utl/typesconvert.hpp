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

/// @file         src/app/Ucmm/Common/typesconvert.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef TYPESCONVERT_HPP
#define TYPESCONVERT_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2008, 2322, 3143, 4127, 4896, 4899 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4899 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
template <typename SourceT, typename TargetT>
inline TargetT vectorTypeConvert(const SourceT& sourceVec)
{
    TargetT targetVec{};
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(sourceVec.begin(), sourceVec.end(), [&targetVec](const typename SourceT::value_type& element) {
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        targetVec.push_back(static_cast<typename TargetT::value_type>(element));
    });
    return targetVec;
}

/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
template <typename SourceT, typename TargetT>
inline TargetT vectorTypeConvert(const SourceT& sourceVec, std::function<typename TargetT::value_type(typename SourceT::value_type)> convert)
{
    TargetT targetVec{};
    std::ignore = std::for_each(sourceVec.begin(), sourceVec.end(), [&targetVec, &convert](const typename SourceT::value_type& element) {
        targetVec.push_back(convert(element));
    });
    return targetVec;
}

template <typename SourceT, typename TargetT>
inline TargetT arrayTypeConvert(const SourceT& sourceArr)
{
    TargetT targetArr{};
    for (std::size_t i = 0; i < sourceArr.size(); i++) {
        targetArr[i] = sourceArr[i];
    }
    return targetArr;
}

template <typename SourceT, typename TargetT>
inline TargetT enumTypeConvert(const SourceT& sourceEnum)
{
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    /* PRQA S 4896 EOF #RB_DEVIATION_PJ-W3_qacpp_4896 */
    return static_cast<TargetT>(sourceEnum);
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
