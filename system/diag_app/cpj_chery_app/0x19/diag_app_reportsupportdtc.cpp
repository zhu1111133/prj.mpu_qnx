#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_reportsupportdtc.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp { 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericReadDtcUdsServiceAppl::GenericReadDtcUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x19"))
{
    std::cout << "[INFO] DTC constructor called" << std::endl;
}

GenericReadDtcUdsServiceAppl::~GenericReadDtcUdsServiceAppl()
{
    std::cout << "[INFO] dtc destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericReadDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    std::vector<uint8_t> request_msg;
    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

    const std::uint8_t t_subFunction = request_data[0];

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    request_msg.push_back(sid);
    request_msg.push_back(t_subFunction);

    if ((t_subFunction == REPORT_NUMBER_OF_DTC_BY_STATUS_MASK) ||
        (t_subFunction == REPORT_DTC_BY_STATUS_MASK))
    {
        if (request_data.size() != 2)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
            return promise.get_future();
        }
    
        request_msg.push_back(request_data[1]);
    }
    else if ((t_subFunction == REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER) ||
                (t_subFunction == REPORT_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER))
    {
        if (request_data.size() != 5)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
            return promise.get_future();
        }

        request_msg.push_back(request_data[1]);
        request_msg.push_back(request_data[2]);
        request_msg.push_back(request_data[3]);
        request_msg.push_back(request_data[4]);
    }
    else if (t_subFunction == REPORT_SUPPORTED_DTC)
    {
        if (request_data.size() != 1)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
            return promise.get_future();
        }
    }
    else
    {
        /// do nothing
    }

    std::int32_t result = ipc_request_response(request_msg, response_msg);
    std::vector<uint8_t> response = {};

    if (result > 0)
    {
        while (response_msg[0] == NRC_78)
        {
            std::vector<uint8_t> poll_msg;
            poll_msg.push_back(SID_READ_DTC);
            poll_msg.push_back(t_subFunction);
            response_msg.resize(MAX_RESP_BUFFER_SIZE);
            std::int32_t poll_result = ipc_request_response(poll_msg, response_msg);
            std::ignore = poll_result;
            if (response_msg[0] == NRC_78)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else
            {
                break;
            }
        }

        if (response_msg[0] == NRC_22)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }
        else if (response_msg[0] == NRC_31)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        }
        else
        {
            ara::diag::GenericUDSService::OperationOutput output;

            static_cast<void>(response_msg.insert(response_msg.cbegin(), t_subFunction));
            output.responseData.assign(response_msg.cbegin(), response_msg.cend());

            promise.set_value(output);
        }
    }
    else
    {
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    return promise.get_future();
}

} // namespace diagapp
