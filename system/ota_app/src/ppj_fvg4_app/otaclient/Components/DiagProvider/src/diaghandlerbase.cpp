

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

/// @file         src/app/otaclient/Components/DiagProvider/inc/diaghandlerbase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "diaghandlerbase.hpp"
#include "diagprovider.hpp"

/* PRQA S 2442,5003 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
DiagHandlerBase::DiagHandlerBase(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
{
}

void DiagHandlerBase::safeMapEmplace(SeqId seqId, DiagHandlerBase::DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}

bool DiagHandlerBase::safeMapContains(SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return (m_promiseMap.find(seqId) != m_promiseMap.end());
}

DiagHandlerBase::DoPromiseType&& DiagHandlerBase::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void DiagHandlerBase::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
