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

#include <string>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "ara/core/map.h"

using ::testing::Eq;
using ::testing::Ne;

/// @brief Unit/Component/Binary Tests of the Map class
///
/// @page MapUnitComponentBinaryTests Unit/Component/Binary Tests of the Map class
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: MapTest
///      :id: TS_UT_TS_CT_TS_BT_MAP
///      :status: accepted
///      :satisfied_by: UT_CT_BT_TESTFILE_MAP
///      :tests: SWS_AUTOSAR_CORETYPES_EXT_223352, SC_ARA_CORE_CONTAINERS, PUB_CORE_MAP_INTERFACE, SB_CORETYPES
///      :tags: test_req_based, test_interface, no_test_boundary, no_test_equi_class, no_test_fault_inj
///
///      **Test Goal:**
///
///         Verify the existence of Map class type-alias to ``std::map`` within the ``ara::core`` namespace.
///
///      **Test Design:**
///
///         .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///            :project: ara-core
///
///      **Test Case:**
///
///         - Verify the existence of Map class type-alias within the ``ara::core`` namespace at compile-time and runtime.
///
///         *Members under Test:*
///
///         .. doxygenfile:: map.h
///            :project: ara-core
///            :sections: briefdescription innernamespace typedef func public-attrib private-attrib public-type private-type friend
///
///         *Test Methods:*
///
///         .. doxygenfunction:: core_map_ut::TEST(MapTest, TypeAliasExistence)
///            :project: ara-core
///
///         .. doxygenfunction:: core_map_ut::TEST(MapTest, TypeAliasExistsRunTime)
///            :project: ara-core
///
///         .. doxygenfunction:: core_map_ut::TEST(MapTest, TypeAliasExistsCompileTimeExplicitParams)
///            :project: ara-core
///
///         .. doxygenfunction:: core_map_ut::TEST(MapTest, TypeAliasExistsCompileTimeImplicitParams)
///            :project: ara-core
///
///         *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_223352`.
///
///      **Justification for not having used other recommended Test-Strategies:**
///
///         Since ``ara::core::Map`` is simply a type-alias to ``std::map`` and does not have any additional functionality,
///         the testing is limited to verifying the existence of the type-alias alone - anything more would be equivalent to
///         testing the ``std::map`` type and its methods, which has been proven from use as part of the C++ Standard Library.
///
///      **Test Case Description:**
///
///         ========= =========================================== ====================================
///         Test Step Description                                 Expected Result
///         ========= =========================================== ====================================
///             1     Use a type-trait check with static_assert   The type-trait checks return TRUE,
///                   & std::is_same to validate that the Map     and the static_assert checks are
///                   type-alias exists at compile & run times,   successful at compile time.
///                   and is an alias to std::map.
///             2     Instantiate the ara::core::Map class using  The test instances are created,
///                   multiple different data-types.              proving that the alias exists.
///         ========= =========================================== ====================================
///
///      **Expected Result:**
///
///         Each of the above test-steps in the Map class test-cases must pass successfully, with each test
///         assertion/expectation verified against its Expected Result & without reporting any errors.
///
/// @endverbatim

namespace core_map_ut {

TEST(MapTest, TypeAliasExistence) {
    ara::core::Map<int, bool> map1 { };
    ara::core::Map<short, std::string> map2 { {1, "one"}, {2, "two"}, {3, "three"} };
    ara::core::Map<double, std::pair<const char*, bool>> map3 { { 1.1, {"Hello World", true} } };

    SUCCEED();
}

TEST(MapTest, TypeAliasExistsRunTime) {
    using Key = int;
    using Val = std::string;
    using MapAra = ara::core::Map<Key, Val>;
    using MapStd = std::map<Key, Val>;

    Eq(std::is_same<MapAra, MapStd>::value);
    Ne(std::is_same<ara::core::Map<Val, Key>, MapStd>::value); // Negative test
}

TEST(MapTest, TypeAliasExistsCompileTimeExplicitParams) {
    // For explicit parameters, this has to succeed as long as the implementation is an alias.
    using Key = int;
    using Val = std::string;
    using MapAra = ara::core::Map<Key, Val, std::less<Key>, std::allocator<std::pair<const Key, Val>>>;
    using MapStd = std::map<Key, Val, std::less<Key>, std::allocator<std::pair<const Key, Val>>>;

    constexpr bool isSame = std::is_same<MapAra, MapStd>::value;
    static_assert(isSame,
        "std::is_same<core::Map, std:map>: For explicit parameters, this must succeed as long as the implementation is an alias");
}

TEST(MapTest, TypeAliasExistsCompileTimeImplicitParams) {
    // For implicit parameters, this has to succeed as long as the implementation's allocator is std::allocator<std::pair<const Key, T>>
    using Key = int;
    using Val = std::string;
    using MapAra = ara::core::Map<Key, Val>;
    using MapStd = std::map<Key, Val, std::less<Key>, std::allocator<std::pair<const Key, Val>>>;

    constexpr bool isSame = std::is_same<MapAra, MapStd>::value;
    static_assert(isSame,
        "std::is_same<core::Map, std:map>: For implicit parameters, this must succeed as long as the "
            "implementation's allocator is std::allocator<std::pair<const Key, Val>>");
}

} // namespace core_map_ut
