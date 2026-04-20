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

using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::NRC_78;
using diagapp::NEG_RESP;
using diagapp::POS_RESP_CLEAR_DTC;
using diagapp::SID_CLEAR_DTC;

namespace diagapp
{
GenericClearDtcUdsServiceAppl::GenericClearDtcUdsServiceAppl(const ara::core::StringView &root_ctx)
    : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x14")}
{
    std::cout << "[INFO] clear dtc constructor called" << std::endl;
}

// PRQA S 2008 5 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericClearDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo &meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = sid;
    std::ignore = request_data;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise{};
    ara::diag::GenericUDSService::OperationOutput output{};
    const std::vector<uint8_t> response_msg{};
    output.responseData = response_msg;

    promise.set_value(output);

    // std::vector<uint8_t> request_msg;
    // std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

    // request_msg.push_back(SID_CLEAR_DTC);   // SID for ClearDTC
    // request_msg.push_back(0xFFU);           // DTCGroupType: All DTCs
    // request_msg.push_back(0xFFU);           // DTCGroupType: All DTCs
    // request_msg.push_back(0xFFU);           // DTCGroupType: All DTCs

    // const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    // if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_CLEAR_DTC)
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

    return promise.get_future();
}
} // namespace diagapp
