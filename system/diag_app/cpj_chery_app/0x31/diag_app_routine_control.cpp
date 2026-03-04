#include "diag_app_routine_control.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

namespace diagapp {

Diag_RoutineControl_0203::Diag_RoutineControl_0203(const ara::core::StringView& root_ctx) :
    DiagnosticRoutineInterface(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_Routine0203"),
            ara::diag::ReentrancyType::kNot)
{
    std::cout << "[INFO] Diag_RoutineControl_0203 constructor called" << std::endl;
}

ara::core::Future<DiagnosticRoutineInterface::StartOutput> Diag_RoutineControl_0203::Start(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    std::cout << "[INFO] Routine Control 0203 called" << std::endl;

    DiagnosticRoutineInterface::StartOutput startOutput;
    startOutput.value = 0x00;

    ara::core::Promise<DiagnosticRoutineInterface::StartOutput> promise;
    promise.set_value(startOutput);
  
    std::cout << "[INFO] Returning value: " << static_cast<int>(startOutput.value) << std::endl;
    
    return promise.get_future();
}

} // namespace diagapp
