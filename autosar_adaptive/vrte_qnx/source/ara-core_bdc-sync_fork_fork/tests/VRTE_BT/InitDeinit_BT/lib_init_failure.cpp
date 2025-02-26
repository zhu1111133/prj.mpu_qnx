//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/future_error_domain.h>
#include <ara/core/initialization.h>

#include <iostream>
#include <stdexcept>

void lib_name() {
    std::cout << "lib_init_failure\n";
}

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    (void)features;

    std::cerr << "lib_init_failure: init start\n";

    *result = ara::core::Result<ara::core::InitializationStatus>::FromError(ara::core::future_errc::broken_promise);
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    *result = ara::core::Result<void>::FromError(ara::core::future_errc::broken_promise);
}
