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

#include <ara/core/initialization.h>
#include <ara/core/set.h>

#include <algorithm>
#include <iostream>

void lib1_name() {
    std::cout << "lib1\n";
}

/**
 * This function will be called by ara::core::Initialize(), if it is part of a
 * loaded shared library. The feature set contains already loaded
 * initialization features.
 **/
extern "C" void ara_core_fcinit(ara::core::Set<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    std::cout << "lib1: init invoked\n";

    ara::core::Set<ara::core::String> needed{
        "lib2_feature_x",
    };

    /**
     * Check if all the features that are needed for the initialization are
     * present and return with DEP_NEEDED, if that is not the case
     **/
    if (std::all_of(needed.cbegin(), needed.cend(),
                    [features](ara::core::String s) { return features->find(s) != features->end(); })) {
        std::cout << "lib1: init\n";
        *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};
    } else {
        std::cout << "lib1: deferred, need feature X\n";
        /**
         * This function will be called again until it returns DONE, an error
         * occurs or the dependencies cannot be resolved.
         **/
        *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DEP_NEEDED};
    }
}

/**
 * Deinitialization functions are invoked in the reverse order, that the
 * inititialization functions returned DONE.
 **/
extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    std::cout << "lib1: deinit invoked\n";
    *result = ara::core::Result<void>{};
}
