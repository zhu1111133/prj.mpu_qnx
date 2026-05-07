#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_reportsupportdtc.h"

#include <exception>
#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp 
{ 
namespace {

ara::core::Future<ara::diag::GenericUDSService::OperationOutput>
MakeGeneralProgrammingFailureFuture() noexcept
{
    ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
    promise.SetError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    return promise.get_future();
}

} // namespace

//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericReadDtcUdsServiceAppl::GenericReadDtcUdsServiceAppl(const ara::core::StringView& context)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x19")}
{
    std::cout << "[INFO] DTC constructor called" << std::endl;
}

GenericReadDtcUdsServiceAppl::~GenericReadDtcUdsServiceAppl() noexcept = default;

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericReadDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
// PRQA S 2008 --
{
    try
    {
        std::ignore = meta_info;
        std::ignore = cancellation_handler;

        std::vector<std::uint8_t> request_msg;
        std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

        ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

        request_msg.push_back(sid);
        request_msg.push_back(request_data[0]);

        const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);
        if(result == diagapp::IpcResult::Ok && response_msg[0] == NRC_78)
        {
            std::vector<std::uint8_t> poll_response(MAX_RESP_BUFFER_SIZE, 0U);
            while(true)
            {
                std::vector<std::uint8_t> poll_msg(2U, 0U);

                poll_msg[0] = SID_READ_DTC;
                poll_msg[1] = REPORTSUPPORTEDDTC;
                const diagapp::IpcResult poll_result = ipc_request_response(poll_msg, poll_response);
                if(poll_result == diagapp::IpcResult::Ok)
                {
                    poll_response.resize(static_cast<std::size_t>(poll_response.size()));
                }

                if((poll_result == diagapp::IpcResult::Ok) && (poll_response[0] == NRC_78))
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }
                else if((poll_result == diagapp::IpcResult::Ok) && (poll_response[0] == NRC_CONDITIONS_NOT_CORRECT))
                {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                    break;
                }
                else if(poll_result == diagapp::IpcResult::Ok)
                {
                    ara::diag::GenericUDSService::OperationOutput output{};

                    static_cast<void>(poll_response.insert(poll_response.cbegin(), REPORTSUPPORTEDDTC));
                    output.responseData.assign(poll_response.cbegin(), poll_response.cend());

                    promise.set_value(output);
                    break;
                }
                else
                {
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                    break;
                }
            }
        }
        else
        {
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        return promise.get_future();
    }
    catch (const std::exception&)
    {
        return MakeGeneralProgrammingFailureFuture();
    }
}

} // namespace diagapp
