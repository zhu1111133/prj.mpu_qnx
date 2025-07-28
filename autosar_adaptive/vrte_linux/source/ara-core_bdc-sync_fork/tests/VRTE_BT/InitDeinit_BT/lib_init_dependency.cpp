/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include <ara/core/initialization.h>

#include <iostream>

void lib_name_dependency_1() {
    std::cout << "lib_init_dependency\n";
}

extern "C" void ara_core_fcinit(ara::core::Set<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    std::cout << "lib_init_dependency: init start\n";
    std::cout << "lib_init_dependency: initialized feature X\n";
    features->insert("lib_init_dependency_feature_x");

    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DEP_NEEDED};
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    std::cout << "lib_init_dependency: deinit invoked\n";
    *result = ara::core::Result<void>{};
}
