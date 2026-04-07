#ifndef UCMREQUESTERMANAGER_HPP
#define UCMREQUESTERMANAGER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_includes.h"
#include "message_fun.hpp"
#include "proxymanager.hpp"
#include "aratypes.hpp"
#include "ucmrequester.hpp"
#include "executable.hpp"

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
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::MessageInfo;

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

    UCMRequesterMgr(ComponentParameterRef& paraRef, Event::Ptr eventPtr, UInt32 num);
    void init() const;

    void start() override;
    void stop() override;
    void startUcmRequesters();
    void stopUcmRequesters();
    ~UCMRequesterMgr() override;

    void startFindService(UInt32 num) override;

    bool available(InstanceId sid, std::shared_ptr<Proxy> proxy) override;
    bool unavailable(InstanceId sid) override;

    bool addUcm(const UcmId& uid, InstanceId sid, std::shared_ptr<::ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);
    bool deleteUcm(const UcmId& uid);

    void currentStatusSubscription(const UcmId& uid, std::shared_ptr<::ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);
    void CurrentStatusReceived(const UcmId& uid);

    void setParallel(bool parallel) { m_parallel = parallel; }

private:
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

    void reqTransferStartParallel(Message& msg);
    void reqTransferDataParallel(Message& msg);
    void reqTransferExitParallel(Message& msg);
    void reqProcessSwPackageParallel(Message& msg);
    void reqRevertProcessedSwPackagesParallel(Message& msg);
    void reqRollbackParallel(Message& msg);
    void reqActivateParallel(Message& msg);
    void reqFinishParallel(Message& msg);

    EventId getUcmEvent(const UcmId& uid);

public:
    std::shared_ptr<::ara::ucm::pkgmgr::proxy::PackageManagementProxy> getUcm(const UcmId& uid);
    std::unique_ptr<UcmIdList> getUcmIdList();

private:
    void sendError(swupdate::com::MsgId msgId,
                   swupdate::com::SeqId seqId,
                   swupdate::com::DstEventId dstId,
                   swupdate::com::ErrorCode code);

    std::mutex m_ucmMutex{};
    ComponentParameterRef& m_paraRef;

    UcmIdMap m_ucmIdMap{};
    UcmStsMap m_ucmStsMap{};
    UInt32 m_ucmNum{0};
    bool m_parallel{true};
    UcmPtrMap m_ucmPtrMap{};
    UcmEventMap m_ucmEventMap{};
    UcmAvailableEventList m_ucmAvailableEventIds{};
    UcmMgrReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
