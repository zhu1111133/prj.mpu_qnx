#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_readdtc.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp 
{ 
GenericReadDtcUdsServiceAppl::GenericReadDtcUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x19")}
{
    std::cout << "[INFO] DTC constructor called" << std::endl;
}

// PRQA S 2008 5 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericReadDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = sid;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise{};
    ara::diag::GenericUDSService::OperationOutput output{};
    std::vector<uint8_t> response{};
    // std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

    if (request_data.size() > 0) 
    {
        const std::uint8_t t_subFunction = request_data[0];
        if (SUBFUNC_READ_REPORT_DTC_BY_STATUS_MASK == t_subFunction) 
        {
            response.push_back(t_subFunction);
            response.push_back(static_cast<std::uint8_t>(request_data[1])); // DTCStatusMask
        }
        else if (SUBFUNC_READ_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUM == t_subFunction) 
        {
            response.push_back(t_subFunction);
            response.push_back(static_cast<std::uint8_t>(request_data[1])); // DTC Number
            response.push_back(static_cast<std::uint8_t>(request_data[2])); // DTC Number
            response.push_back(static_cast<std::uint8_t>(request_data[3])); // DTC Number
            response.push_back(static_cast<std::uint8_t>(0x00)); // statusOfDTC
        }
        else if (SUBFUNC_READ_REPORT_SUPPORTED_DTC == t_subFunction)
        {
            response.push_back(t_subFunction);
            response.push_back(0x00); // No DTCs reported
        }
        else
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        }

        output.responseData = response;
        promise.set_value(output);

        // request_msg.push_back(SID_READ_DTC);   // SID for ReadDTC
        // request_msg.insert(request_msg.end(), request_data.begin(), request_data.end()); // Append the request data

        // const int32_t result = ipc_diag_request_response(request_msg, response_msg);

        // if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DTC)
        // {
        //     output.responseData = response_msg;
        //     promise.set_value(output);
        // }
        // else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP)
        // {
        //     promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
        // }
        // else
        // {
        //     promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        // }
    } 
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
    }

    return promise.get_future();
}

} // namespace diagapp
