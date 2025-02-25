#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "UpdateRequestSkeletonImpl.hpp"

#include "evt/message_fgm.hpp"
#include "evt/message_sh.hpp"

#include "stringutils.hpp"

using ara::com::InstanceIdentifier;
using ara::core::Future;
using ara::core::Promise;

using ara::sm::update_request::OutputStartUpdateSession;
using ara::sm::update_request::OutputStopUpdateSession;


using ara::sm::update_request::skeleton::UpdateRequestSkeleton;


namespace stm
{
namespace eh
{
static ara::core::StringView ARACOM_INSTANCEID_UPDATE_REQUEST                   = "1";

UpdateRequestSkeletonImpl::UpdateRequestSkeletonImpl(
    persistency::CIPersistencyHandler &persistency)
: UpdateRequestSkeleton(InstanceIdentifier(ARACOM_INSTANCEID_UPDATE_REQUEST),
    ara::com::MethodCallProcessingMode::kEventSingleThread)
, _event_helper{EventId::EventUpdateRequest}
, _persistency{persistency}
{
    _event_helper.RegisterEventCallback(MsgId::kAliveTokenReq,
        std::bind(&UpdateRequestSkeletonImpl::handleAliveTokenReqMsg, this, std::placeholders::_1));

    readDB();
}

void UpdateRequestSkeletonImpl::readDB()
{
    // Start offering the ara::com service if persistency initialization is successful
    if (_persistency.isInitPerSuccess()) {
        LOG_DEBUG << "Starting service for UpdateRequest interface";
    } else {
        LOG_ERROR << "Not offering service for UpdateRequest, because persistency initialization was not successful";
    }

    if (_persistency.isUpdateSessionActive()) {
        LOG_INFO << "Update Session :: Clone is running.";
        _is_update_session_active = true;

        // clone flag will be read and reset
        _persistency.store(false);
    } else {
        LOG_INFO << "Update Session :: Clone is not running.";
        _is_update_session_active = false;
    }
}

void UpdateRequestSkeletonImpl::Start()
{
    _event_helper.Start();

    const auto res = OfferService();
    if (res) {
        LOG_INFO << "Update Request Skeleton offer service successfully";
    } else {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "Update Request Skeleton offer service failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

void UpdateRequestSkeletonImpl::Stop()
{
    StopOfferService();
    _event_helper.Stop();
}

UpdateRequestSkeletonImpl::~UpdateRequestSkeletonImpl()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void UpdateRequestSkeletonImpl::handleAliveTokenReqMsg(const Message &msg) const
{
    std::ignore = msg;

    _event_helper.SendEventTo<EventId::EventSuperVision>(std::make_unique<evt::AliveTokenRsp>("EventUpdateRequest"));
}
#ifndef VRTE_R2408 
ara::core::Future<ara::sm::update_request::OutputStartUpdateSession> UpdateRequestSkeletonImpl::StartUpdateSession()
{
    LOG_INFO << "UpdateRequest::RequestUpdateSession() received"; /** \note Log used for QT */
    constexpr updateRequestResult ret{updateRequestResult::kAccept};

    _persistency.store(true);

    Promise<ara::sm::update_request::OutputStartUpdateSession> promise;
    promise.set_value(OutputStartUpdateSession{ret});
    return promise.get_future();
}


ara::core::Future<ara::sm::update_request::OutputStopUpdateSession> UpdateRequestSkeletonImpl::StopUpdateSession()
{
    LOG_INFO << "UpdateRequest::StopUpdateSession() received"; /** \note Log used for QT */

    constexpr updateRequestResult ret{updateRequestResult::kAccept};

    _persistency.store(false);

    LOG_INFO << "UpdateRequest::set updateRunning false";

    Promise<ara::sm::update_request::OutputStopUpdateSession> promise;
    promise.set_value(OutputStopUpdateSession{ret});
    return promise.get_future();
}
#else
Future<OutputStartUpdateSession> UpdateRequestSkeletonImpl::StartUpdateSession()
{
    LOG_INFO << "UpdateRequest::RequestUpdateSession() received"; /** \note Log used for QT */
    updateRequestResult ret{updateRequestResult::kAccept};

    _persistency.store(true);

    Promise<OutputStartUpdateSession> promise;
    promise.set_value(OutputStartUpdateSession{ret});
    return promise.get_future();
}


Future<OutputStopUpdateSession> UpdateRequestSkeletonImpl::StopUpdateSession()
{
    LOG_INFO << "UpdateRequest::StopUpdateSession() received"; /** \note Log used for QT */

    updateRequestResult ret{updateRequestResult::kAccept};

    _persistency.store(false);

    LOG_INFO << "UpdateRequest::set updateRunning false";

    Promise<OutputStopUpdateSession> promise;
    promise.set_value(OutputStopUpdateSession{ret});
    return promise.get_future();
}
#endif

}  // namespace eh
}  // namespace stm

