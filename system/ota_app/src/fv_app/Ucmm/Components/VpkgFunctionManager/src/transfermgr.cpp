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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/transfermgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "transfermgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
bool RsvXferMgr::isStartedTransfer() const
{
    return m_startedTransfer;
}
void RsvXferMgr::registerRsv(const SwNameType& name)
{
    std::ignore = m_rsvMap.emplace(name, false);
    m_startedTransfer = true;
}
void RsvXferMgr::unregisterRsv(const SwNameType& name)
{
    std::ignore = m_rsvMap.erase(name);
}
bool RsvXferMgr::isRsvd(const SwNameType& name) const
{
    return (m_rsvMap.count(name) != 0UL);
}
SwNameType RsvXferMgr::getNextSwName()
{
    if (m_rsvMap.empty()) {
        return SwNameType("");
    }
    else {
        return m_rsvMap.begin()->first;
    }
}

Vector<SwNameType> RsvXferMgr::allRsvdSwNames()
{
    Vector<SwNameType> names;
    for (auto& it : m_rsvMap) {
        names.push_back(it.first);
    }
    return names;
}

void RsvXferMgr::registerRequested(const SwNameType& name)
{
    std::ignore = m_rsvMap.erase(name);
    std::ignore = m_requestedMap.emplace(name, false);
}

void RsvXferMgr::unregisterRequested(const SwNameType& name)
{
    std::ignore = m_requestedMap.erase(name);
}

bool RsvXferMgr::isRequested(const SwNameType& name) const
{
    return (m_requestedMap.count(name) != 0UL);
}

bool XferStsMgr::isXferring(const ARATypes::TransferIdType& tid) const
{
    return (m_xferringMap.count(tid) != 0UL);
}
bool XferStsMgr::isXferred(const ARATypes::TransferIdType& tid) const
{
    return (m_xferredMap.count(tid) != 0UL);
}
void XferStsMgr::xferStarted(const ARATypes::TransferIdType& tid)
{
    std::ignore = m_xferringMap.emplace(tid, false);
}
void XferStsMgr::xferCompleted(const ARATypes::TransferIdType& tid)
{
    std::ignore = m_xferringMap.erase(tid);
    std::ignore = m_xferredMap.emplace(tid, false);
}
bool ProcessStsMgr::isStartedProcess() const
{
    return m_startedProcess;
}
bool ProcessStsMgr::isProcessing(const ARATypes::TransferIdType& tid) const
{
    return (m_processingMap.count(tid) != 0UL);
}
bool ProcessStsMgr::isProcessed(const ARATypes::TransferIdType& tid) const
{
    return (m_processedMap.count(tid) != 0UL);
}
void ProcessStsMgr::processReserve(const ARATypes::TransferIdType& tid)
{
    std::ignore = m_rsvProcMap.emplace(tid, false);
    m_startedProcess = true;
}
void ProcessStsMgr::processStarted(const ARATypes::TransferIdType& tid)
{
    std::ignore = m_rsvProcMap.erase(tid);
    std::ignore = m_processingMap.emplace(tid, 0);
    m_startedProcess = true;
}
void ProcessStsMgr::processCompleted(const ARATypes::TransferIdType& tid)
{
    std::ignore = m_processingMap.erase(tid);
    std::ignore = m_processedMap.emplace(tid, false);
}
RsvProcList ProcessStsMgr::getRsvProcList()
{
    RsvProcList list{};
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(
        m_rsvProcMap.begin(), m_rsvProcMap.end(), [&list](const RsvProcMap::value_type& elm) { list.push_back(elm.first); });
    return list;
}
ProcessingList ProcessStsMgr::getProcessingList()
{
    ProcessingList list{};
    std::ignore = std::for_each(m_processingMap.begin(), m_processingMap.end(), [&list](const ProcessingMap::value_type& elm) {
        list.push_back(elm.first);
    });
    return list;
}
PercentList ProcessStsMgr::getPercentList()
{
    PercentList list{};
    std::ignore = std::for_each(m_processingMap.begin(), m_processingMap.end(), [&list](const ProcessingMap::value_type& elm) {
        list.push_back(elm.second);
    });
    return list;
}
std::size_t ProcessStsMgr::getProcessedNum() const
{
    return m_processedMap.size();
}
void ProcessStsMgr::setProgress(const ARATypes::TransferIdType& tid, Percent progress)
{
    if (isProcessing(tid)) {
        m_processingMap[tid] = progress;
    }
}
void TransferMgr::xferredData(std::size_t bytes)
{
    m_xferrdBytes += static_cast<Double>(bytes);
}

Percent TransferMgr::getSwTransferProgress() const
{
    /* RULECHECKER_comment(1,1, check_cvalue_float_int_cast, "there is no other way to get the proportion", true_no_defect); */
    /* PRQA S 3016 EOF #RB_DEVIATION_PJ-W3_qacpp_3016 */
    const double progress = m_percent * (m_xferrdBytes / m_totalBytes);
    return static_cast<Percent>(progress);
}
Percent TransferMgr::getSwProcessProgress()
{
    if (getProcessedNum() == m_totalNum) {
        return 100;
    }
    Double progress = m_percent * static_cast<Double>(getProcessedNum()) / static_cast<Double>(m_totalNum);
    auto list = getPercentList();
    std::ignore = std::for_each(list.begin(), list.end(), [this, &progress](const PercentList::value_type& elm) {
        progress += static_cast<Double>(elm) / (static_cast<Double>(getProcessingMap().size()) + static_cast<Double>(getProcessedNum()));
    });
    // not use round() in case we return 100 but actually we don't finish upgrading
    return static_cast<Percent>(floor(progress));
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
