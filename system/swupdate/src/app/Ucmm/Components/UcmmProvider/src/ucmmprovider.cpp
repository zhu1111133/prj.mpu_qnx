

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

/// @file         src/app/Ucmm/Components/UcmmProvider/ucmmprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ucmmprovider.hpp"
#include "message_vpm.hpp"
#include "message_vsm.hpp"
#include "aratypesconvert_vpkg.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
const UInt32 kVpkgBlockSize = 640U;
const UInt32 kSwPkgBlockSize = 4096U;

UCMMProvider::UCMMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance)
//UCMMProvider::UCMMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "UCMMProvider")
    , ara::ucm::vpkgmgr::skeleton::VehiclePackageManagementSkeleton(instance)
    , m_paraRef{paraRef}
    , m_transferState{TransferStateType::kSyncing}  // not use kIdle, otherwise it might trigger OTAClient UcmmUpdateFinishReq
{
    Log_Debug(m_paraRef.log) << "create UCMMProvider";
    registerEventCallback(MsgId::kVpmTransferVehiclePackage,
                          std::bind(&UCMMProvider::resTransferVehiclePackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmTransferStart,
                          std::bind(&UCMMProvider::resTransferStart, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmTransferData,
                          std::bind(&UCMMProvider::resTransferData, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmTransferExit,
                          std::bind(&UCMMProvider::resTransferExit, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmTransferState,
                          std::bind(&UCMMProvider::resSetTransferState, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmSafetyConditions,
                          std::bind(&UCMMProvider::reqSetSafetyConditions, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmRequestedPackage,
                          std::bind(&UCMMProvider::resSetRequestedPackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVsmSafetyState,
                          std::bind(&UCMMProvider::reqSetSafetyState, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmGetUpgradeResult,
                          std::bind(&UCMMProvider::resGetUpgradeResult, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmActivate,
                          std::bind(&UCMMProvider::resActivate, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmRevert,
                          std::bind(&UCMMProvider::resRevert, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmRollback,
                          std::bind(&UCMMProvider::resRollback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVpmGetCampaignHistory,
                          std::bind(&UCMMProvider::resGetCampaignHistory, this, std::placeholders::_1));
}

UCMMProvider::~UCMMProvider()
{
    logCnt();
}

void UCMMProvider::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
    Log_Debug(m_paraRef.log) << "called GetUpgradeResult cnt: " << m_reqCounter.upgradeResultCnt;
}

void UCMMProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    initProvider();
}

void UCMMProvider::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop EventService";
    StopOfferService();
    Log_Debug(m_paraRef.log) << "stop OfferService";
}

void UCMMProvider::safeMapEmplace(SeqId seqId, UCMMProvider::DoPromiseType&& pr)
{
    //Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}

UCMMProvider::DoPromiseType&& UCMMProvider::safeMapAt(SeqId seqId)
{
    //Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}

void UCMMProvider::safeMapErase(SeqId seqId)
{
    //Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto erase_result = m_promiseMap.erase(seqId);
    static_cast<void>(erase_result);
}

Future<SwPackageInventoryOutput> UCMMProvider::SwPackageInventory(const SwNameVersionVectorType input0) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    const SwNameVersionVectorType AvailableSoftwarePackages = input0;
    ara::core::Promise<SwPackageInventoryOutput> p;
    ara::core::Future<SwPackageInventoryOutput> f = p.get_future();
    ARATypes::SwNameVersionVectorType Packages = swupdate::utl::vectorTypeConvert<SwNameVersionVectorType, ARATypes::SwNameVersionVectorType>(AvailableSoftwarePackages, &swNameVersionTypeConvert);
    auto msgPtr = std::make_unique<VpmSwPackageInventoryReq>(std::move(Packages));
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<GetSwClusterInfoOutput> UCMMProvider::GetSwClusterInfo(void)
{
    ara::core::Promise<GetSwClusterInfoOutput> p;
    ara::core::Future<GetSwClusterInfoOutput> f = p.get_future();

    auto msgPtr = std::make_unique<VpmGetSwClusterInfoReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<GetSwPackagesOutput> UCMMProvider::GetSwPackages(void)
{
    STUB;
    ara::core::Promise<GetSwPackagesOutput> p;
    ara::core::Future<GetSwPackagesOutput> f = p.get_future();

    auto msgPtr = std::make_unique<VpmGetSwPackagesReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<TransferStartOutput> UCMMProvider::TransferStart(const SwNameType input0)
{
    STUB;
    const SwNameType softwarePackageName = input0;
    ara::core::Promise<TransferStartOutput> p;
    ara::core::Future<TransferStartOutput> f = p.get_future();
    SwNameType name = softwarePackageName;
    auto msgPtr = std::make_unique<VpmTransferStartReq>(std::move(name));
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<TransferVehiclePackageOutput> UCMMProvider::TransferVehiclePackage(const uint64_t input0)
{
    STUB;
    const std::uint64_t size = input0;
    ara::core::Promise<TransferVehiclePackageOutput> p;
    ara::core::Future<TransferVehiclePackageOutput> f = p.get_future();
    std::uint64_t pkgsize = size;

    auto msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(std::move(pkgsize));
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    f.wait();
    return f;
}

Future<TransferDataOutput> UCMMProvider::TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2)
{
    //STUB;
    incTransferDataCnt();
    const TransferIdType id = input0;
    const ByteVectorType data = input1;
    const std::uint64_t blockCounter = input2;
    ara::core::Promise<TransferDataOutput> p;
    ara::core::Future<TransferDataOutput> f = p.get_future();
    TransferIdType tid = id;
    ByteVectorType blockdata = data;
    std::uint64_t counter = blockCounter;
    auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(blockdata), std::move(counter));
    //Log_Trace(m_paraRef.log) << "setMsgId for TransferData";
    SeqId sid = getEvent().setMsgId(*msgPtr.get());
    //Log_Trace(m_paraRef.log) << "safeMapEmplace for TransferData " << sid;
    safeMapEmplace(sid, std::move(p));
    //Log_Trace(m_paraRef.log) << "sendEvent for TransferData " << sid;
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    //Log_Trace(m_paraRef.log) << "future wait for TransferData " << sid;
    f.wait();
    //Log_Trace(m_paraRef.log) << "return future for TransferData " << sid;
    return f;
}

Future<TransferExitOutput> UCMMProvider::TransferExit(const TransferIdType input0)
{
    STUB;
    static_cast<void>(input0);
    const TransferIdType id = input0;
    ara::core::Promise<TransferExitOutput> p;
    ara::core::Future<TransferExitOutput> f = p.get_future();
    TransferIdType tid = id;
    auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
    SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<DeleteTransferOutput> UCMMProvider::DeleteTransfer(const TransferIdType input0)
{
    STUB;
    const TransferIdType id = input0;
    ara::core::Promise<DeleteTransferOutput> p;
    ara::core::Future<DeleteTransferOutput> f = p.get_future();
    TransferIdType tid = id;
    auto msgPtr = std::make_unique<VpmDeleteTransferReq>(std::move(tid));
    SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<CancelOutput> UCMMProvider::Cancel(const TransferIdType input0)
{
    STUB;
    const TransferIdType id = input0;
    ara::core::Promise<CancelOutput> p;
    ara::core::Future<CancelOutput> f = p.get_future();
    TransferIdType tid = id;
    auto msgPtr = std::make_unique<VpmCancelReq>(std::move(tid));
    SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmGetCampaignHistoryOutput> UCMMProvider::GetCampaignHistory(const uint64_t input0, const uint64_t input1)
{
    Log_Info(m_paraRef.log) << "calling GetCampaignHistory";
    const std::uint64_t timestampGE = input0;
    const std::uint64_t timestampLT = input1;
    ara::core::Promise<VpmGetCampaignHistoryOutput> p;
    ara::core::Future<VpmGetCampaignHistoryOutput> f = p.get_future();

    std::uint64_t timestamp_GE = timestampGE;
    std::uint64_t timestamp_LT = timestampLT;

    auto msgPtr = std::make_unique<VpmGetCampaignHistoryReq>(timestamp_GE, timestamp_LT);
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmAllowCampaignOutput> UCMMProvider::AllowCampaign(void)
{
    STUB;
    ara::core::Promise<VpmAllowCampaignOutput> p;
    ara::core::Future<VpmAllowCampaignOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmAllowCampaignReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmCancelCampaignOutput> UCMMProvider::CancelCampaign(const bool input0)
{
    STUB;
    const bool DisableCampaign = input0;
    ara::core::Promise<VpmCancelCampaignOutput> p;
    ara::core::Future<VpmCancelCampaignOutput> f = p.get_future();
    bool DisableCampaign_local = DisableCampaign;
    auto msgPtr = std::make_unique<VpmCancelCampaignReq>(std::move(DisableCampaign_local));
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmGetUpgradeResultOutput> UCMMProvider::GetUpgradeResult()
{
    STUB;
    incUpgradeResultCnt();
    ara::core::Promise<VpmGetUpgradeResultOutput> p;
    ara::core::Future<VpmGetUpgradeResultOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmGetUpgradeResultReq>();
    //Log_Trace(m_paraRef.log) << "setMsgId for GetUpgradeResult";
    SeqId sid = getEvent().setMsgId(*msgPtr.get());
    //Log_Trace(m_paraRef.log) << "safeMapEmplace for GetUpgradeResult " << sid;
    safeMapEmplace(sid, std::move(p));
    //Log_Trace(m_paraRef.log) << "sendEvent for GetUpgradeResult " << sid;
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    //Log_Trace(m_paraRef.log) << "future wait for GetUpgradeResult " << sid;
    f.wait();
    //Log_Trace(m_paraRef.log) << "return future for GetUpgradeResult " << sid;
    return f;
}

Future<VpmActivateOutput> UCMMProvider::Activate()
{
    STUB;
    ara::core::Promise<VpmActivateOutput> p;
    ara::core::Future<VpmActivateOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmActivateReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmRevertOutput> UCMMProvider::Revert()
{
    STUB;
    ara::core::Promise<VpmRevertOutput> p;
    ara::core::Future<VpmRevertOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmRevertReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<VpmRollbackOutput> UCMMProvider::Rollback()
{
    STUB;
    ara::core::Promise<VpmRollbackOutput> p;
    ara::core::Future<VpmRollbackOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmRollbackReq>();
    SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

#if 0
void UCMMProvider::resSwPackageInventory(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        VpmSwPackageInventoryRes* vpmres = dynamic_cast<VpmSwPackageInventoryRes*>(&msg);
        if (vpmres != nullptr) {
            SwPackageInventoryOutput out;
            out.RequiredSoftwarePackages = swupdate::utl::vectorTypeConvert<ARATypes::SwNameVersionVectorType, SwNameVersionVectorType>(vpmres->GetRequiredSwps(), &swNameVersionTypeConvert2AraCom);

            auto pr = safeMapAt(vpmres->getSeqId());
            ara::core::Promise<SwPackageInventoryOutput>* p = pr.get<ara::core::Promise<SwPackageInventoryOutput>>();
            if (p != nullptr) {
                p->set_value(out);
                safeMapErase(vpmres->getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "[ UCMM ] resSwPackageInventory : nullptr value";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not VpmSwPackageInventoryRes msg";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<SwPackageInventoryOutput>* p = pr.get<ara::core::Promise<SwPackageInventoryOutput>>();
        if (p != nullptr) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resSwPackageInventory : nullptr value";
        }
    }
}

void UCMMProvider::resGetSwClusterInfo(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        VpmGetSwClusterInfoRes& vpmres = static_cast<VpmGetSwClusterInfoRes&>(msg);
        GetSwClusterInfoOutput out;
        out.swcluster_info = swupdate::utl::vectorTypeConvert<ARATypes::SwClusterInfoVectorType, SwClusterInfoVectorType>(vpmres.getSwInfo(), &swClusterInfoTypeConvert2AraCom);

        auto pr = safeMapAt(vpmres.getSeqId());
        ara::core::Promise<GetSwClusterInfoOutput>* p = pr.get<ara::core::Promise<GetSwClusterInfoOutput>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(vpmres.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwClusterInfo : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<GetSwClusterInfoOutput>* p = pr.get<ara::core::Promise<GetSwClusterInfoOutput>>();
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwClusterInfo : nullptr value";
        }
    }
}

void UCMMProvider::resGetSwPackages(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        VpmGetSwPackagesRes& vpmres = static_cast<VpmGetSwPackagesRes&>(msg);
        GetSwPackagesOutput out;
        out.swpackage_info = swupdate::utl::vectorTypeConvert<ARATypes::SwPackageInfoVectorType, SwPackageInfoVectorType>(vpmres.getSwInfo(), &swPackageInfoTypeConvert2AraCom);

        auto pr = safeMapAt(vpmres.getSeqId());
        ara::core::Promise<GetSwPackagesOutput>* p = pr.get<ara::core::Promise<GetSwPackagesOutput>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(vpmres.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwPackages : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<GetSwPackagesOutput>* p = pr.get<ara::core::Promise<GetSwPackagesOutput>>();
        if (nullptr != p) {
            // //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwPackages : nullptr value";
        }
    }
}

void UCMMProvider::resAllowCampaign(Message& msg)
{
    STUB;
    VpmAllowCampaignOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmAllowCampaignRes& vpmres = static_cast<VpmAllowCampaignRes&>(msg);
    }
    else {
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<VpmAllowCampaignOutput>* p = pr.get<ara::core::Promise<VpmAllowCampaignOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resAllowCampaign : nullptr value";
    }
}

void UCMMProvider::resCancelCampaign(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        VpmCancelCampaignRes& Vpmres = static_cast<VpmCancelCampaignRes&>(msg);
        VpmCancelCampaignOutput out{ApplicationErrorType::Ok};
        auto pr = safeMapAt(Vpmres.getSeqId());
        ara::core::Promise<VpmCancelCampaignOutput>* p = pr.get<ara::core::Promise<VpmCancelCampaignOutput>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(Vpmres.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resCancelCampaign : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<VpmCancelCampaignOutput>* p = pr.get<ara::core::Promise<VpmCancelCampaignOutput>>();
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resCancelCampaign : nullptr value";
        }
    }
}
#endif

void UCMMProvider::resTransferStart(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        VpmTransferStartRes* vpmres = dynamic_cast<VpmTransferStartRes*>(&msg);
        if (vpmres != nullptr) {
            TransferStartOutput out;
            out.transfer_id = vpmres->getTransferId();
            out.BlockSize = kSwPkgBlockSize;
            auto pr = safeMapAt(vpmres->getSeqId());
            ara::core::Promise<TransferStartOutput>* p = pr.get<ara::core::Promise<TransferStartOutput>>();
            if (p != nullptr) {
                p->set_value(out);
                safeMapErase(vpmres->getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "[ UCMM ] resTransferStart : nullptr value";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not VpmTransferStartRes msg";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<TransferStartOutput>* p = pr.get<ara::core::Promise<TransferStartOutput>>();
        if (p != nullptr) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resTransferStart : nullptr value";
        }
    }
}

void UCMMProvider::resTransferVehiclePackage(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        VpmTransferVehiclePackageRes* vpmres = dynamic_cast<VpmTransferVehiclePackageRes*>(&msg);
        if (vpmres != nullptr) {
            TransferVehiclePackageOutput out{};
            out.transfer_id = vpmres->getTransferId();
            out.block_size = kVpkgBlockSize;
            auto pr = safeMapAt(vpmres->getSeqId());
            ara::core::Promise<TransferVehiclePackageOutput>* p = pr.get<ara::core::Promise<TransferVehiclePackageOutput>>();
            if (p != nullptr) {
                p->set_value(out);
                safeMapErase(vpmres->getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "[ UCMM ] resTransferVehiclePackage : nullptr value";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not VpmTransferVehiclePackageRes msg";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<TransferVehiclePackageOutput>* p = pr.get<ara::core::Promise<TransferVehiclePackageOutput>>();
        if (p != nullptr) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resTransferVehiclePackage : nullptr value";
        }
    }
}

void UCMMProvider::resTransferData(const Message& msg)
{
    //STUB;
    TransferDataOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmTransferDataRes& vpmres = static_cast<VpmTransferDataRes&>(msg);
        //Log_Debug(m_paraRef.log) << __func__ << " transfer data ok";
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the TransferDataOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<TransferDataOutput>* p = pr.get<ara::core::Promise<TransferDataOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resTransferData, This error will block the Response  : nullptr value";
    }
}

void UCMMProvider::resTransferExit(const Message& msg)
{
    STUB;
    TransferExitOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmTransferExitRes& vpmres = static_cast<VpmTransferExitRes&>(msg);
        Log_Debug(m_paraRef.log) << __func__ << " transfer exit ok";
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the TransferExitOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<TransferExitOutput>* p = pr.get<ara::core::Promise<TransferExitOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resTransferExit, This error will block the Response  : nullptr value";
    }
}

#if 0
void UCMMProvider::resDeleteTransfer(Message& msg)
{
    STUB;
    DeleteTransferOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmDeleteTransferRes& vpmres = static_cast<VpmDeleteTransferRes&>(msg);
        Log_Debug(m_paraRef.log) << __func__ << " delete transfer ok";
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the DeleteTransferOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<DeleteTransferOutput>* p = pr.get<ara::core::Promise<DeleteTransferOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resDeleteTransfer, This error will block the Response  : nullptr value";
    }
}

void UCMMProvider::resCancel(Message& msg)
{
    STUB;
    CancelOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmCancelRes& vpmres = static_cast<VpmCancelRes&>(msg);
        Log_Debug(m_paraRef.log) << __func__ << " cancel ok";
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the CancelOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<CancelOutput>* p = pr.get<ara::core::Promise<CancelOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resCancel, This error will block the Response  : nullptr value";
    }
}
#endif

void UCMMProvider::resGetCampaignHistory(Message& msg)
{
    Log_Info(m_paraRef.log) << "calling resGetCampaignHistory";
    if (!msg.isError()) {
        VpmGetCampaignHistoryRes* vpmres = dynamic_cast<VpmGetCampaignHistoryRes*>(&msg);
        VpmGetCampaignHistoryOutput out{};
        for (const auto& it : vpmres->GetCampaignHistory().HistoryVector.HistoryVector) {
            Log_Info(m_paraRef.log) << "history error code: " << static_cast<swupdate::com::ErrorCode>(it.FailureError);
        }
        out.CampaignHistory = campaignHistoryTypeConvert2Aracom(vpmres->GetCampaignHistory());

        auto pr = safeMapAt(vpmres->getSeqId());
        ara::core::Promise<VpmGetCampaignHistoryOutput>* p = pr.get<ara::core::Promise<VpmGetCampaignHistoryOutput>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(vpmres->getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetCampaignHistory : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<VpmGetCampaignHistoryOutput>* p = pr.get<ara::core::Promise<VpmGetCampaignHistoryOutput>>();
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetCampaignHistory : nullptr value";
        }
    }
}

void UCMMProvider::resSetTransferState(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    VpmTransferStateReq* vpmreq = dynamic_cast<VpmTransferStateReq*>(&msg);
    if (vpmreq != nullptr) {
        setTransferState(swupdate::utl::enumTypeConvert<ARATypes::TransferStateType, TransferStateType>(vpmreq->GetTransferState()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VpmTransferStateReq msg";
    }
}

void UCMMProvider::resSetRequestedPackage(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    VpmRequestedPackageReq* vpmreq = dynamic_cast<VpmRequestedPackageReq*>(&msg);
    if (vpmreq != nullptr) {
        setRequestedPackage(swNameVersionTypeConvert2AraCom(vpmreq->GetRequestedPackage()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VpmRequestedPackageReq msg";
    }
}

void UCMMProvider::reqSetSafetyState(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    VsmSafetyStateReq* vpmreq = dynamic_cast<VsmSafetyStateReq*>(&msg);
    if (vpmreq != nullptr) {
        setSafetyStatesVector(swupdate::utl::vectorTypeConvert<ARATypes::SafetyStatesVectorType, SafetyStatesVectorType>(vpmreq->getSafetyStates()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VsmSafetyStateReq msg";
    }
}

void UCMMProvider::reqSetSafetyConditions(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    VpmSafetyConditionsReq* vpmreq = dynamic_cast<VpmSafetyConditionsReq*>(&msg);
    if (vpmreq != nullptr) {
        setSafetyConditions(swupdate::utl::vectorTypeConvert<ARATypes::SafetyConditionsVectorType, SafetyConditionsVectorType>(vpmreq->getSafetyConditions()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VpmSafetyConditionsReq msg";
    }
}

void UCMMProvider::resGetUpgradeResult(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        VpmGetUpgradeResultRes* vpmres = dynamic_cast<VpmGetUpgradeResultRes*>(&msg);
        if (vpmres != nullptr) {
            VpmGetUpgradeResultOutput out{};
            out.result = swupdate::utl::vectorTypeConvert<ARATypes::UpgradeResultVectorType, UpgradeResultVectorType>(vpmres->getResults());

            auto pr = safeMapAt(vpmres->getSeqId());
            ara::core::Promise<VpmGetUpgradeResultOutput>* p = pr.get<ara::core::Promise<VpmGetUpgradeResultOutput>>();
            if (nullptr != p) {
                p->set_value(out);
                safeMapErase(vpmres->getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "[ UCMM ] resGetUpgradeResult : nullptr value";
            }
        }
        else {
            Log_Error(m_paraRef.log) << "not VpmGetUpgradeResultRes msg";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        ara::core::Promise<VpmGetUpgradeResultOutput>* p = pr.get<ara::core::Promise<VpmGetUpgradeResultOutput>>();
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetUpgradeResult : nullptr value";
        }
    }
}

void UCMMProvider::resActivate(const Message& msg)
{
    STUB;
    VpmActivateOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmActivateRes& vpmres = static_cast<VpmActivateRes&>(msg);
        Log_Debug(m_paraRef.log) << __func__ << " activate ok";
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the VpmActivateOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<VpmActivateOutput>* p = pr.get<ara::core::Promise<VpmActivateOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resActivate, This error will block the Response  : nullptr value";
    }
}

void UCMMProvider::resRevert(const Message& msg)
{
    STUB;
    VpmRevertOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        //VpmRevertRes& vpmres = static_cast<VpmRevertRes&>(msg);
        Log_Debug(m_paraRef.log) << __func__ << " revert ok";
    }
    else {
        Log_Error(m_paraRef.log) << __func__ << " msg error: " << msg.getErrCode();
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the VpmRevertOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<VpmRevertOutput>* p = pr.get<ara::core::Promise<VpmRevertOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resRevert, This error will block the Response: nullptr value";
    }
}

void UCMMProvider::resRollback(const Message& msg)
{
    STUB;
    VpmRollbackOutput out{ApplicationErrorType::Ok};
    if (!msg.isError()) {
        Log_Debug(m_paraRef.log) << __func__ << " revert ok";
    }
    else {
        Log_Error(m_paraRef.log) << __func__ << " msg error";
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the VpmRollbackOutput, otaclient checks the Value is ApplicationErrorType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    ara::core::Promise<VpmRollbackOutput>* p = pr.get<ara::core::Promise<VpmRollbackOutput>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "[ UCMM ] resRollback : nullptr value";
    }
}

void UCMMProvider::setTransferState(TransferStateType state)
{
    STUB;
    ara::core::String value{};
    // internal update
    m_transferState = state;
    switch (state) {
    case TransferStateType::kIdle:
        value = "kIdle";
        break;
    case TransferStateType::kSyncing:
        value = "kSyncing";
        break;
    case TransferStateType::kTransferring:
        value = "kTransferring";
        break;
    case TransferStateType::kUpdating:
        value = "kUpdating";
        break;
    case TransferStateType::kCancelling:
        value = "kCancelling";
        break;
    default:
        value = "Unknown";
        break;
    }
    Log_Info(m_paraRef.log) << "[VpmProvider] SetTransferState() --------------" << value;
    //OtaPersistence::setTransferState(m_paraRef.persistence, value);
    //OtaPersistence::setTransStateFlag(m_paraRef.persistence, state);
    // field update
    //std::ignore = TransferState.Update(state);
}
void UCMMProvider::setRequestedPackage(const SwNameVersionType& package)
{
    STUB;
    // internal update
    m_requestedPackage = package;
    // persistence update
    ara::core::StringView key = "RequestedPackage";
    ara::core::String value = package.Name + ":" + package.Version;
    auto store_result = m_paraRef.persistence->StoreValue(key.data(), value);
    static_cast<void>(store_result);  // AUTOSAR.0.1.2A
    // field update
    std::ignore = RequestedPackage.Update(package);
}
void UCMMProvider::setSafetyStatesVector(const SafetyStatesVectorType& states)
{
    STUB;
    // internal update
    m_safetyStatesVector = states;
    // SafetyState should not be persisted as it always comes from the vehicle package
    std::ignore = SafetyState.Update(states);
}
void UCMMProvider::setSafetyConditions(const SafetyConditionsVectorType& safety_conditions) /*PRQA S 2017 EOF*/
{
    STUB;
    m_currSftyConds = safety_conditions;
    // SafetyConditions should not be persisted as it always comes from the vehicle package
    std::ignore = SafetyConditions.Update(safety_conditions);
}
void UCMMProvider::initProvider()
{
    STUB;
    std::ignore = SafetyConditions.Update({""});
    //std::ignore = TransferState.Update(m_transferState);
    std::ignore = RequestedPackage.Update(m_requestedPackage);
    std::ignore = SafetyState.Update({});

    std::ignore = OfferService();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
