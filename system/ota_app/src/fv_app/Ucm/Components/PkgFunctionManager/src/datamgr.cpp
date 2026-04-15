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

/// @file         src/app/Ucm/Components/FunctionManager/src/datamng.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "datamgr.hpp"
#include <sstream>
#include "logcontextcapturer.hpp"
#include "typesdefine.hpp"
#include "otapersistence.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
DataMgr::DataMgr(swupdate::log::Logger::Ptr logger, swupdate::per::Persistence::Ptr persist) noexcept
    : m_logger{std::move(logger)}
    , m_persist{std::move(persist)}
{
}

swupdate::com::UpgradeResultType DataMgr::getUpgradeResult() const
{
    return m_upgradeResult;
}

void DataMgr::setUpgradeResult(swupdate::com::UpgradeResultType result)
{
    m_upgradeResult = result;
    OtaPersistence::setUcmState(m_persist, static_cast<OtaPersistence::UCM_State>(result));
    Log_Debug(m_logger) << "upgrade result: " << m_upgradeResult;
}

swupdate::com::ErrorCode DataMgr::getErrorCode() const
{
    return m_errorCode;
}

void DataMgr::setErrorCode(swupdate::com::ErrorCode errorCode)
{
    m_errorCode = errorCode;
    Log_Debug(m_logger) << "upgrade error code: " << m_errorCode;
}

Percent DataMgr::getProgress()
{
    const Lock lock(m_gate);
    Double progress = 0;
    for (auto& it : m_progressMap) {
        /* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
        /* PRQA S 3016 EOF #RB_DEVIATION_PJ-W3_qacpp_3016 */
        /* PRQA S 3131 EOF #RB_DEVIATION_PJ-W3_qacpp_3131 */
        progress += static_cast<Double>((it.second) * getStepWeight(it.first) / 100); /*PRQA S 3015 ++*/
    }
    return static_cast<Percent>(round(progress));
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
UInt8 DataMgr::getStepWeight(Step id)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    // a map to store the weight of each step in the upgrade process. The sum should be 100
    Map<Step, Percent> stepWeightMap =
        {
            {Step::kUnknown, 0},
            {Step::kExtract, 10},
            {Step::kUcmInstall, 90},
        };
    const auto it = stepWeightMap.find(id);
    // coco begin validated: stepWeightMap contains all Step enum values (kUnknown, kExtract, kUcmInstall), so find() always succeeds and this defensive branch is unreachable.
    if (it == stepWeightMap.end()) {
        return 0;
    }
    // coco end
    return it->second;
}

void DataMgr::setProgress(Step step, Percent percent)
{
    {
        // release lock after this block
        const Lock lock(m_gate);
        m_progressMap[step] = static_cast<Percent>(percent > 100 ? 100 : percent);
    }
    {
        Log_Trace(m_logger) << "upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}

void DataMgr::reset()
{
    const Lock lock(m_gate);
    // reset progress
    for (auto& it : m_progressMap) {
        it.second = 0;
    }
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
