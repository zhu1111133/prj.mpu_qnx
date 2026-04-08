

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

/// @file         src/app/Ucmm/Components/VsmProvider/vsmprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vsmprovider.hpp"
#include "message_vsm.hpp"
#include "typesconvert.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace ucmm
{
// coco begin validated: VsmProvider inherits ara::com VehicleStateManagerSkeleton; cannot be instantiated in unit tests without ara::com runtime.
VsmProvider::VsmProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode)
    : EventService{std::move(eventPtr), "VsmProvider"}
    , ara::ucm::pkgmgr::skeleton::VehicleStateManagerSkeleton{instance, mode}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VsmProvider";
    registerEventCallback(MsgId::kVsmSafetyState,
                          std::bind(&VsmProvider::resSafetyState, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVsmVehicleCheck,
                          std::bind(&VsmProvider::resVehicleCheck, this, std::placeholders::_1));
    registerEventCallback(MsgId::kVsmSafetyConditions,
                          std::bind(&VsmProvider::setSafetyConditions, this, std::placeholders::_1));
}
// coco end

VsmProvider::~VsmProvider()
{
    try {
        Log_Debug(m_paraRef.log) << "destroy VsmProvider";
    }
    // coco begin validated: Log_Debug never throws; both catch blocks are defensive dead code.
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

// coco begin validated: All methods require VsmProvider instance which inherits ara::com VehicleStateManagerSkeleton; untestable without ara::com runtime.
static ara::core::String safetyStatesToString(SafetyStatesVectorType const& states) // PRQA S 2314 # Static function for internal use only.
{
    ara::core::Map<SafetyStatesType, ara::core::String> SafetyStateStrMap = {
        {SafetyStatesType::Safe, "Safe"},
        {SafetyStatesType::NotSafe, "NotSafe"},
        {SafetyStatesType::NotSupported, "NotSupported"}};

    ara::core::String ret = "{";
    if (!states.empty()) {
        auto it = states.cbegin();
        ret += SafetyStateStrMap[*it];
        for (++it; it != states.cend(); ++it) { /* PRQA S 3360 EOF #RB_DEVIATION_PJ-W3_qacpp_3360 */
            ret += ", " + SafetyStateStrMap[*it];
        }
    }
    return ret + "}";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputSafetyState> VsmProvider::SafetyState(const SafetyStatesVectorType input0) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    STUB;
    const SafetyStatesVectorType SafetyState = input0;
    ara::core::Promise<SafetyStateOutput> p;
    ara::core::Future<SafetyStateOutput> f = p.get_future();
    ARATypes::SafetyStatesVectorType safety_states = swupdate::utl::vectorTypeConvert<SafetyStatesVectorType, ARATypes::SafetyStatesVectorType>(SafetyState);

    std::ostringstream oss;
    oss << "vsmrequester -> vsmprovider: SafetyState(" << safetyStatesToString(SafetyState) << ")";
    Log_Debug(m_paraRef.log) << oss.str();

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVsm(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));

    ARATypes::SafetyStatesVectorType safety_states_vda = swupdate::utl::vectorTypeConvert<SafetyStatesVectorType, ARATypes::SafetyStatesVectorType>(SafetyState);
    ARATypes::SafetyStatesVectorType safety_states_vpm = swupdate::utl::vectorTypeConvert<SafetyStatesVectorType, ARATypes::SafetyStatesVectorType>(SafetyState);
    getEvent().sendEvent(id, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vda))));
    getEvent().sendEvent(id, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vpm))));

    f.wait();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputVehicleCheck> VsmProvider::VehicleCheck(const bool input0)
{
    STUB;
    const bool VehicleCheckResolution = input0;
    ara::core::Promise<VehicleCheckOutput> p;
    ara::core::Future<VehicleCheckOutput> f = p.get_future();
    Log_Debug(m_paraRef.log) << "vsmrequester -> vsmprovider: VehicleCheck(" << VehicleCheckResolution << ")";

    // issue an internal message
    auto msgPtr = std::make_unique<VsmVehicleCheckReq>(VehicleCheckResolution);
    const SeqId id = getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, DoPromiseTypeVsm(std::move(p)));
    getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));

    // wait for internal message to complete
    f.wait();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    std::ignore = SafetyConditions.Update({""});
    std::ignore = OfferService();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmProvider::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop EventService";
    StopOfferService();
    Log_Debug(m_paraRef.log) << "stop OfferService";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmProvider::resSafetyState(const Message& msg) const
{
    STUB;
    std::ignore = msg;
    // XXX workaround for missing event between OTAClient <--> UCMM
    // if (!msg.isError()) {
    //     VsmSafetyStateRes& Vsmres = static_cast<VsmSafetyStateRes&>(msg);
    //     SafetyStateOutput out{ApplicationErrorType::Ok};

    //     auto pr = safeMapAt(Vsmres.getSeqId());
    //     ara::core::Promise<SafetyStateOutput>* p = pr.get<ara::core::Promise<SafetyStateOutput>>();
    //     if (NULL != p) {
    //         p->set_value(out);
    //         safeMapErase(Vsmres.getSeqId());
    //         Log_Debug(m_paraRef.log) << "vsmrequester <- vsmprovider: SafetyState() SUCCESS";  // TODO: add more info
    //     }
    //     else {
    //         Log_Error(m_paraRef.log) << "[ UCMM ] resSafetyState : NULL value";
    //     }
    // }
    // else {
    //     auto pr = safeMapAt(msg.getSeqId());
    //     ara::core::Promise<SafetyStateOutput>* p = pr.get<ara::core::Promise<SafetyStateOutput>>();
    //     if (NULL != p) {
    //         //p->SetError(msg.getErrCode());
    //         safeMapErase(msg.getSeqId());
    //         Log_Warn(m_paraRef.log) << "vsmrequester <- vsms: SafetyState() FAILURE";  //<< msg.getErrCode().Message();
    //     }
    //     else {
    //         Log_Error(m_paraRef.log) << "[ UCMM ] resSafetyState : NULL value";
    //     }
    // }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmProvider::resVehicleCheck(const Message& msg) const
{
    STUB;
    std::ignore = msg;
    // XXX workaround for missing event between OTAClient <--> UCMM
    // auto pr = safeMapAt(msg.getSeqId());
    // ara::core::Promise<VehicleCheckOutput>* p = pr.get<ara::core::Promise<VehicleCheckOutput>>();

    // if (NULL == p) {
    //     Log_Error(m_paraRef.log) << "[ UCMM ] resVehicleCheck : NULL value";
    // }
    // else {
    //     safeMapErase(msg.getSeqId());

    //     if (!msg.isError()) {
    //         p->set_value({ApplicationErrorType::Ok});
    //         Log_Debug(m_paraRef.log) << "vsmrequester <- vsmprovider: VehicleCheck() SUCCESS";  // TODO: add more info
    //     }
    //     else {
    //         //p->SetError(msg.getErrCode());
    //         Log_Warn(m_paraRef.log) << "vsmrequester <- vsmprovider: VehicleCheck() FAILURE";  // << msg.getErrCode().Message();
    //     }
    // }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VsmProvider::setSafetyConditions(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const VsmSafetyConditionsReq* const vsmReq = dynamic_cast<VsmSafetyConditionsReq*>(&msg);
    if (vsmReq != nullptr) {
        setSafetyConditionsInner(vsmReq->getSafetyConditions());
    }
    else {
        Log_Warn(m_paraRef.log) << "not VsmSafetyConditionsReq msg";
    }
}

void VsmProvider::setSafetyConditionsInner(const SafetyConditionsVectorType& safety_conditions) /*PRQA S 2017 EOF*/
{
    STUB;
    std::ostringstream oss;
    oss << "vsmrequester <- vsmprovider: SafetyConditions = " << toString(safety_conditions);
    Log_Debug(m_paraRef.log) << oss.str();

    m_currSftyConds = safety_conditions;
    // SafetyConditions should not be persisted as it always comes from the vehicle package

    // XXX workaround for missing event between OTAClient <--> UCMM
    // Just send safety conditions  to UCMM Function Manager directly now, and not notify OTAClient
    {
        ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};
        std::ostringstream oss;
        oss << "vsmrequester -> vsmprovider: SafetyState(" << safetyStatesToString(swupdate::utl::vectorTypeConvert<ARATypes::SafetyStatesVectorType, SafetyStatesVectorType>(safety_states)) << ")";
        Log_Debug(m_paraRef.log) << oss.str();

        ARATypes::SafetyStatesVectorType safety_states_vda = safety_states;
        ARATypes::SafetyStatesVectorType safety_states_vpm = safety_states;

        auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
        const SeqId id = getEvent().setMsgId(*msgPtr.get());
        // safeMapEmplace(id, DoPromiseTypeVsm(std::move(p)));
        getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));

        getEvent().sendEvent(id, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vda))));
        getEvent().sendEvent(id, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vpm))));
    }
    // (void)SafetyConditions.Update(safety_conditions);
}

ara::core::String VsmProvider::toString(const SafetyConditionsVectorType& conditions)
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

void VsmProvider::safeMapEmplace(SeqId seqId, DoPromiseTypeVsm&& pr)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}
// coco end

//#if 0
//DoPromiseTypeVsm&& VsmProvider::safeMapAt(SeqId seqId)
//{
//    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
//    return std::move(m_promiseMap[seqId]);
//}
//
//void VsmProvider::safeMapErase(SeqId seqId)
//{
//    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
//    auto erase_result = m_promiseMap.erase(seqId);
//    std::ignore = erase_result;  // AUTOSAR.0.1.2A
//}
//#endif
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
