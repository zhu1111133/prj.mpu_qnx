#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "diag_reset_request_impl.hpp"

// Event definition for this interface
#include "ecucfg/specificprojectconfig.hpp"
#include "stringutils.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"


#include <chrono>
#include <thread>

namespace stm
{
namespace eh
{

constexpr const uint8_t DIAG_HARD_RESET = 0x01;
constexpr const uint8_t DIAG_SOFT_RESET = 0x03;
constexpr const uint8_t INVALID_RESET = 0x00;

static ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_DIAG_RESET = "1";

CDiagResetRequestImpl::CDiagResetRequestImpl(const ecucfg::CIConfigManager &f_ecucfg, persistency::CIPersistencyHandler &f_persistency)
  : ara::sm::skeleton::TriggerIn_Diag_Reset_RequestSkeleton(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_DIAG_RESET),
                               ara::com::MethodCallProcessingMode::kEventSingleThread)
  , _reset_type{INVALID_RESET}
  , _request_flag{false}
{
    LOG_DEBUG;
    std::ignore = f_ecucfg;
    std::ignore = f_persistency;

    const auto result = this->OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "Diag Reset Request offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "Diag Reset Request offer service successfully";
    }
}

void CDiagResetRequestImpl::Stop()
{
    LOG_DEBUG;
    this->StopOfferService();
}

ara::core::Future<ara::sm::OutputDiagResetRequest>  CDiagResetRequestImpl::DiagResetRequest(const ara::sm::diagResetType reqResetType)
{
    LOG_DEBUG;
 
    ara::core::Promise<ara::sm::OutputDiagResetRequest> promise{};
    ara::core::Future<ara::sm::OutputDiagResetRequest> future = promise.get_future();
    ara::sm::OutputDiagResetRequest result{};

    if (false == _request_flag.load()) {
        _request_flag.store(true);
  
        if (reqResetType == ara::sm::diagResetType::Soft_Reset) {
            LOG_INFO << "ECU Reset Request reset_type : SoftReset";
            result.retVal = ara::sm::retValuetype::Accept;
            _reset_type = DIAG_SOFT_RESET;
        } else if (reqResetType == ara::sm::diagResetType::HardReset) {
            LOG_INFO << "ECU Reset Request reset_type : HardReset";
            result.retVal = ara::sm::retValuetype::Accept;
            _reset_type = DIAG_HARD_RESET;
        } else {
            LOG_ERROR << "ECU Reset Request reset_type : NOT supported";
            //promise.SetError(ara::sm::retValuetype::Reject);
            result.retVal = ara::sm::retValuetype::Reject;
            // Fill result with appropriate data
            promise.set_value(result);
            return future;
        }

        handleResetRequestToMcu();
        
        // Fill result with appropriate data
        promise.set_value(result);
        return future;
    } else {
        result.retVal = ara::sm::retValuetype::RequestBefore;
        // Fill result with appropriate data
        promise.set_value(result);
        //promise.SetError(ara::sm::retValuetype::RequestBefore);
        return future;
    }
}


void CDiagResetRequestImpl::handleResetRequestToMcu() const
{
    LOG_DEBUG;

    ipc::ResetReqMsg resetMsg(_reset_type);
    ipc::MessageRouter::getInstance()->SendMessage(resetMsg);
}

}  // namespace eh
}  // namespace stm
