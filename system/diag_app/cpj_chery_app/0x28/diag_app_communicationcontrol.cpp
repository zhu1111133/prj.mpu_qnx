#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_communicationcontrol.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp { 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericCommunicationControlUdsServiceAppl::GenericCommunicationControlUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x28"))
{
    std::cout << "[INFO] Communication Control constructor called" << std::endl;
}

GenericCommunicationControlUdsServiceAppl::~GenericCommunicationControlUdsServiceAppl()
{
    std::cout << "[INFO] Communication Control destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericCommunicationControlUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(sid); // service id
    std::uint8_t subfunction_u8 = request_data[0] & 0x7FU;
    request_msg.push_back(subfunction_u8); // sub-function
    request_msg.push_back(request_data[1]); // full communication type
    std::cout << "[INFO] Communication Control request data: " << static_cast<int>(sid) << " " << static_cast<int>(subfunction_u8) << " " << static_cast<int>(request_data[1]) << std::endl;

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
    std::cout << "[INFO] diagapp::ipc_request_response:" << result << std::endl;

    if (result > 0)
    {
        if(response_msg[ARRAY_INDEX_0] == NRC_31)
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            return promise.get_future();
        }
        else
        {
            // Positive response 
            ara::diag::GenericUDSService::OperationOutput output;
            output.responseData = {response_msg[0]};
            promise.set_value(output);
            return promise.get_future();
        }
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}

} // namespace diagapp
