#include "diag_app_reset.h" // Your header
#include <ara/core/promise.h>   // For ara::core::Promise
#include <iostream>             // For std::cout

namespace diagapp {


EcuResetHardResetHandler::EcuResetHardResetHandler( const ara::core::StringView& root_ctx )
   
   : ara::diag::EcuResetRequest(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuReset_Hard")
     )
{
    std::cout << "[INFO] EcuResetHardResetHandler constructor called" << std::endl;
}

EcuResetHardResetHandler::~EcuResetHardResetHandler()
{
    std::cout << "[INFO] EcuResetHardResetHandler destructor called" << std::endl;
}


ara::core::Future<void> EcuResetHardResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::cout << "[INFO] EcuResetHardResetHandler::EnableRapidShutdown called, enable: " << enable << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void> promise {}; 
    promise.set_value(); 
    return promise.get_future(); 
}


ara::core::Future<void> EcuResetHardResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<std::uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::cout << "[INFO] EcuResetHardResetHandler::RequestReset called, resetType: "
              << static_cast<uint32_t>(resetType) << ", id: ";

    if (id.has_value()) {
       
        std::cout << static_cast<uint32_t>(id.value_or(0));
    } else {
        std::cout << "N/A";
    }
    std::cout << std::endl;

    
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void> promise {}; 
    promise.set_value(); 
    return promise.get_future(); 
}

void EcuResetHardResetHandler::ExecuteReset( const ara::diag::MetaInfo& metaInfo )
{
    std::cout << "[INFO] EcuResetHardResetHandler::ExecuteReset called." << std::endl;
    std::ignore = metaInfo;

   
    std::cout << "[INFO] Simulating actual hard reset trigger on MCU via IPC." << std::endl;

   
}

} // namespace diagapp