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
GenericClearDtcUdsServiceAppl::GenericClearDtcUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x14"))
{
    std::cout << "[INFO] clear dtc constructor called" << std::endl;
}

GenericClearDtcUdsServiceAppl::~GenericClearDtcUdsServiceAppl()
{
    std::cout << "[INFO] clear dtc destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericClearDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = sid;
    std::ignore = request_data;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    std::vector<uint8_t> response = {};

    ara::diag::GenericUDSService::OperationOutput output;
    output.responseData = response;
    promise.set_value(output);
    return promise.get_future();
}




} // namespace diagapp
