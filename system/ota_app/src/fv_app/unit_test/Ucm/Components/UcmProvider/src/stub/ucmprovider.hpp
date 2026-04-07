#ifndef UCMPROVIDER_HPP
#define UCMPROVIDER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_ucmm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

namespace com = ara::com;

using ara::ucm::pkgmgr::OutputActivate;
using ara::ucm::pkgmgr::OutputCancel;
using ara::ucm::pkgmgr::OutputDeleteTransfer;
using ara::ucm::pkgmgr::OutputFinish;
using ara::ucm::pkgmgr::OutputGetHistory;
using ara::ucm::pkgmgr::OutputGetId;
using ara::ucm::pkgmgr::OutputGetSwClusterChangeInfo;
using ara::ucm::pkgmgr::OutputGetSwClusterDescription;
using ara::ucm::pkgmgr::OutputGetSwClusterInfo;
using ara::ucm::pkgmgr::OutputGetSwPackages;
using ara::ucm::pkgmgr::OutputGetSwProcessProgress;
using ara::ucm::pkgmgr::OutputProcessSwPackage;
using ara::ucm::pkgmgr::OutputRevertProcessedSwPackages;
using ara::ucm::pkgmgr::OutputRollback;
using ara::ucm::pkgmgr::OutputTransferData;
using ara::ucm::pkgmgr::OutputTransferExit;
using ara::ucm::pkgmgr::OutputTransferStart;
using ara::ucm::pkgmgr::PackageManagerStatusType;
using ara::ucm::pkgmgr::CM_UpgradeResultType;

struct UcmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> swProcessProgressCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

class UCMProvider : public EventService, public ara::ucm::pkgmgr::skeleton::PackageManagementSkeleton
{
public:
    using Ptr = std::unique_ptr<UCMProvider>;

    UCMProvider(ComponentParameterRef& paraRef,
                Event::Ptr eventPtr,
                const ara::com::InstanceIdentifier& instance,
                const String& name,
                ara::com::MethodCallProcessingMode mode);

    UCMProvider(const UCMProvider&) = delete;
    UCMProvider(UCMProvider&& that) noexcept = delete;
    UCMProvider& operator=(const UCMProvider& that) = delete;
    UCMProvider& operator=(UCMProvider&&) = delete;

    ~UCMProvider() override;

public:
    void start() override;
    void stop() override;

    Future<OutputGetId> GetId(void) override;
    Future<OutputFinish> Finish(void) override;
    Future<OutputCancel> Cancel(const TransferIdType input0) override;
    Future<OutputRollback> Rollback(void) override;
    Future<OutputActivate> Activate(void) override;
    Future<OutputTransferStart> TransferStart(const uint64_t input0) override;
    Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) override;
    Future<OutputTransferExit> TransferExit(const TransferIdType input0) override;
    Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType input0) override;
    Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType input0) override;
    Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) override;
    Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) override;
    Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) override;
    Future<OutputGetSwPackages> GetSwPackages(void) override;
    Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) override;
    Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override;
    Future<OutputGetHistory> GetHistory(const uint64_t input0, const uint64_t input1) override;

    using DoPromiseType = ara::core::Variant<ara::core::Promise<OutputGetId>,
                                             ara::core::Promise<OutputFinish>,
                                             ara::core::Promise<OutputCancel>,
                                             ara::core::Promise<OutputRollback>,
                                             ara::core::Promise<OutputActivate>,
                                             ara::core::Promise<OutputTransferStart>,
                                             ara::core::Promise<OutputTransferData>,
                                             ara::core::Promise<OutputTransferExit>,
                                             ara::core::Promise<OutputProcessSwPackage>,
                                             ara::core::Promise<OutputGetSwProcessProgress>,
                                             ara::core::Promise<OutputGetSwClusterChangeInfo>,
                                             ara::core::Promise<OutputDeleteTransfer>,
                                             ara::core::Promise<OutputGetSwClusterInfo>,
                                             ara::core::Promise<OutputGetSwPackages>,
                                             ara::core::Promise<OutputRevertProcessedSwPackages>,
                                             ara::core::Promise<OutputGetSwClusterDescription>,
                                             ara::core::Promise<OutputGetHistory>>;

private:
    void transferStartRes(Message& msg);
    void transferDataRes(Message& msg);
    void transferExitRes(const Message& msg);

    void processSwPackageRes(Message& msg);

    void activateRes(Message& msg);
    void finishRes(Message& msg);
    void revertProcessedSwPackagesRes(Message& msg);
    void rollbackRes(Message& msg);

    void notifyUpgradeResult(Message& msg);

    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

    inline const Char* logComponentName() const { return "UcmProvider"; }

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
    ComponentParameterRef& m_paraRef;
    UInt8 m_progress{0};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
    String m_name{""};
    ara::com::InstanceIdentifier m_id;
    UcmReqCounter m_reqCounter{};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
