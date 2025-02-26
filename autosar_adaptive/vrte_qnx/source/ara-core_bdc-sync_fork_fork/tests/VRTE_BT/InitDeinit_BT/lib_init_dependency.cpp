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

#include <ara/core/initialization.h>

#include <iostream>

void lib_name_dependency_1() {
    std::cout << "lib_init_dependency\n";
}

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    std::cout << "lib_init_dependency: init start\n";
    
    std::cout << "lib_init_dependency: initialized feature X\n";
    
    features->push_back("lib_init_dependency_feature_x");

    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DEP_NEEDED};
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    std::cout << "lib_init_dependency: deinit invoked\n";
    *result = ara::core::Result<void>{};
}
