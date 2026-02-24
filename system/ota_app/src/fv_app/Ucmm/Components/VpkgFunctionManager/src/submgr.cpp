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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/submgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "submgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
void SubMgr::regSub(String const& name)
{
    std::ignore = m_campaignSubList.insert(std::make_pair(name, ARATypes::PackageManagerStatusType::kIdle));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ARATypes::PackageManagerStatusType SubMgr::getState(String const& name)
{
    if (m_campaignSubList.count(name) != 0UL) {
        return m_campaignSubList[name];
    }
    else {
        return ARATypes::PackageManagerStatusType::kIdle;
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SubMgr::setState(String const& name, ARATypes::PackageManagerStatusType state)
{
    if (m_campaignSubList.count(name) != 0U) {
        m_campaignSubList[name] = state;
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SubMgr::storeSwpsInfo(ARATypes::SwPackageInfoVectorType& swpsInfo)
{
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(
        swpsInfo.begin(), swpsInfo.end(), [this](const ARATypes::SwPackageInfoType& el) { this->m_swpsInfoList.push_back(el); });
}

void SubMgr::clearSwpsInfo()
{
    m_swpsInfoList.clear();
}

void SubMgr::unregSub(String const& name)
{
    std::ignore = m_campaignSubList.erase(name);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
UcmSubList SubMgr::getSubList()
{
    UcmSubList list{};
    std::ignore = std::for_each(m_campaignSubList.begin(), m_campaignSubList.end(), [&list](const SubMap::value_type& elm) {
        list.push_back(elm.first);
    });
    return list;
}

/* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
UcmSwpInfoList& SubMgr::getSwpsInfoList() &
{
    return m_swpsInfoList;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SubMgr::storeSwClustersInfo(ARATypes::SwDescVectorType& swClusters)
{
    std::ignore = std::for_each(
        swClusters.begin(), swClusters.end(), [this](const ARATypes::SwDescType& el) { this->m_swClustersList.push_back(el); });
}

void SubMgr::clearSwClustersInfo()
{
    m_swClustersList.clear();
}

UcmSwClusterList& SubMgr::getSwClusterInfoList() &
{
    return m_swClustersList;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
