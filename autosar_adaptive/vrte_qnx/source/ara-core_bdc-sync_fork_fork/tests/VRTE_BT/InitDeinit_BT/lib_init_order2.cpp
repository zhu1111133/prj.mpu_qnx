//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/future_error_domain.h>
#include <ara/core/initialization.h>

#include <iostream>

#include "InitDeinit_BT_init_order_globals.h"

void lib_name_2() {
    std::cout << "lib_InitDeinit_BT_order2\n";
}

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    features->push_back("lib_init_order2");
    if (!init_called) {
        std::cerr << "Wrong initialization order\n";
        *result = ara::core::Result<ara::core::InitializationStatus>::FromError(ara::core::future_errc::broken_promise);
        return;
    }
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    if (deinit_called) {
        std::cerr << "Wrong deinitialization order\n";
        *result = ara::core::Result<void>::FromError(ara::core::future_errc::broken_promise);
        return;
    }
    deinit_called = true;
}
