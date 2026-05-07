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


namespace {

ara::core::Future<void> MakeGeneralProgrammingFailureFuture() noexcept
{
    try {
        ara::core::Promise<void, ara::core::ErrorCode> promise;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        return promise.get_future();
    } catch (const std::exception&) {
        return {};
    }
}

} // namespace


namespace diagapp { 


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
    std::ignore = enable;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    try {
        std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
        ara::core::Promise<void, ara::core::ErrorCode> promise;
        promise.set_value();
        return promise.get_future();
    } catch (const std::exception&) {
        return MakeGeneralProgrammingFailureFuture();
    }
}
// PRQA S 2008 --

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<void> EcuResetHardResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    try {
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

        ara::core::Promise<void, ara::core::ErrorCode> promise {};
        promise.set_value();
        return promise.get_future();
    } catch (const std::exception&) {
        return MakeGeneralProgrammingFailureFuture();
    }
}
// PRQA S 2008 --


void EcuResetHardResetHandler::ExecuteReset(const ara::diag::MetaInfo& metaInfo) {
    std::cout << "[INFO] EcuResetHardResetHandler::ExecuteReset called." << std::endl;
    std::ignore = metaInfo;


    std::cout << "[INFO] Simulating actual hard reset trigger on MCU via IPC." << std::endl;
    
}



} // namespace diagapp
