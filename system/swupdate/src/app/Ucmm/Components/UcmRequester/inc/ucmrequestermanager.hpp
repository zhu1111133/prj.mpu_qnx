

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

/// @file         src/app/Ucmm/Components/UcmRequester/inc/ucmmrequestermanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCMREQUESTERMANAGER_HPP
#define UCMREQUESTERMANAGER_HPP
#include "typesdefine.hpp"
//Ucmm/Common/componentParameterRef.hpp
//#include "Ucmm/Common/componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
//src/app/Ucmm/Components/UcmRequester/inc/ara/ara_ucm_includes.h
#include "Ucmm/Components/UcmRequester/inc/ara/ara_ucm_includes.h" /*PRQA S 1012 ++*/
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_fun.hpp
#include "Ucmm/Common/message_fun.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/proxymanager.hpp
#include "Ucmm/Components/UcmRequester/inc/proxymanager.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/aratypes.hpp
#include "Ucmm/Common/aratypes.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/ucmrequester.hpp
#include "Ucmm/Components/UcmRequester/inc/ucmrequester.hpp"
namespace Executable
{
extern std::atomic<bool> stopMain;
}

namespace bosch
{
namespace bsw
{
namespace ucmm
{
extern const UInt64 comApiTimeoutMicroSec;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using UcmIdList = Vector<UcmId>;
using UcmIdMap = Map<UcmId, InstanceId>;
using UcmStsMap = Map<UcmId, PackageManagerStatusType>;
using UcmPtrMap = Map<UcmId, UCMRequester::Ptr>;
using UcmEventMap = Map<UcmId, EventId>;
using UcmAvailableEventList = Vector<EventId>;

struct UcmMgrReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> upgradeResultCnt{0};
    std::atomic<UInt64> swProcessProgressCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incUpgradeResultCnt() { upgradeResultCnt++; }
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

class UCMRequesterMgr : public EventService, public ProxyManager
{
public:
    using Ptr = std::unique_ptr<UCMRequesterMgr>;

    /// Explicit parameterized constructor
    UCMRequesterMgr(ComponentParameterRef& paraRef, Event::Ptr eventPtr, UInt32 num);

    void init() const;

    void start() override;
    void stop() override;

    void startUcmRequesters();
    void stopUcmRequesters();

    /// Copy Semantics
    UCMRequesterMgr(const UCMRequesterMgr&) = delete;
    /// Move Semantics
    UCMRequesterMgr(UCMRequesterMgr&& that) noexcept = delete;
    /// Copy Semantics
    UCMRequesterMgr& operator=(const UCMRequesterMgr& that) = delete;
    /// Move Semantics
    UCMRequesterMgr& operator=(UCMRequesterMgr&&) = delete;

    /// Virtual destructor
    ~UCMRequesterMgr() override;

    void startFindService(UInt32 num) override;

private:
    bool available(InstanceId sid, std::shared_ptr<Proxy> proxy) override;
    bool unavailable(InstanceId sid) override;

    bool addUcm(const UcmId& uid, InstanceId sid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);
    bool deleteUcm(const UcmId& uid);

    void currentStatusSubscription(const UcmId& uid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);
    void CurrentStatusReceived(const UcmId& uid);
    void reqGetSwClusterInfo(Message& msg);
    void reqGetSwClusterChangeInfo(Message& msg);
    void reqGetSwClusterDescription(Message& msg);
    void reqGetSwPackages(Message& msg);
    void reqTransferStart(Message& msg);
    void reqTransferData(Message& msg);
    void reqTransferExit(Message& msg);
    void reqDeleteTransfer(Message& msg);
    void reqProcessSwPackage(Message& msg);
    void reqRevertProcessedSwPackages(Message& msg);
    void reqGetSwProcessProgress(Message& msg);
    void reqCancel(Message& msg);
    void reqRollback(Message& msg);
    void reqActivate(Message& msg);
    void reqFinish(Message& msg);
    void reqGetHistory(Message& msg);
    void reqGetUpgradeResult(Message& msg);

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

private:
    void reqTransferStartSerial(Message& msg);
    void reqTransferDataSerial(Message& msg);
    void reqTransferExitSerial(Message& msg);
    void reqProcessSwPackageSerial(Message& msg);
    void reqRevertProcessedSwPackagesSerial(Message& msg);
    void reqRollbackSerial(Message& msg);
    void reqActivateSerial(Message& msg);
    void reqFinishSerial(Message& msg);

private:
    // for supporting parallel scenario
    void reqTransferStartParallel(Message& msg);
    void reqTransferDataParallel(Message& msg);
    void reqTransferExitParallel(Message& msg);
    void reqProcessSwPackageParallel(Message& msg);
    void reqRevertProcessedSwPackagesParallel(Message& msg);
    void reqRollbackParallel(Message& msg);
    void reqActivateParallel(Message& msg);
    void reqFinishParallel(Message& msg);

    EventId getUcmEvent(const UcmId& uid);

protected:
    std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> getUcm(const UcmId& uid);
    std::unique_ptr<UcmIdList> getUcmIdList();

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    inline const Char* logComponentName() const { return "UCMM UCMRequesterMgr"; }

    template <typename T>
    static T& downcastMessage(Message* msg)
    {
        T& new_msg = *dynamic_cast<T*>(msg);
        return new_msg;
    }
    void sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code);

    std::mutex m_ucmMutex;  // protect several ucm maps
    ComponentParameterRef& m_paraRef;

    UcmIdMap m_ucmIdMap{};    /// Map of UcmId and InstanceId
    UcmStsMap m_ucmStsMap{};  /// Map of UcmId and status
    UInt32 m_ucmNum{0};
    bool m_parallel{true};
    UcmPtrMap m_ucmPtrMap{};  // for supporting ucm requester parallel
    UcmEventMap m_ucmEventMap{};
    UcmAvailableEventList m_ucmAvailableEventIds{};
    UcmMgrReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //UCMREQUESTERMANAGER_HPP
