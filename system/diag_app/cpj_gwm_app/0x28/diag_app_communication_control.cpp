#include "diag_app_communication_control.h"

#include "diag_app_ipc.h"

#include <ara/core/error_code.h>
#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>

#include <iostream>
#include <vector>

namespace {

constexpr std::uint8_t SID_COMMUNICATION_CONTROL = 0x28U;
constexpr std::uint8_t POSITIVE_RESPONSE_OFFSET = 0x40U;
constexpr std::uint8_t NEGATIVE_RESPONSE_SID = 0x7FU;
constexpr std::size_t UDS_MIN_SUBFUNCTION_LEN = 1U;

bool IsSupportedSid(const std::uint8_t sid)
{
    return (sid == SID_COMMUNICATION_CONTROL);
}

} // namespace

namespace diagapp {

DiagnosticCommunicationControlHandler::DiagnosticCommunicationControlHandler(const ara::core::StringView& root_ctx)
    : ara::diag::GenericUDSService(
          ara::core::InstanceSpecifier(
              ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/DiagnosticCommunicationControl28"))
{
    std::cout << "[INFO] DiagnosticCommunicationControlHandler constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput>
DiagnosticCommunicationControlHandler::HandleMessage(std::uint8_t sid,
                                                     ara::core::Span<const std::uint8_t> requestData,
                                                     const ara::diag::MetaInfo& metaInfo,
                                                     ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
    ara::diag::GenericUDSService::OperationOutput operationOutput{};

    if (!g_ipc_is_ready) {
        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        return promise.get_future();
    }

    if (!IsSupportedSid(sid)) {
        promise.SetError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported);
        return promise.get_future();
    }

    if (requestData.size() < UDS_MIN_SUBFUNCTION_LEN) {
        promise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        return promise.get_future();
    }

    // std::vector<std::uint8_t> requestMsg;
    // requestMsg.reserve(requestData.size() + 1U);
    // requestMsg.push_back(sid);
    // requestMsg.insert(requestMsg.end(), requestData.begin(), requestData.end());

    // std::vector<std::uint8_t> responseMsg(MAX_RESP_BUFFER_SIZE);
    // const int recvLen = ipc_request_response(requestMsg, responseMsg);

    // if ((recvLen > 0) && !responseMsg.empty()) {
    //     const std::uint8_t expectedPosSid = static_cast<std::uint8_t>(sid + POSITIVE_RESPONSE_OFFSET);
    //     if (responseMsg[0U] == expectedPosSid) {
    //         operationOutput.responseData.assign(responseMsg.begin() + 1, responseMsg.end());
    //         promise.set_value(operationOutput);
    //         return promise.get_future();
    //     }

    //     if ((responseMsg[0U] == NEGATIVE_RESPONSE_SID) && (responseMsg.size() >= 3U) && (responseMsg[1U] == sid)) {
    //         promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(responseMsg[2U])));
    //         return promise.get_future();
    //     }
    // }

    // promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
    // return promise.get_future();


    promise.set_value(operationOutput);
    return promise.get_future();
}

} // namespace diagapp
