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

#include <map>
#include <string>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "ara/core/vector.h"

using ::testing::Eq;

/// @brief Unit/Component/Binary Tests of the Vector class
///
/// @page VectorUnitComponentBinaryTests Unit/Component/Binary Tests of the Vector class
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: VectorTest
///      :id: TS_UT_TS_CT_TS_BT_VECTOR
///      :status: accepted
///      :satisfied_by: UT_CT_BT_TESTFILE_VECTOR
///      :tests: SWS_AUTOSAR_CORETYPES_EXT_223362, SC_ARA_CORE_CONTAINERS, PUB_CORE_VECTOR_INTERFACE, SB_CORETYPES
///      :tags: test_req_based, test_interface, no_test_boundary, no_test_equi_class, no_test_fault_inj
///
///      **Test Goal:**
///
///         Verify the existence of Vector class type-alias to ``std::vector`` within the ``ara::core`` namespace.
///
///      **Test Design:**
///
///         .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///            :project: ara-core
///
///      **Test Case:**
///
///         - Verify the existence of Vector class type-alias within the ``ara::core`` namespace at compile-time and runtime.
///
///         *Members under Test:*
///
///         .. doxygenfile:: vector.h
///            :project: ara-core
///            :sections: briefdescription innernamespace typedef func public-attrib private-attrib public-type private-type friend
///
///         *Test Methods:*
///
///         .. doxygenfunction:: core_vector_ut::TEST_F(VectorTest, TypeAliasExistence)
///            :project: ara-core
///
///         .. doxygenfunction:: core_vector_ut::TEST_F(VectorTest, TypeAliasExistsCompileAndRunTime)
///            :project: ara-core
///
///         *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_223362`.
///
///      **Justification for not having used other recommended Test-Strategies:**
///
///         Since ``ara::core::Vector`` is simply a type-alias to ``std::vector`` and does not have any additional functionality,
///         the testing is limited to verifying the existence of the type-alias alone - anything more would be equivalent to
///         testing the ``std::vector`` type and its methods, which has been proven from use as part of the C++ Standard Library.
///
///      **Test Case Description:**
///
///         ========= =========================================== ====================================
///         Test Step Description                                 Expected Result
///         ========= =========================================== ====================================
///             1     Use a type-trait check with static_assert   The type-trait checks return TRUE,
///                   & std::is_same to validate that the Vector  and the static_assert is successful
///                   type-alias exists at compile & run times,   at compile time.
///                   and is an alias to std::vector.
///             2     Instantiate the ara::core::Vector class     The test instances are created,
///                   using multiple different types.             proving that the alias exists.
///         ========= =========================================== ====================================
///
///      **Expected Result:**
///
///         Each of the above test-steps in the Vector class test-cases must pass successfully, with each test
///         assertion/expectation verified against its Expected Result & without reporting any errors.
///
/// @endverbatim

class VectorTest : public ::testing::Test {
public:
    using Type = int;
    using VectorAra = ara::core::Vector<Type>;
    using VectorStd = std::vector<Type>;

protected:
    virtual void SetUp() { }
    virtual void TearDown() { }
};

namespace core_vector_ut {

TEST_F(VectorTest, TypeAliasExistence) {
    ara::core::Vector<char> vec1 { };
    ara::core::Vector<std::string> vec2 { "Hello World" };
    ara::core::Vector<std::map<double, const char*>> vec3 { std::map<double, const char*> {{ 1.1, "Hello World" }} };

    SUCCEED();
}

TEST_F(VectorTest, TypeAliasExistsCompileAndRunTime) {
    // compile-time
    constexpr bool isSame = std::is_same<VectorAra, VectorStd>::value;
    static_assert(isSame,
        "std::is_same<core::Vector, std::vector>: For explicit parameters, this has to succeed as long as the implementation is an alias");

    // runtime
    Eq(std::is_same<VectorAra, VectorStd>::value);
}

} // namespace core_vector_ut
