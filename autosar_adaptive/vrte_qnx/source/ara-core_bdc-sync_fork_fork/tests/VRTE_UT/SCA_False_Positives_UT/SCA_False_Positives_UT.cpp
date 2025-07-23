//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

// this test does NOT test anything - it summarizes false positives SCA warnings

#include <iostream>
#include <type_traits>

#define private public
#include "ara/core/result.h"
#include "ara/core/utility.h"
#undef private

using ara::core::conjunction;
using ara::core::disjunction;
using ara::core::in_place_index_t;
using ara::core::in_place_t;
using ara::core::in_place_type_t;
using ara::core::Result;

// utility
static_assert(std::is_pod<in_place_t>::value, "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<in_place_type_t<int>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<in_place_index_t<3>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<conjunction<>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<conjunction<std::false_type, std::false_type>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<conjunction<std::false_type, std::false_type, std::false_type>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<disjunction<>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<disjunction<std::false_type, std::false_type>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

static_assert(std::is_pod<disjunction<std::false_type, std::false_type, std::false_type>>::value,
              "\nERROR: This given struct is not POD, please convert it to class!!!");

int main() {
}
