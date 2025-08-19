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
#include <dlfcn.h>

#include <iostream>

extern void lib1_name();
extern void lib2_name();

int main() {
    ara::core::Result<void> rt;

    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    rt = ara::core::Initialize();
    if (rt.HasValue() == false) {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    /* ==================================== */
    /* Your application code should go here */
    /* ==================================== */
    std::cout << "main.cpp\n";
    lib1_name();
    lib2_name();

    auto dl_rt = dlopen("libInitDeinit_SCT_lib2_bad.so", RTLD_NOW);
    if (dl_rt == nullptr) throw std::runtime_error("Could not dlopen libInitDeinit_SCT_lib2_bad.so");

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false) {
        ara::core::ErrorCode ec = rt.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return 0;
}
