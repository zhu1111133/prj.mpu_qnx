#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>
#include <cstring>

namespace diagapp {

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

DID_F012::DID_F012(const ara::core::StringView& root_ctx) :
    DataIdentifier_F012(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F012"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] DID_F012 constructor called" << std::endl;
}

DID_F194::DID_F194(const ara::core::StringView& root_ctx) :
    DataIdentifier_F194(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F194"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] DID_F194 constructor called" << std::endl;
}

DID_F195::DID_F195(const ara::core::StringView& root_ctx) :
    DataIdentifier_F195(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F195"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] DID_F195 constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_MyPort::Output output;
  
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;

    if (!g_ipc_is_ready) {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MPU_DID;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        
        output.value = response_msg[ARRAY_INDEX_3]; 
        promise.set_value(output);
    } else {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_F012::Output> DID_F012::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F012::Output output;
  
    ara::core::Promise<DataIdentifier_F012::Output> promise;

    if (!g_ipc_is_ready) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F012;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        (void)memcpy(&output.value1, &response_msg[ARRAY_INDEX_3],MCU_DID_F012_SIZE);
        promise.set_value(output);
    } else {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_F194::Output> DID_F194::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F194::Output output;
  
    ara::core::Promise<DataIdentifier_F194::Output> promise;

    if (!g_ipc_is_ready) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F194;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        (void)memcpy(&output.value1, &response_msg[ARRAY_INDEX_3],MCU_DID_F194_SIZE);
        promise.set_value(output);
    } else {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_F195::Output> DID_F195::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F195::Output output;
  
    ara::core::Promise<DataIdentifier_F195::Output> promise;

    if (!g_ipc_is_ready) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F195;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        (void)memcpy(&output.value1, &response_msg[ARRAY_INDEX_3],MCU_DID_F195_SIZE);
        promise.set_value(output);
    } else {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}



} // namespace diagapp