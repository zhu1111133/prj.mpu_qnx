#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "stringutils.hpp" /*PRQA S 1060*/

#include "EcuModeProvider.hpp" /*PRQA S 1060*/
#include "EcuModeHypervisor.hpp" /*PRQA S 1060*/

#include "inc/msg_router/MessageRouter.h" /*PRQA S 1060*/
#include "global_config.hpp" /*PRQA S 1060*/

#include "inc/messages/UpdatingProvidedSocModeReqMsg.h" /*PRQA S 1060*/

namespace stm
{
namespace ecu
{
static ara::core::StringView TRIGGEROUT_ECU_STATE_NOTIFIER_INSTANCE = "1";

// ara::com::MethodCallProcessingMode::kEventSingleThread
EcuModeProvider::EcuModeProvider()
: IEcuModeUpdateReceiver()
, _skeleton{ara::com::InstanceIdentifier(TRIGGEROUT_ECU_STATE_NOTIFIER_INSTANCE)}
, _event_helper{EventId::EventAnonymous}
{
    std::ignore = _skeleton.EcuModeTriggerOut.Update({});
}

void EcuModeProvider::responseEcuModes(msg_loop::SeqId seq_id)
{
    auto holder = _event_helper.Pop<GenericEcuModeNotifierType>(seq_id);
    auto* const promise = holder.GetPromise();
    if (promise != nullptr) {
        GenericEcuModeNotifierType ecu_mode{};

        Helper_BuildEcuModeNotifierType(_hypervisor->_getSocModes(), ecu_mode);
        promise->set_value(ecu_mode);
    } else {
        LOG_WARN << "responseEcuModes promise nullptr, pls check";
        return;
    }
}

void EcuModeProvider::Init()
{
    LOG_DEBUG;
    auto &field = _skeleton.EcuModeTriggerOut;

    std::ignore = field.RegisterGetHandler([this]() -> ara::core::Future<GenericEcuModeNotifierType>
    { 
        return queryEcuMode();
    });

    const auto result = _skeleton.OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "OfferService service successfully";
    }
}

void EcuModeProvider::DeInit()
{
    _skeleton.StopOfferService();
}

void EcuModeProvider::EcuModesUpdated()
{
    LOG_DEBUG;

    for (auto& requester : _ecu_state_requesters) {
        responseEcuModes(requester);
    }
    _ecu_state_requesters.clear();
}

void EcuModeProvider::printEcuModes() const
{
    for (auto& soc : _hypervisor->_getSocModes()) {
        LOG_DEBUG << "soc: " << SysModeType_Enum_To_String(soc);
    }
}

void EcuModeProvider::handleQueryEcuModes(msg_loop::SeqId seq_id)
{
    if (not _hypervisor->_isAllEcuModesReceived()) {
        // wait for the ecu states comming or the timer triggered.
        std::ignore = _ecu_state_requesters.insert(seq_id);
    } else {
        responseEcuModes(seq_id);
    }
    printEcuModes();
}

ara::core::Future<GenericEcuModeNotifierType> EcuModeProvider::queryEcuMode()
{
    LOG_INFO;

    ara::core::Future<GenericEcuModeNotifierType> future;
    _event_helper.HandleFutureTask(std::bind(&EcuModeProvider::handleQueryEcuModes, this, std::placeholders::_1), future);

    return future;
}

}  // namespace ecu
}  // namespace stm

