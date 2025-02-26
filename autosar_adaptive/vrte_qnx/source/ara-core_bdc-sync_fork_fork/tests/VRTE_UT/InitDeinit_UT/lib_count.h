//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef TEST_LIB_COUNT_H_
#define TEST_LIB_COUNT_H_

#include <ara/core/initialization.h>

int g_init_count = 0;
int g_deinit_count = 0;

#ifdef __cplusplus
extern "C" {
#endif

void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                     ara::core::Result<ara::core::InitializationStatus>* result);

void ara_core_fcdeinit(ara::core::Result<void>* result);

void * test_malloc(std::size_t) ;

void test_free(void *);

#ifdef __cplusplus
}
#endif

#endif // TEST_LIB_COUNT_H_