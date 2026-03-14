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
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    if (request_data.size() > 0) 
    {
        const std::vector<std::uint8_t> reqData{request_data.begin(), request_data.end()};
        std::vector<uint8_t> response;
        response.push_back(reqData[0]);
        
        ara::diag::GenericUDSService::OperationOutput output;
        output.responseData = response;
        
        promise.set_value(output);
        return promise.get_future();
    } 
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        return promise.get_future();
    }
}

} // namespace diagapp
