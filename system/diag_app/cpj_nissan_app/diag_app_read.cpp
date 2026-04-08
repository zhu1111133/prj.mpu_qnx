#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>
#include <cstring>
#include <array>

namespace diagapp {

DID_F011::DID_F011(const ara::core::StringView& root_ctx) :
    DataIdentifier_F011{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F011"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F011 constructor called" << std::endl;
}

DID_F012::DID_F012(const ara::core::StringView& root_ctx) :
    DataIdentifier_F012{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F012"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F012 constructor called" << std::endl;
}

DID_2700::DID_2700(const ara::core::StringView& root_ctx) :
    DataIdentifier_2700{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_2700"),
        {ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot,
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_2700 constructor called" << std::endl;
}

DID_F062::DID_F062(const ara::core::StringView& root_ctx) :
    DataIdentifier_F062{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F062"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F062 constructor called" << std::endl;
}

DID_F18C::DID_F18C(const ara::core::StringView& root_ctx) :
    DataIdentifier_F18C{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F18C"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F18C constructor called" << std::endl;
}

DID_F194::DID_F194(const ara::core::StringView& root_ctx) :
    DataIdentifier_F194{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F194"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F194 constructor called" << std::endl;
}

DID_F195::DID_F195(const ara::core::StringView& root_ctx) :
    DataIdentifier_F195{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_F195"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot}}
{
    std::cout << "[INFO] DID_F195 constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_F011::Output> DID_F011::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F011::Output output{};
  
    ara::core::Promise<DataIdentifier_F011::Output> promise;

    if (!g_ipc_is_ready.load()) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F011;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F011_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_F012::Output> DID_F012::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F012::Output output{};
  
    ara::core::Promise<DataIdentifier_F012::Output> promise;

    if (!g_ipc_is_ready.load()) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F012;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F012_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_2700::Output> DID_2700::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_2700::Output output{};

    ara::core::Promise<DataIdentifier_2700::Output> promise;

    if (!g_ipc_is_ready.load()) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_2700;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3], MCU_DID_2700_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}


ara::core::Future<void> DID_2700::Write(
    DFL_2700_DataType value, // PRQA S 2009 # DFL_2700_DataType is passed by value per VRTE codegen requirement; cannot change signature
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<void> promise;

    if (!g_ipc_is_ready.load()) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_write = MCU_DID_2700;
    std::vector<uint8_t> request_msg{
        SID_WRITE_DID,
        static_cast<uint8_t>(did_to_write >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_write & G_CONST_MASK_VALUE)};
    request_msg.reserve(3U + MCU_DID_2700_SIZE);
    std::array<std::uint8_t, MCU_DID_2700_SIZE> payload{};
    // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
    static_cast<void>(std::memcpy(payload.data(), &value, payload.size()));
    static_cast<void>(request_msg.insert(request_msg.cend(), payload.cbegin(), payload.cend()));

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_WRITE_DID) 
    {
        promise.set_value();
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<DataIdentifier_F062::Output> DID_F062::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F062::Output output{};
  
    ara::core::Promise<DataIdentifier_F062::Output> promise;

    if (!g_ipc_is_ready.load()) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F062;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F062_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<void> DID_F062::Write(
    std::uint8_t value,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<void> promise;

    if (!g_ipc_is_ready.load()) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_write = MCU_DID_F062;
    const std::vector<uint8_t> request_msg{
        SID_WRITE_DID,
        static_cast<uint8_t>(did_to_write >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_write & G_CONST_MASK_VALUE),
        static_cast<uint8_t>(value)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_WRITE_DID) 
    {
        promise.set_value();
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<DataIdentifier_F18C::Output> DID_F18C::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F18C::Output output{};
  
    ara::core::Promise<DataIdentifier_F18C::Output> promise;

    if (!g_ipc_is_ready.load()) {
       
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F18C;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F18C_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}

ara::core::Future<DataIdentifier_F194::Output> DID_F194::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F194::Output output{};
  
    ara::core::Promise<DataIdentifier_F194::Output> promise;

    if (!g_ipc_is_ready.load()) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F194;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F194_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<DataIdentifier_F195::Output> DID_F195::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler) // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    DataIdentifier_F195::Output output{};
  
    ara::core::Promise<DataIdentifier_F195::Output> promise;

    if (!g_ipc_is_ready.load()) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const uint16_t did_to_request = MCU_DID_F195;
    const std::vector<uint8_t> request_msg{
        SID_READ_DID,
        static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE),
        static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)};

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int32_t result = ipc_diag_request_response(request_msg, response_msg);

    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) 
    {
        // PRQA S 5017 1 # there is no padding in structure hence copying from struct to array is OK
        static_cast<void>(memcpy(&output, &response_msg[ARRAY_INDEX_3],MCU_DID_F195_SIZE));
        promise.set_value(output);
    }
    else if (result > 0 && response_msg[ARRAY_INDEX_0] == NEG_RESP) 
    {
        promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[ARRAY_INDEX_2])));
    }
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    return promise.get_future();
}



} // namespace diagapp
