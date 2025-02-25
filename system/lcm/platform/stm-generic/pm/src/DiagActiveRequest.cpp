#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "pm/DiagActiveRequest.hpp" /*PRQA S 1060*/

#include "inc/msg_router/MessageRouter.h" /*PRQA S 1060*/ 
#include "inc/Messages.h" /*PRQA S 1060*/


namespace stm{
namespace eh{

static ara::core::StringView TRIGGERIN_DIAG_ACTIVE_REQUEST_INSTANCE = "1";

DiagActiveRequestImpl::DiagActiveRequestImpl()
    : TriggerIn_Diag_Active_RequestSkeleton{ara::com::InstanceIdentifier(TRIGGERIN_DIAG_ACTIVE_REQUEST_INSTANCE)}
{
    LOG_DEBUG;

    const auto result = this->OfferService();
    if (!result.HasValue())
    {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "Diag Active Request offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    else
    {
        LOG_INFO << "Diag Active Request offer service successfully";
    }
}

void DiagActiveRequestImpl::Stop()
{
    LOG_DEBUG;
    static_cast<void>(this->StopOfferService());
}

#ifndef VRTE_R2408
void DiagActiveRequestImpl::DiagActiveRequest()
{
    //LOG_DEBUG;
    ipc::DiagActiveMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}
#else
ara::core::Future<ara::sm::OutputDiagActiveRequest> DiagActiveRequestImpl::DiagActiveRequest()
{
    //LOG_DEBUG;
    ipc::DiagActiveMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}
#endif

}  // namespace eh
}  // namespace stm
