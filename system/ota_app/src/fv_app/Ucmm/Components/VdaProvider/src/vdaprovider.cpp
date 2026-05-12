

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

/// @file         src/app/Ucmm/Components/VdaProvider/vdaprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vdaprovider.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "aratypesconvert_vdi.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

// coco begin validated: Anonymous namespace helpers only called from VdaProvider methods which depend on ara::com VehicleDriverApplicationSkeleton; untestable without ara::com runtime.
namespace
{
ara::core::String toString(const SafetyConditionsVectorType& conditions)
{
    ara::core::String ret = "{";
    if (!conditions.empty()) {
        auto it = conditions.cbegin();
        ret += (*it);
        ++it;
        for (; it != conditions.cend(); ++it) {
            ret += ", " + (*it);
        }
    }
    return ret + "}";
}

ara::core::String toString(const SafetyStatesVectorType& states)
{
    ara::core::Map<SafetyStatesType, ara::core::String> SafetyStateStrMap = {{SafetyStatesType::Safe, "Safe"},
                                                                             {SafetyStatesType::NotSafe, "NotSafe"},
                                                                             {SafetyStatesType::NotSupported, "NotSupported"}};

    ara::core::String ret = "{";
    if (!states.empty()) {
        auto it = states.cbegin();
        ret += SafetyStateStrMap[*it];
        ++it;
        for (; it != states.cend(); ++it) {
            ret += ", " + SafetyStateStrMap[*it];
        }
    }
    return ret + "}";
}

}  // namespace
// coco end

namespace bosch
{
namespace bsw
{
namespace ucmm
{
// coco begin validated: VdaProvider inherits ara::com VehicleDriverApplicationSkeleton; cannot be instantiated in unit tests without ara::com runtime.
VdaProvider::VdaProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode)
    : EventService{std::move(eventPtr), "VdaProvider"}
    , ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton{instance, mode}
    , m_paraRef{paraRef}
    , m_currApprState{false}
{
    Log_Debug(m_paraRef.log) << "create VdaProvider";
    registerEventCallback(MsgId::kVdaCancelCampaign,
                          std::bind(&VdaProvider::resCancelCampaign, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaAllowCampaign,
                          std::bind(&VdaProvider::resAllowCampaign, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaDriverApproval,
                          std::bind(&VdaProvider::resDriverApproval, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaGetCampaignHistory,
                          std::bind(&VdaProvider::resGetCampaignHistory, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaGetSwClusterDescription,
                          std::bind(&VdaProvider::resGetSwClusterDescription, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaGetSwPackageDescription,
                          std::bind(&VdaProvider::resGetSwPackageDescription, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaGetSwTransferProgress,
                          std::bind(&VdaProvider::resGetSwTransferProgress, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaGetSwProcessProgress,
                          std::bind(&VdaProvider::resGetSwProcessProgress, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaApprovalRequired,
                          std::bind(&VdaProvider::setApprovalRequired, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaCampaignState,
                          std::bind(&VdaProvider::setCampaignState, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVdaSafetyConditions,
                          std::bind(&VdaProvider::setSafetyConditions, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVsmSafetyState,
                          std::bind(&VdaProvider::setSafety, this, std::placeholders::_1));
}
// coco end

VdaProvider::~VdaProvider()
{
    try {
        logCnt();
        Log_Debug(m_paraRef.log) << "destroy VdaProvider";
    }
    // coco begin validated: logCnt()/Log_Debug never throw; both catch blocks are defensive dead code.
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

// coco begin validated: All methods require VdaProvider instance which inherits ara::com VehicleDriverApplicationSkeleton; untestable without ara::com runtime.
void VdaProvider::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called GetSwProcessProgress cnt: " << m_reqCounter.swProcessProgressCnt;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    std::ignore = SafetyConditions.Update({""});
    std::ignore = ApprovalRequired.Update(false);
    std::ignore = CampaignState.Update(m_curCampState);
    std::ignore = SafetyState.Update({});
    std::ignore = OfferService();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop EventService";
    // XXX looks like coredump file is generated if we don't call StopOfferService
    // process is terminated("stop OfferService" is not print) if we call StopOfferService, though coredump file is not generated.
    StopOfferService();
    Log_Debug(m_paraRef.log) << "stop OfferService";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<CancelCampaignOutput> VdaProvider::CancelCampaign(const bool input0)
{
    const bool DisableCampaign = input0;
    ara::core::Promise<CancelCampaignOutput> p;
    ara::core::Future<CancelCampaignOutput> f = p.get_future();

    // std::ostringstream oss;
    // oss << "vdarequester -> vdaprovider: CancelCampaign(" << std::boolalpha << DisableCampaign << ")";
    // Log_Debug(m_paraRef.log) << oss.str();

    auto msgPtr = std::make_unique<VdaCancelCampaignReq>(DisableCampaign);
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<AllowCampaignOutput> VdaProvider::AllowCampaign()
{
    ara::core::Promise<AllowCampaignOutput> p;
    ara::core::Future<AllowCampaignOutput> f = p.get_future();

    Log_Debug(m_paraRef.log) << "vdarequester -> vdaprovider: AllowCampaign";

    auto msgPtr = std::make_unique<VdaAllowCampaignReq>();
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<DriverApprovalOutput> VdaProvider::DriverApproval(const bool input0,
                                                                    const SafetyStatesVectorType input1)
{
    const bool Approval = input0;
    const SafetyStatesVectorType SafetyStates = input1;
    ara::core::Promise<DriverApprovalOutput> p;
    ara::core::Future<DriverApprovalOutput> f = p.get_future();

    std::ostringstream oss;
    oss << "vdarequester -> vdaprovider: DriverApproval(" << Approval << ", " << toString(SafetyStates) << ")";
    Log_Debug(m_paraRef.log) << oss.str();

    ARATypes::SafetyStatesVectorType safety_states = swupdate::utl::vectorTypeConvert<SafetyStatesVectorType, ARATypes::SafetyStatesVectorType>(SafetyStates);

    //oss << "vdarequester -> vdaprovider: DBGCHECK1 DriverApproval(" << std::boolalpha << approval_status << ", " << ToString(safety_states) << ")";
    auto msgPtr = std::make_unique<VdaDriverApprovalReq>(Approval, std::move(safety_states));
    //oss << "vdarequester -> vdaprovider: DBGCHECK2 DriverApproval(" << std::boolalpha << msgPtr->GetApprovalStatus() << ", " << ToString(msgPtr->getSafetyStates()) << ")";
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<GetCampaignHistoryOutput> VdaProvider::GetCampaignHistory(const std::uint64_t input0,
                                                                            const std::uint64_t input1)
{
    const std::uint64_t timestampGE = input0;
    const std::uint64_t timestampLT = input1;

    ara::core::Promise<GetCampaignHistoryOutput> p;
    ara::core::Future<GetCampaignHistoryOutput> f = p.get_future();

    Log_Debug(m_paraRef.log) << "vdarequester -> vdaprovider: GetCampaignHistory";

    auto msgPtr = std::make_unique<VdaGetCampaignHistoryReq>(timestampGE, timestampLT);
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<GetSwClusterDescriptionOutput> VdaProvider::GetSwClusterDescription()
{
    ara::core::Promise<GetSwClusterDescriptionOutput> p;
    ara::core::Future<GetSwClusterDescriptionOutput> f = p.get_future();

    Log_Debug(m_paraRef.log) << "vdarequester -> vdaprovider: GetSwClusterDescription";

    auto msgPtr = std::make_unique<VdaGetSwClusterDescriptionReq>();
    const SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<GetSwPackageDescriptionOutput> VdaProvider::GetSwPackageDescription()
{
    ara::core::Promise<GetSwPackageDescriptionOutput> p;
    ara::core::Future<GetSwPackageDescriptionOutput> f = p.get_future();

    Log_Debug(m_paraRef.log) << "vdarequester -> vdaprovider: GetSwPackageDescription";

    auto msgPtr = std::make_unique<VdaGetSwPackageDescriptionReq>();
    const SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<GetSwTransferProgressOutputVda> VdaProvider::GetSwTransferProgress()
{
    ara::core::Promise<GetSwTransferProgressOutputVda> p;
    ara::core::Future<GetSwTransferProgressOutputVda> f = p.get_future();

    //Log_Debug(m_paraRef.log) << "vdarequester -> vdaprovider: GetSwTransferProgress";

    auto msgPtr = std::make_unique<VdaGetSwTransferProgressReq>();
    const SeqId sid = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(sid, DoPromiseTypeVda(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ara::core::Future<GetSwProcessProgressOutputVda> VdaProvider::GetSwProcessProgress()
{
    ara::core::Promise<GetSwProcessProgressOutputVda> p;
    ara::core::Future<GetSwProcessProgressOutputVda> f = p.get_future();
    incSwProcessProgressCnt();

    Log_Trace(m_paraRef.log) << "vdarequester -> vdaprovider: GetSwProcessProgress";

    auto msgPtr = std::make_unique<VdaGetSwProcessProgressReq>();
    //Log_Trace(m_paraRef.log) << "setMsgId for GetSwProcessProgress";
    const SeqId sid = getEvent().setMsgId(*msgPtr.get());
    //Log_Trace(m_paraRef.log) << "safeMapEmplace for GetSwProcessProgress" << sid;
    safeMapEmplace(sid, DoPromiseTypeVda(std::move(p)));
    //Log_Trace(m_paraRef.log) << "sendEvent for GetSwProcessProgress";
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    //Log_Trace(m_paraRef.log) << "future wait for GetSwProcessProgress";
    f.wait();
    //Log_Trace(m_paraRef.log) << "return future for GetSwProcessProgress";
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resCancelCampaign(const Message& msg)
{
    if (!msg.isError()) {
        constexpr CancelCampaignOutput out{ApplicationErrorType::Ok};

        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<CancelCampaignOutput>* const p = pr.get<ara::core::Promise<CancelCampaignOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<CancelCampaignOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: CancelCampaign() SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] ResCancelCampaign : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<CancelCampaignOutput>* const p = pr.get<ara::core::Promise<CancelCampaignOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<CancelCampaignOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: CancelCampaign() FAILURE: " << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] ResCancelCampaign : nullptr value";
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resAllowCampaign(const Message& msg)
{
    if (!msg.isError()) {
        constexpr AllowCampaignOutput out{ApplicationErrorType::Ok};

        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<AllowCampaignOutput>* const p = pr.get<ara::core::Promise<AllowCampaignOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<AllowCampaignOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: AllowCampaign() SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] ResAllowCampaign : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<AllowCampaignOutput>* const p = pr.get<ara::core::Promise<AllowCampaignOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<AllowCampaignOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: CancelCampaign() FAILURE: " << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] ResAllowCampaign : nullptr value";
        }
    }
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
void VdaProvider::resDriverApproval(const Message& msg)
{
    std::ignore = msg;
    // if (!msg.isError()) {
    //     VdaDriverApprovalRes& vdaRes = static_cast<VdaDriverApprovalRes&>(msg);
    //     DriverApprovalOutput out{ApplicationErrorType::Ok};

    //     auto pr = safeMapAt(vdaRes.getSeqId());
    //     ara::core::Promise<DriverApprovalOutput>* const p = pr.get<ara::core::Promise<DriverApprovalOutput>>();
    //     if (nullptr != p) {
    //         p->set_value(out);
    //         safeMapErase(vdaRes.getSeqId());
    //         Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: DriverApproval SUCCESS";
    //     }
    //     else {
    //         Log_Error(m_paraRef.log) << "[ UCMM ] resDriverApproval : nullptr value";
    //     }
    // }
    // else {
    //     auto pr = safeMapAt(msg.getSeqId());
    //     ara::core::Promise<DriverApprovalOutput>* const p = pr.get<ara::core::Promise<DriverApprovalOutput>>();
    //     if (nullptr != p) {
    //         //p->SetError(msg.getErrCode());
    //         safeMapErase(msg.getSeqId());
    //         //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: DriverApproval ERROR=" << msg.getErrCode().Message();
    //     }
    //     else {
    //         Log_Error(m_paraRef.log) << "[ UCMM ] resDriverApproval : nullptr value";
    //     }
    // }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resGetCampaignHistory(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kVdaGetCampaignHistory) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not VdaGetCampaignHistoryRes msg";
            return;
        }
        const VdaGetCampaignHistoryRes* const vdaRes = static_cast<VdaGetCampaignHistoryRes*>(&msg);
        GetCampaignHistoryOutput out{};
        if (vdaRes != nullptr) {
            out.history = campaignHistoryTypeConvert2Aracom(vdaRes->getHistory());
        }
        else {
            Log_Warn(m_paraRef.log) << "not VdaGetCampaignHistoryRes msg";
        }

        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetCampaignHistoryOutput>* const p = pr.get<ara::core::Promise<GetCampaignHistoryOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetCampaignHistoryOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: GetCampaignHistory() SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetCampaignHistory : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetCampaignHistoryOutput>* const p = pr.get<ara::core::Promise<GetCampaignHistoryOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetCampaignHistoryOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: GetCampaignHistory() FAILURE" << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetCampaignHistory : nullptr value";
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resGetSwClusterDescription(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kVdaGetSwClusterDescription) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not VdaGetSwClusterDescriptionRes msg";
            return;
        }
        const VdaGetSwClusterDescriptionRes* const vdaRes = static_cast<VdaGetSwClusterDescriptionRes*>(&msg);
        GetSwClusterDescriptionOutput out{};
        if (vdaRes != nullptr) {
            out.SoftwareClusterDescriptions = swupdate::utl::vectorTypeConvert<ARATypes::SwDescVectorType, SwDescVectorType>(vdaRes->getSwInfo(), &swDescTypeConvert2AraCom);
        }
        else {
            Log_Warn(m_paraRef.log) << "not VdaGetSwClusterDescriptionRes msg";
        }
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwClusterDescriptionOutput>* const p = pr.get<ara::core::Promise<GetSwClusterDescriptionOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwClusterDescriptionOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwClusterDescription() SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwClusterDescription : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwClusterDescriptionOutput>* const p = pr.get<ara::core::Promise<GetSwClusterDescriptionOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwClusterDescriptionOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwClusterDescription() FAILURE" << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwClusterDescription : nullptr value";
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resGetSwPackageDescription(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kVdaGetSwPackageDescription) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not VdaGetSwPackageDescriptionRes msg";
            return;
        }
        const VdaGetSwPackageDescriptionRes* const vdaRes = static_cast<VdaGetSwPackageDescriptionRes*>(&msg);
        GetSwPackageDescriptionOutput out{};
        if (vdaRes != nullptr) {
            out.Packages = swupdate::utl::vectorTypeConvert<ARATypes::SwDescVectorType, SwDescVectorType>(vdaRes->getSwInfo(), &swDescTypeConvert2AraCom);
        }
        else {
            Log_Warn(m_paraRef.log) << "not VdaGetSwPackageDescriptionRes msg";
        }
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwPackageDescriptionOutput>* const p = pr.get<ara::core::Promise<GetSwPackageDescriptionOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwPackageDescriptionOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwPackageDescription() SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwPackageDescription : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwPackageDescriptionOutput>* const p = pr.get<ara::core::Promise<GetSwPackageDescriptionOutput>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwPackageDescriptionOutput, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            //p->SetError(msg.getErrCode());
            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwPackageDescription() FAILURE" << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwPackageDescription : nullptr value";
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resGetSwTransferProgress(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kVdaGetSwTransferProgress) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not VdaGetSwTransferProgressRes msg";
            return;
        }
        const VdaGetSwTransferProgressRes* const vdaRes = static_cast<VdaGetSwTransferProgressRes*>(&msg);
        GetSwTransferProgressOutputVda out{0};
        if (vdaRes != nullptr) {
            out.progress = vdaRes->getProgress();
        }
        else {
            Log_Warn(m_paraRef.log) << "not VdaGetSwTransferProgressRes msg";
        }

        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwTransferProgressOutputVda>* const p = pr.get<ara::core::Promise<GetSwTransferProgressOutputVda>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwTransferProgressOutputVda, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwTransferProgress(" << static_cast<Int32>(out.progress) << ") SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwTransferProgress : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwTransferProgressOutputVda>* const p = pr.get<ara::core::Promise<GetSwTransferProgressOutputVda>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwTransferProgressOutputVda, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            constexpr GetSwTransferProgressOutputVda out{static_cast<uint8_t>(255)};
            p->set_value(out);

            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwTransferProgress() FAILURE" << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwTransferProgress : nullptr value";
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::resGetSwProcessProgress(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kVdaGetSwProcessProgress) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not VdaGetSwProcessProgressRes msg";
            return;
        }
        const VdaGetSwProcessProgressRes* const vdaRes = static_cast<VdaGetSwProcessProgressRes*>(&msg);
        GetSwProcessProgressOutputVda out{0};
        if (vdaRes != nullptr) {
            out.progress = vdaRes->getProgress();
        }
        else {
            Log_Warn(m_paraRef.log) << "not VdaGetSwProcessProgressRes msg";
        }

        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwProcessProgressOutputVda>* const p = pr.get<ara::core::Promise<GetSwProcessProgressOutputVda>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwProcessProgressOutputVda, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(msg.getSeqId());
            Log_Trace(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwProcessProgress(" << static_cast<Int32>(out.progress) << ") SUCCESS";
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwProcessProgress : nullptr value";
        }
    }
    else {
        auto pr = safeMapAt(msg.getSeqId());
        //ara::core::Promise<GetSwProcessProgressOutputVda>* const p = pr.get<ara::core::Promise<GetSwProcessProgressOutputVda>>();
        auto* const p = &ara::core::get<ara::core::Promise<GetSwProcessProgressOutputVda, ara::core::ErrorCode>>(pr);
        if (nullptr != p) {
            constexpr GetSwProcessProgressOutputVda out{static_cast<uint8_t>(255)};
            p->set_value(out);

            safeMapErase(msg.getSeqId());
            //Log_Warn(m_paraRef.log) << "vdarequester <- vdaprovider: GetSwProcessProgress() FAILURE" << msg.getErrCode().Message();
        }
        else {
            Log_Error(m_paraRef.log) << "[ UCMM ] resGetSwProcessProgress : nullptr value";
        }
    }
}

void VdaProvider::setApprovalState(bool state)
{
    Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: ApprovalRequired = " << state;

    m_currApprState = state;

    // XXX workaround for missing event between OTAClient <--> UCMM
    // Just send approval to UCMM Function Manager directly now.
    {
        bool approval_status = true;
        ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe};

        auto msgPtr = std::make_unique<VdaDriverApprovalReq>(approval_status, std::move(safety_states));

        std::ignore = getEvent().setMsgId(*msgPtr.get());
        getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    }
    // (void)ApprovalRequired.Update(state);
}

void VdaProvider::setCampaignStateInner(CampaignStateType state)
{
    m_curCampState = state;

    // The *Approving states are removed from the spec. Basically, we should not have this "if" at all.
    if ((state != CampaignStateType::kTransferApproving) && (state != CampaignStateType::kProcessApproving) && (state != CampaignStateType::kActivateApproving)) {
        if (state == CampaignStateType::kVehicleChecking) {
            // XXX workaround for missing event between OTAClient <--> UCMM
            // Just send message as what vsmprovider::VehicleCheck() does to UCMM Function Manager directly now.
            // issue an internal message
            bool vehicle_res = true;
            std::unique_ptr<VsmVehicleCheckReq> msgPtr = std::make_unique<VsmVehicleCheckReq>(vehicle_res);
            getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
        }

        std::ignore = CampaignState.Update(state);
        // std::ostringstream oss;
        // oss << "vdarequester <- vdaprovider: CampaignState = " << utl::CampaignStateTypeToString(state);

        // auto res = Persistence::GetInstance()->Store(state);
        // (void)res;
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::setApprovalRequired(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kVdaApprovalRequired) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaApprovalRequiredReq msg";
        return;
    }
    const VdaApprovalRequiredReq* const vdaReq = static_cast<VdaApprovalRequiredReq*>(&msg);
    if (vdaReq != nullptr) {
        setApprovalState(vdaReq->GetApprovalRequiredFlag());
    }
    else {
        Log_Warn(m_paraRef.log) << "not VdaApprovalRequiredReq msg";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::setCampaignState(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kVdaCampaignState) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaCampaignStateReq msg";
        return;
    }
    const VdaCampaignStateReq* const vdaReq = static_cast<VdaCampaignStateReq*>(&msg);
    if (vdaReq != nullptr) {
        setCampaignStateInner(swupdate::utl::enumTypeConvert<ARATypes::CampaignStateType, CampaignStateType>(vdaReq->GetCampaignState()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VdaCampaignStateReq msg";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::setSafetyConditions(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kVdaSafetyConditions) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaSafetyConditionsReq msg";
        return;
    }
    const VdaSafetyConditionsReq* const vdaReq = static_cast<VdaSafetyConditionsReq*>(&msg);
    if (vdaReq != nullptr) {
        setSafetyConditionsInner(swupdate::utl::vectorTypeConvert<ARATypes::SafetyConditionsVectorType, SafetyConditionsVectorType>(vdaReq->getSafetyConditions()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VdaSafetyConditionsReq msg";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaProvider::setSafety(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kVsmSafetyState) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VsmSafetyStateReq msg";
        return;
    }
    const VsmSafetyStateReq* const vdaReq = static_cast<VsmSafetyStateReq*>(&msg);
    if (vdaReq != nullptr) {
        setSafetyStates(swupdate::utl::vectorTypeConvert<ARATypes::SafetyStatesVectorType, SafetyStatesVectorType>(vdaReq->getSafetyStates()));
    }
    else {
        Log_Warn(m_paraRef.log) << "not VsmSafetyStateReq msg";
    }
}

void VdaProvider::setSafetyStates(const SafetyStatesVectorType& state)
{
    m_currSftyStates = state;
    //Log_Debug(m_paraRef.log) << "vdarequester <- vdaprovider: SafetyState=" << (Int32)m_currSftyStates;
    // SafetyState should not be persisted as it always comes from the vehicle package
    std::ignore = SafetyState.Update(state);
}

void VdaProvider::setSafetyConditionsInner(const SafetyConditionsVectorType& safetyConditions)
{
    m_currSftyConds = safetyConditions;

    std::ostringstream oss;
    oss << "vdarequester <- vdaprovider: SafetyConditions = " << toString(m_currSftyConds);
    Log_Debug(m_paraRef.log) << oss.str();

    // SafetyConditions should not be persisted as it always comes from the vehicle package
    std::ignore = SafetyConditions.Update(safetyConditions);
}

void VdaProvider::safeMapEmplace(SeqId seqId, DoPromiseTypeVda&& pr)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}

DoPromiseTypeVda&& VdaProvider::safeMapAt(SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}

void VdaProvider::safeMapErase(SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}
// coco end

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
