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

#include <iostream>

#include "ara/core/future_error_domain.h"
#include "ara/core/initialization.h"

void lib_name() {
    std::cout << "lib_deinit_failure\n";
}

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    std::cout << "lib_deinit_failure: init start\n";

    std::cout << "lib_deinit_failure: initialized feature X\n";

    features->push_back("lib_deinit_failure_feature_x");
    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    std::cout << "lib_deinit_failure: deinit invoked\n";
    *result = ara::core::Result<void>::FromError(ara::core::future_errc::broken_promise);
}
