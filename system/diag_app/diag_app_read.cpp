#include "diag_app_read.h"
#include <iostream>
#include <cstdint>

namespace diagapp {

MyReadWrite_DID_F120::MyReadWrite_DID_F120(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite_DID_F120::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    std::cout << "[INFO] Read operation called" << std::endl;

    DataIdentifier_MyPort::Output output;
    output.value = 0x04;
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;
    promise.set_value(output);

    std::cout << "[INFO] Returning value: " << static_cast<int>(output.value) << std::endl;
    
    return promise.get_future();
}

MyReadWrite_DID_F122::MyReadWrite_DID_F122(const ara::core::StringView& root_ctx) :
    DataIdentifier_ETASPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pETASPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_ETASPort::Output> MyReadWrite_DID_F122::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    std::cout << "[INFO] Read operation called" << std::endl;

    DataIdentifier_ETASPort::Output output;
    output.value = 0x04;
    ara::core::Promise<DataIdentifier_ETASPort::Output> promise;
    promise.set_value(output);

    std::cout << "[INFO] Returning value: " << static_cast<int>(output.value) << std::endl;
    
    return promise.get_future();
}

} // namespace diagapp