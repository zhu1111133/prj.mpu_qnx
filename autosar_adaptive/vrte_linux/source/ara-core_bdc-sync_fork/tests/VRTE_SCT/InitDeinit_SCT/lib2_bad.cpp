/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include <ara/core/future_error_domain.h>
#include <ara/core/initialization.h>

#include <iostream>
#include <stdexcept>

void lib2_name() {
    std::cout << "lib2\n";
}

extern "C" void ara_core_fcinit(ara::core::Set<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    (void)features;

    std::cout << "lib2: init start\n";

    *result = ara::core::Result<ara::core::InitializationStatus>(
        ara::core::ErrorCode(ara::core::future_errc::broken_promise, 5));
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    throw std::runtime_error("This should never happen");
    *result = ara::core::Result<void>{};
}
