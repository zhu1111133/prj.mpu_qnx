//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_SETCOREAFFINITY_H_INCLUDED
#define TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_SETCOREAFFINITY_H_INCLUDED

#include <dia_core.h>

namespace dia {

// defined in unit test code to manipulate return value of setCoreAffinitySingleCore.
extern bool IS_SET_CORE_AFFINITY_SINGLE_CORE_SUCCESS;

/// Set the core affinity to run only on a single core.
/// Will also be inherited to any child threads.
tDiaResult setCoreAffinitySingleCore()
{
   if( IS_SET_CORE_AFFINITY_SINGLE_CORE_SUCCESS )
   {
      return DIA_SUCCESS;
   }

   return !DIA_SUCCESS;
}

}

#endif // TESTS_VRTE_UT_MAIN_UT_MOCKS_DIA_SETCOREAFFINITY_H_INCLUDED
