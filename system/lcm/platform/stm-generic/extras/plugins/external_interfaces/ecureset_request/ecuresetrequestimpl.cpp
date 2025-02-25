#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "ecuresetrequestimpl.hpp"

// Event definition for this interface
#include "ecucfg/specificprojectconfig.hpp"
#include "stringutils.hpp"

#include "evt/message_osm.hpp"
#include "evt/message_fgm.hpp"
#include "evt/message_sh.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

#include "ara/diag/diag_error_domain.h"

#include <chrono>
#include <thread>

namespace stm
{
using msg_loop::EventId;
namespace eh
{

CEcuResetRequestImpl::CEcuResetRequestImpl(
const ecucfg::CIConfigManager &f_ecucfg,
const std::string &f_port,
persistency::CIPersistencyHandler &f_persistency)     /*PRQA S 4283*/
: ara::diag::EcuResetRequest(ara::core::InstanceSpecifier(f_port))
, _event_helper{EventId::EventEcuResetRequest}
{
    LOG_DEBUG;
    std::ignore = f_ecucfg;
    std::ignore = f_persistency;
    _event_helper.RegisterEventCallback(MsgId::kAliveTokenReq, std::bind(&CEcuResetRequestImpl::handleAliveTokenReqMsg, this, std::placeholders::_1));

    _event_helper.Start();

    // enable the DM to forward request messages to this handler
    // Since there is nothing we can do if an error occurs, ignore it.
    const auto result = this->Offer();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "Ecu Reset Request offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "Ecu Reset Request offer service successfully";
    }
}

void CEcuResetRequestImpl::Stop()
{
    LOG_DEBUG;
    _event_helper.Stop();
}

void CEcuResetRequestImpl::handleAliveTokenReqMsg(Message &msg) /*PRQA S 4285, 4283*/
{
    std::ignore = msg;

    _event_helper.SendEventTo<EventId::EventSuperVision>(std::make_unique<evt::AliveTokenRsp>("EventEcuResetRequest"));
}

ara::core::Future<void> CEcuResetRequestImpl::EnableRapidShutdown(
    bool enable,
    const ara::diag::MetaInfo& metaInfo,
    ara::diag::CancellationHandler cancellationHandler) /*PRQA S 2009*/
{
    std::ignore =  enable;
    std::ignore =  metaInfo;
    std::ignore =  cancellationHandler;
    LOG_DEBUG;

    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}

void CEcuResetRequestImpl::handleRequestReset(ara::diag::ResetRequestType reset_type, msg_loop::SeqId seq_id)
{
    if (reset_type == ara::diag::ResetRequestType::kSoftReset) {
        LOG_INFO << "ECU Reset Request reset_type : SoftReset";
        _reset_type = SOFT_RESET;
    } else if (reset_type == ara::diag::ResetRequestType::kHardReset) {
        LOG_INFO << "ECU Reset Request reset_type : HardReset";
        _reset_type = HARD_RESET;
    } else if (reset_type == ara::diag::ResetRequestType::kKeyOffOnReset) {
        LOG_ERROR << "ECU Reset Request reset_type : KeyOffOnReset, NOT supported";
        _reset_type = INVALID_RESET;
    } else {
        assert(reset_type == ara::diag::ResetRequestType::kCustomReset);
        LOG_ERROR << "ECU Reset Request reset_type : CustomReset, NOT supported";
        _reset_type = INVALID_RESET;
    }

    auto holder = _event_helper.Pop<void>(seq_id);
    auto* const promise = holder.GetPromise();
    if (promise != nullptr) {
        if (_reset_type == INVALID_RESET) {
            promise->SetError(ara::diag::DiagErrc::kCustomResetTypeNotSupported);
            return;
        }

        promise->set_value();
    } else {
        LOG_ERROR << "handleRequestReset promise nullptr, pls check";
        return;
    }
}

ara::core::Future<void> CEcuResetRequestImpl::RequestReset(
    ara::diag::ResetRequestType resetType,
    ara::core::Optional<std::uint8_t> id,
    const ara::diag::MetaInfo& metaInfo,
    ara::diag::CancellationHandler cancellationHandler) /*PRQA S 2009*/
{
    std::ignore = id;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    LOG_DEBUG;
    ara::core::Future<void> future;
    _event_helper.HandleFutureTask(std::bind(&CEcuResetRequestImpl::handleRequestReset, this, resetType, std::placeholders::_1), future);     /*PRQA S 4126*/

    return future;
}


void CEcuResetRequestImpl::handleResetRequestToMcu() const
{
    LOG_DEBUG;

    if (_reset_type == INVALID_RESET) {
        LOG_ERROR << "reset reset_type invalid ,reset request to MCU failed, pls check";
        return;
    } else {
        ipc::ResetReqMsg resetMsg(_reset_type);
        ipc::MessageRouter::getInstance()->SendMessage(resetMsg);
    }
}


void CEcuResetRequestImpl::ExecuteReset(const ara::diag::MetaInfo &metaInfo)        /*PRQA S 4899*/
{
    std::ignore =  metaInfo;

    _event_helper.PostTask(std::bind(&CEcuResetRequestImpl::handleResetRequestToMcu, this));
}

}  // namespace eh
}  // namespace stm
