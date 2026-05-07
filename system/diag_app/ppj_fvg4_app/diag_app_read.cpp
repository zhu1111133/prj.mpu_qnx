#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>
#include <ara/diag/conversation.h>  
#include <ara/core/promise.h>
#include <vector>
#include <exception>
#include <cstdlib>

using diagapp::SID_READ_DID;
using diagapp::POS_RESP_READ_DID;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;
namespace diagapp {

namespace {

ara::core::Future<DataIdentifier_MyPort::Output> MakeGeneralProgrammingFailureFuture() noexcept
{
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;
    promise.SetError(static_cast<ara::diag::DiagUdsNrcErrc>(0x72));
    return promise.get_future();
}

ara::core::Future<DataIdentifier_MyPort::Output> MakeConditionsNotCorrectFuture()
{
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;
    promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
    return promise.get_future();
}

} // namespace

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort{
        ara::core::InstanceSpecifier{
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"},
        {ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

Read_OTA_Mode::Read_OTA_Mode(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort{
        ara::core::InstanceSpecifier{
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_OTA_Mode_0459_data"},
        {ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] Read_OTA_Mode constructor called" << std::endl;
}

Read_Active_Session::Read_Active_Session(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort{
        ara::core::InstanceSpecifier{
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_Read_Active_Session"},
        {ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] Read active session constructor called" << std::endl;
}


// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<DataIdentifier_MyPort::Output> Read_OTA_Mode::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
// PRQA S 2008 --
{
    try
    {
        std::ignore = meta_info;
        std::ignore = cancellation_handler;
        DataIdentifier_MyPort::Output output{};
        ara::core::Promise<DataIdentifier_MyPort::Output> promise;

        // Try to set OTA flag
        const int ret = system("sh -c 'echo ABFC > /ota/ota_mode_signature.txt'"); //PRQA S 2427, 5024, 5031, 5368
        if (ret != 0)
        {
            return MakeConditionsNotCorrectFuture();
        }

        g_reset_flag = true;
        output.value = 0x00; // success payload
        promise.set_value(output);
        return promise.get_future();
    }
    catch (const std::exception&)
    {
        return MakeGeneralProgrammingFailureFuture();
    }

}


// PRQA S 2008 ++
// Justification: ara::diag::CancellationHandler is AUTOSAR Adaptive API type;
// passing by value is required by the framework interface.
ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    try
    {
        std::ignore = meta_info;
        std::ignore = cancellation_handler;
        DataIdentifier_MyPort::Output output{};
        ara::core::Promise<DataIdentifier_MyPort::Output> promise;

        if (ipc_impl::g_ipc_ready == false)
        {
            return MakeConditionsNotCorrectFuture();
        }

        const uint16_t did_to_request = MPU_DID;
        std::vector<std::uint8_t> request_msg;
        request_msg.reserve(3U);
        request_msg.push_back(SID_READ_DID); // SID
        request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));
        request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE));

        std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
        const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);

        // Validate length before indexing response_msg[3]
        if (result == diagapp::IpcResult::Ok &&
            response_msg.size() > 3U &&
            response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID)
        {
            output.value = response_msg[3U];
            promise.set_value(output);
            return promise.get_future();
        }

        return MakeConditionsNotCorrectFuture();
    }
    catch (const std::exception&)
    {
        return MakeGeneralProgrammingFailureFuture();
    }

}
// PRQA S 2008 --

// PRQA S 2008, 3080++
// Justification: ara::diag::CancellationHandler is AUTOSAR Adaptive API type;
// passing by value is required by the framework interface.
ara::core::Future<DataIdentifier_MyPort::Output> Read_Active_Session::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    try
    {
        std::ignore = meta_info;
        std::ignore = cancellation_handler;
        DataIdentifier_MyPort::Output output{};
        ara::core::Promise<DataIdentifier_MyPort::Output> promise;

        ara::core::Vector<ara::diag::Conversation::ConversationRef> rbdy_session;
        rbdy_session = ara::diag::Conversation::GetAllConversations();

        std::uint8_t session = 0U;
        if (!rbdy_session.empty())
        {
            for (auto& conversationRef : rbdy_session)
            {
                // ConversationRef behaves like a reference wrapper; use it directly.
                ara::diag::Conversation& conversation = conversationRef;
                session = static_cast<std::uint8_t>(conversation.GetDiagnosticSession().Value());
            }
        }

        output.value = session;
        promise.set_value(output);
        return promise.get_future();
    }
    catch (const std::exception&)
    {
        return MakeGeneralProgrammingFailureFuture();
    }

}
// PRQA S 2008, 3080 --

} // namespace diagapp
