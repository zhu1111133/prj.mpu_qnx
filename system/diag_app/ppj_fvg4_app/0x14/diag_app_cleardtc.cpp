#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_cleardtc.h"

#include <iostream>
#include <chrono> 
#include <thread> 

using diagapp::SID_CLEAR_DTC;
using diagapp::POS_RESP_CLEAR_DTC;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::NRC_78;



namespace diagapp { 
//PRQA S 4632,4331,2008,1800,2427,4117,3803,4208,4070,4102,2017,2323 EOF
namespace
{
constexpr std::size_t kClearDtcRequestLength{3U};
}

GenericClearDtcUdsServiceAppl::GenericClearDtcUdsServiceAppl(const ara::core::StringView& context)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x14")}
{
    std::cout << "[INFO] clear dtc constructor called" << std::endl;
}

GenericClearDtcUdsServiceAppl::~GenericClearDtcUdsServiceAppl() noexcept = default;

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericClearDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
// PRQA S 2008 --
{
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
   if (request_data.size() != kClearDtcRequestLength)
   {
       promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
       return promise.get_future();
   }

   std::vector<std::uint8_t> request_msg;
   uint8_t txid = 0;

   request_msg.push_back(SID_CLEAR_DTC); // SID for ClearDTC
   for (const auto& byte : request_data)
   {
       request_msg.push_back(byte);
   }

    std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);
    if (result == diagapp::IpcResult::Ok && response_msg[0] == NRC_78)
    {
        std::cout << "[0x14] response_msg[0]: "
                  << static_cast<unsigned int>(response_msg[0]) << std::endl;
        txid = response_msg[1];
        std::vector<std::uint8_t> poll_response(MAX_RESP_BUFFER_SIZE);

        while (true)
        {
            std::vector<std::uint8_t> poll_msg;
            poll_msg.push_back(0x14);
            poll_msg.push_back(txid);
            const diagapp::IpcResult poll_result = ipc_request_response(poll_msg, poll_response);
            std::ignore = poll_result;
            if (poll_result == diagapp::IpcResult::Ok && poll_response[0] == NRC_78)
            {
                std::cout << "if [0x14] poll_response[0]: "
                          << static_cast<unsigned int>(poll_response[0]) << std::endl;
                // Still pending
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else if (poll_response[0] == POS_RESP_CLEAR_DTC)
            {
                std::cout << "else if [0x14] poll_response[0]: "
                          << static_cast<unsigned int>(poll_response[0]) << std::endl;
                break;
            }
            else
            {
                std::cout << " last else [0x14] poll_response[0]: "
                          << static_cast<unsigned int>(poll_response[0]) << std::endl;
                // Unexpected response
                break;
            }
        }
        ara::diag::GenericUDSService::OperationOutput output{};
        const std::vector<std::uint8_t> response = {};
        output.responseData = response;
        promise.set_value(output);
        return promise.get_future();
    }
    else
    {
        std::cout << "[0x14] response_msg[0]: "
                  << static_cast<unsigned int>(response_msg[0]) << std::endl;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}



} // namespace diagapp
