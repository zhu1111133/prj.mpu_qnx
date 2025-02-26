//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <cstdlib>
#include <ctime>
#include <typeinfo>
EXCLUDE_COVERAGE_END

#include "ara/core/error_domain.h"

using namespace ::testing;
using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @brief Unit/Component/Binary Tests of class ErrorDomain
///
/// @page ErrorDomainUnitComponentBinaryTests ErrorDomain class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ErrorDomain_UT
///     :id: TS_UT_TS_CT_TS_BT_ERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_ERRORDOMAIN
///     :tests: SWS_CORE_00110, SWS_CORE_00121, SWS_CORE_00122, SWS_CORE_00123, SWS_CORE_00131, SWS_CORE_00132, SWS_CORE_00133,
///             SWS_CORE_00134, SWS_CORE_00135, SWS_CORE_00136, SWS_CORE_00137, SWS_CORE_00138, SWS_CORE_00151, SWS_CORE_10400,
///             SWS_CORE_10401, SWS_CORE_10303, SC_ARA_CORE_ERROR_HANDLING, SB_CORETYPES, PUB_CORE_ERRORDOMAIN_INTERFACE
///     :tags: test_req_based, test_interface, no_test_fault_inj, no_test_equi_class, no_test_boundary
///
///      **Test Goal:**
///
///          - Verify the behaviour of the ErrorDomain type implementation. All members and methods of the class are tested.
///
///          - Boundary value, equivalence class and Fault injection tests are not performed since this is a simple base class from which implemented classes are derived.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: ErrorDomainUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

class TestErrorDomain final : public ErrorDomain {
   public:
    TestErrorDomain(ErrorDomain::IdType kId) noexcept : ErrorDomain(kId) {
    }

    char const* Name() const noexcept override {
        return "TestErrorDomain";
    }

    /// @traceid{SWS_CORE_00443}
    char const* Message(ErrorDomain::CodeType) const noexcept override {
        return "error";
    }

    void ThrowAsException(ErrorCode const&) const noexcept(false) override {
    }
};

// DO NOT remove RandomErrorDomainId!
// The compiler will optimize the call to Id and TestErrorDomain(ErrorDomain::IdType kId)
// out, depending on set optimization.
// The compiler can't do it, because the number id will be known at runtime.
ErrorDomain::IdType RandomErrorDomainId() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    return static_cast<ErrorDomain::IdType>(std::rand());
}

namespace core_errordomain_ut {

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the static type-traits/properties of the ErrorDomain class and its data-members.
///
/// *Types under Test:*
///
/// :cpp:class:`ara::core::ErrorDomain`
///
/// :cpp:type:`ara::core::ErrorDomain::IdType`
///
/// :cpp:type:`ara::core::ErrorDomain::CodeType`
///
/// :cpp:type:`ara::core::ErrorDomain::SupportDataType`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, ErrorDomain_CheckStaticTypeProperties_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements test for :need:`SWS_CORE_10303`, :need:`SWS_CORE_00121`, :need:`SWS_CORE_00122` and :need:`SWS_CORE_00123`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Use a type-trait check to verify that the          An assertion of the trait check must be true and
///           ErrorDomain type exists as a C++ class.            hold, else the test fails with a printed msg.
///
///    2      Use a type-trait check to verify that the          An assertion of the trait check must be true and
///           IdType member is a std::uint64_t type.             hold, else the test fails with a printed msg.
///
///    3      Use a type-trait check to verify that the          An assertion of the trait check must be true and
///           CodeType member is a std::int32_t type.            hold, else the test fails with a printed msg.
///
///    4      Use a type-trait check to verify that the          An assertion of the trait check must be true and
///           SupportDataType member is a std::int32_t type.     hold, else the test fails with a printed msg.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, ErrorDomain_CheckStaticTypeProperties_Success) {
    // Arrange & Act & Assert
    static_assert(std::is_class<ara::core::ErrorDomain>::value, "Type ErrorDomain is not a class!");
    static_assert(std::is_same<ara::core::ErrorDomain::IdType, std::uint64_t>::value, "ErrorDomain class member IdType is not of type std::uint64_t!");
    static_assert(std::is_same<ara::core::ErrorDomain::CodeType, std::int32_t>::value, "ErrorDomain class member CodeType is not of type std::int32_t!");
    static_assert(std::is_same<ara::core::ErrorDomain::SupportDataType, std::int32_t>::value, "ErrorDomain class member SupportDataType is not of type std::int32_t!");

    SUCCEED();
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Copy and Move Constructors of ErrorDomain class are disabled.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::ErrorDomain::ErrorDomain(ErrorDomain const&)`
///
/// :cpp:func:`void ara::core::ErrorDomain::ErrorDomain(ErrorDomain&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, ErrorDomain_CopyAndMoveConstruction_areDisabled)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_00131` and :need:`SWS_CORE_00132`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Use a type-trait check to verify that the copy and An assertion of the trait check must be False and
///           move constructors of the ErrorDomain class are     hold, else the test fails with a printed msg.
///           disabled by design.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, ErrorDomain_CopyAndMoveConstruction_areDisabled) {
    // Arrange, Act & Assert
    static_assert(!std::is_copy_constructible<ara::core::ErrorDomain>::value, "Class ErrorDomain should not be copy-constructible!");
    static_assert(!std::is_move_constructible<ara::core::ErrorDomain>::value, "Class ErrorDomain should not be move-constructible!");
    SUCCEED();
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Copy and Move Assignment Operators of ErrorDomain class are disabled.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorDomain& ara::core::ErrorDomain::operator=(ErrorDomain const&)`
///
/// :cpp:func:`ara::core::ErrorDomain& ara::core::ErrorDomain::operator=(ErrorDomain&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, ErrorDomain_CopyAndMoveAssignment_areDisabled)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_00133` and :need:`SWS_CORE_00134`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Use a type-trait check to verify that the copy and An assertion of the trait check must be true and
///           move assignment operators of the ErrorDomain class hold, else the test fails with a printed msg.
///           are disabled by design.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, ErrorDomain_CopyAndMoveAssignment_areDisabled) {
    // Arrange & Act & Assert
    static_assert(!std::is_copy_assignable<ara::core::ErrorDomain>::value, "Class ErrorDomain is copy-assignable!");
    static_assert(!std::is_move_assignable<ara::core::ErrorDomain>::value, "Class ErrorDomain is move-assignable!");
    SUCCEED();
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorDomain Destructor.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorDomain::~ErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_Test, Destructor_IsDefaultedProtected_IsNotDestructible)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_00136`
///
/// ========= ===================================================== ==================================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== ==================================================
///    1      Use a type-trait check to verify that the ErrorDomain An assertion of the trait check must be False and
///           class is not destructible, since it has a protected   hold, else the test fails with a printed msg.
///           non-virtual destructor.
/// ========= ===================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_Test, Destructor_IsDefaultedProtected_IsNotDestructible) {
    // Arrange
    using T1 = ara::core::ErrorDomain;

    // Act & Assert
    static_assert(!std::is_destructible<T1>::value, "Class ErrorDomain should not be destructible with a protected destructor!");
    SUCCEED();
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ErrorDomain class is a literal type.
///
/// *Class under Test:*
///
/// :cpp:class:`ara::core::ErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, ErrorDomain_IsLiteralType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_10400`, :need:`SWS_CORE_00110` and :need:`SWS_CORE_00136`
///
/// ========= ===================================================== ==================================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== ==================================================
///    1      Use a type-trait check to verify that the ErrorDomain An assertion of the trait check must be true and
///           class satisfies the properties of a literal type.     hold, else the test fails with a printed msg.
/// ========= ===================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, ErrorDomain_IsLiteralType_Success) {
    // The class being literal also proves that it has a non-virtual and trivial destructor [SWS_CORE_00136]
    static_assert(std::is_literal_type<ara::core::ErrorDomain>::value, "ErrorDomain class is not of literal type!");
    SUCCEED();
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``id`` argument used to construct an ErrorDomain instance is also returned by the ``Id()`` method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::ErrorDomain::ErrorDomain(IdType)`
///
/// :cpp:func:`ara::core::ErrorDomain::Id`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, MethodId_ReturnsConstructedId_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CORE_00121`, :need:`SWS_CORE_00135` and :need:`SWS_CORE_00151`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define "random_variable" unique domain             New unique domain identifier is created.
///           identifier for ErrorDomain by using
///           RandomErrorDomainId().
///
///    2      Define TestErrorDomain using                       TestErrorDomain object is constructed. It derives
///           "random_variable" unique domain                    from the ErrorDomain class.
///           identifier.
///
///    3      Define "id" unique domain identifier
///           for ErrorDomain by using unique domain
///           identifier of TestErrorDomain.
///
///    4      Check if "id" is equal to "random_variable".       Return TRUE.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, MethodId_ReturnsConstructedId_Success) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();
    TestErrorDomain ted(random_variable);

    // act
    ErrorDomain::IdType id = ted.Id();

    // assert
    ASSERT_EQ(id, random_variable);
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorDomain class equality comparison operator, when ``lhs == rhs``.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator==(ErrorDomain const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreEqual)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00137` and :need:`SWS_CORE_10401`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define "random_variable" unique domain             New unique domain identifier is created.
///           identifier for ErrorDomain by using
///           RandomErrorDomainId().
///
///    2      Define "ted1" TestErrorDomain using                TestErrorDomain object is constructed.
///           "random_variable" unique domain                    It derives from ErrorDomain class.
///           identifier.
///
///    3      Define "ted2" TestErrorDomain using                TestErrorDomain object is constructed.
///           "random_variable" unique domain                    It derives from ErrorDomain class.
///           identifier.
///
///    4      Check if "ted1" and "ted2" are equal.              Return TRUE, because equal operator
///                                                              compares the unique domain identifiers of
///                                                              "ted1" and "ted2" objects.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable);

    // assert
    ASSERT_TRUE(ted1 == ted2);
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorDomain class equality comparison operator, when ``lhs != rhs``.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator==(ErrorDomain const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreNotEqual)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-test, for :need:`SWS_CORE_00137` and :need:`SWS_CORE_10401`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define "random_variable" unique domain             New unique domain identifier is created.
///           identifier for ErrorDomain by using
///           RandomErrorDomainId().
///
///    2      Define "ted1" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable " unique domain                   unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain derives from
///                                                              ErrorDomain class.
///
///    3      Define "ted2" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable + 1" unique domain                unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain is derived class of
///                                                              ErrorDomain class.
///
///    4      Check if "ted1" and "ted2"                         Return FALSE, because equal operator
///           are equal.                                         compares the unique domain identifiers of
///                                                              "ted1" and "ted2" objects.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreNotEqual) {
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable + 1);


    ASSERT_FALSE(ted1 == ted2);
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorDomain class inequality comparison operator, when ``lhs != rhs``.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator!=(ErrorDomain const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreNotEqual)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00138` and :need:`SWS_CORE_10401`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define "random_variable" unique domain             New unique domain identifier is created.
///           identifier for ErrorDomain by using
///           RandomErrorDomainId().
///
///    2      Define "ted1" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable " unique domain                   unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain derives from ErrorDomain class.
///
///    3      Define "ted2" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable + 1" unique domain                unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain derives from ErrorDomain class.
///
///    4      Check if "ted1" and "ted2" are                     Return TRUE, because not equal operator
///           different.                                         compares the unique domain identifiers of
///                                                              "ted1" and "ted2" objects.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreNotEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable + 1);

    // assert
    ASSERT_TRUE(ted1 != ted2);
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorDomain class inequality comparison operator, when ``lhs == rhs``
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator!=(ErrorDomain const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreEqual)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_00138` and :need:`SWS_CORE_10401`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define "random_variable" unique domain             New unique domain identifier is created.
///           identifier for ErrorDomain by using
///           RandomErrorDomainId().
///
///    2      Define "ted1" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable" unique domain                    unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain derives from ErrorDomain class.
///
///    3      Define "ted2" TestErrorDomain using                TestErrorDomain object is constructed by using
///           "random_variable" unique domain                    unique domain identifier of ErrorDomain.
///           identifier.                                        TestErrorDomain derives from ErrorDomain class.
///
///    4      Check if "ted1" and "ted2" are equal.              Return FALSE, because not equal operator
///                                                              compares the unique domain identifiers of
///                                                              "ted1" and "ted2" objects.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable);

    // assert
    ASSERT_FALSE(ted1 != ted2);
}

/// @page ErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**  Verify the behavior of ErrorDomain class constructor and ``Id()`` method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::ErrorDomain::ErrorDomain(IdType)`
///
/// :cpp:func:`ara::core::ErrorDomain::Id`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errordomain_ut::TEST(ErrorDomain_UT, Constructor_WithId)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00135` and :need:`SWS_CORE_00151`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define TestErrorDomain using                       TestErrorDomain object is constructed by using
///           RandomErrorDomainId() unique domain                unique domain identifier of RandomErrorDomainId().
///           identifier.                                        TestErrorDomain derives from ErrorDomain class.
///
///    2      Define "id" unique domain identifier
///           for ErrorDomain by using unique domain
///           identifier of TestErrorDomain.
///
///    3      Check if "id" and zero are different.              Check returns TRUE.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}

TEST(ErrorDomain_UT, Constructor_WithId) {
    // Arrange
    TestErrorDomain ted(RandomErrorDomainId());
    // Act
    ErrorDomain::IdType id = ted.Id();
    // Assert
    ASSERT_TRUE(id != 0); // Verify that the ID is not zero
}

} // namespace core_errordomain_ut
