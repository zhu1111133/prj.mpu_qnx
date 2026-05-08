#include "diag_app_hard_reset.h" 

#include "ara/diag/diag_error_domain.h"
// PRQA S 1060 EOF
// 1060 # Required include for error code enums used in this file; false positive, removal breaks build.
#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <exception>
#include <iostream>
#include <chrono> 
#include <thread> 


namespace diagapp { 

namespace {

ara::core::Future<void> MakeGeneralProgrammingFailureFuture() noexcept
{
    ara::core::Promise<void, ara::core::ErrorCode> promise;
    promise.SetError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    return promise.get_future();
}

void LogException(const char* function_name, const std::exception& exception) noexcept
{
    std::cerr << "[ERROR] " << function_name << " failed: " << exception.what() << std::endl;
}

} // namespace


EcuResetHardResetHandler::EcuResetHardResetHandler( const ara::core::StringView& root_ctx )
  
   : ara::diag::EcuResetRequest{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuHardReset")
     }
{
    std::cout << "[INFO] EcuResetHardResetHandler constructor called" << std::endl;
    //
}

EcuResetHardResetHandler::~EcuResetHardResetHandler() noexcept = default;


// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<void> EcuResetHardResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    try
    {
        std::ignore = enable;
        std::ignore = metaInfo;
        std::ignore = cancellationHandler;
        std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
        ara::core::Promise<void> promise;
        promise.set_value();
        return promise.get_future();
    }
    catch (const std::exception& exception)
    {
        LogException("EcuResetHardResetHandler::EnableRapidShutdown", exception);
        return MakeGeneralProgrammingFailureFuture();
    }
}
// PRQA S 2008 --

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<void> EcuResetHardResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    try
    {
        std::ignore = resetType;
        std::ignore = id;
        std::ignore = metaInfo;
        std::ignore = cancellationHandler;
        std::cout << "[INFO] EcuResetHardResetHandler::RequestReset called, resetType: "
                  << static_cast<uint32_t>(resetType) << ", id: ";

        if (id.has_value()) {

            std::cout << static_cast<uint32_t>(id.value_or(0));
        } else {
            std::cout << "N/A";
        }
        std::cout << std::endl;

        ara::core::Promise<void> promise {};
        promise.set_value();
        return promise.get_future();
    }
    catch (const std::exception& exception)
    {
        LogException("EcuResetHardResetHandler::RequestReset", exception);
        return MakeGeneralProgrammingFailureFuture();
    }
}
// PRQA S 2008 --


void EcuResetHardResetHandler::ExecuteReset(const ara::diag::MetaInfo& metaInfo) {
    try
    {
        std::cout << "[INFO] EcuResetHardResetHandler::ExecuteReset called." << std::endl;
        std::ignore = metaInfo;


        std::cout << "[INFO] Simulating actual hard reset trigger on MCU via IPC." << std::endl;
    }
    catch (const std::exception& exception)
    {
        LogException("EcuResetHardResetHandler::ExecuteReset", exception);
    }
    
}



} // namespace diagapp