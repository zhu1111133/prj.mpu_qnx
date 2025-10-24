#include "diag_app_read.h"
#include <iostream>
#include <cstdint>

namespace diagapp {

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort1"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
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

} // namespace diagapp