/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */
#include <ara/core/initialization.h>

int g_init_count = 0;
int g_deinit_count = 0;

extern "C" void ara_core_fcinit(ara::core::Set<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result) {
    (void)features;
    g_init_count++;
    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result) {
    g_deinit_count++;
    *result = ara::core::Result<void>{};
}
