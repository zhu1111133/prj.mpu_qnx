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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/datamng.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "datamgr.hpp"
#include <sstream>
#include "logcontextcapturer.hpp"
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
DataMgr::DataMgr(swupdate::log::Logger::Ptr logger) noexcept
    : m_logger(std::move(logger))
{
}

String DataMgr::getUpgradeDetailInfo() const
{
    STUB;
    return "To be implement";
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
