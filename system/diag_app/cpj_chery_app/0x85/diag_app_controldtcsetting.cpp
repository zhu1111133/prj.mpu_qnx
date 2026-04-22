#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_controldtcsetting.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp { 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericControlDtcSettingUdsServiceAppl::GenericControlDtcSettingUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x85"))
{
    std::cout << "[INFO] Control DTC setting constructor called" << std::endl;
}

GenericControlDtcSettingUdsServiceAppl::~GenericControlDtcSettingUdsServiceAppl()
{
    std::cout << "[INFO] Control DTC setting destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericControlDtcSettingUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = sid;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    std::vector<uint8_t> request_msg;
    uint8_t txid = 0;

    request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
    std::uint8_t subfunction_u8 = request_data[0] & 0x7FU;
    request_msg.push_back(subfunction_u8); // sub-function
    std::cout << "[INFO] Control DTC setting request data: " << static_cast<int>(subfunction_u8) << std::endl;

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

    std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
    std::cout << "[INFO] diagapp::ipc_request_response:" << result << std::endl;
    std::cout << "[INFO] response_msg 0: " << static_cast<int>(response_msg[0]) << std::endl;

    if (result > 0)
    {
        txid = response_msg[1];

        while (response_msg[0] == NRC_78)
        {
            std::vector<uint8_t> poll_msg;
            poll_msg.push_back(SID_CONTROL_DTC);
            poll_msg.push_back(txid);
            response_msg.resize(MAX_RESP_BUFFER_SIZE);
            std::int32_t poll_result = diagapp::ipc_request_response(poll_msg, response_msg);
            std::ignore = poll_result;
            if (response_msg[0] == NRC_78)
            {
                // Still pending
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else if (response_msg[0] == POS_RESP_CONTROL_DTC)
            {
                break;
            }
            else
            {
                /// do nothing
            }
        }
        ara::diag::GenericUDSService::OperationOutput output;
        output.responseData = {request_data[0]};
        promise.set_value(output);
        return promise.get_future();
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}
} // namespace diagapp
