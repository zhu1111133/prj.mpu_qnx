//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @brief Unit/Component/Binary Tests of ResultStorage class
///
/// @page ResultStorageUnitComponentBinaryTests ResultStorage class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ResultStorageTest
///     :id: TS_UT_TS_CT_TS_BT_RESULTSTORAGE
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_RESULTSTORAGE
///     :tests: SWS_CORE_00701, SWS_CORE_00801, SWS_AUTOSAR_CORETYPES_EXT_222468, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_RESULT_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the ResultStorage type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: ResultStorageUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

#include <type_traits>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"

#define private public
#include "ara/core/internal/result_storage.h"
#undef private

#include "gtest/gtest.h"

using ara::core::ErrorCode;
using ara::core::internal::ResultStorage;

constexpr int TRIVIAL_INITVAL = 11;
class TriviallyDestructible {
    int value_;

   public:
    TriviallyDestructible() : value_(TRIVIAL_INITVAL) {}
    explicit TriviallyDestructible(const int& v) : value_(v) {
    }
    const int& GetValue() const {
        return value_;
    }
};

constexpr int NONTRIVIAL_INITVAL = 52;
class NotTriviallyDestructible {
    int value_;

   public:
    NotTriviallyDestructible() : value_(NONTRIVIAL_INITVAL) {}
    explicit NotTriviallyDestructible(const int& v) : value_(v) {
    }

    static bool dtor_was_called;
    ~NotTriviallyDestructible() {
        dtor_was_called = true;
    }

    const int& GetValue() const {
        return value_;
    }
};

bool NotTriviallyDestructible::dtor_was_called = false;

static constexpr bool ENABLE_OUT = false;
class DebugStream {};

template <typename T>
DebugStream& operator<<(DebugStream& ds, T value) {
    if (ENABLE_OUT) {
        std::cout << value;
    }
    return ds;
}

class ResultStorageTest : public ::testing::Test {
   public:
    void SetUp() override {
        NotTriviallyDestructible::dtor_was_called = false;
    }

    void TearDown() override {
    }

    const int value_ = 12;
    const ErrorCode error_ = ErrorCode(41, ara::core::GetCoreErrorDomain());
    const TriviallyDestructible td_ = TriviallyDestructible(value_);
    const NotTriviallyDestructible tnd_ = NotTriviallyDestructible(value_);
    DebugStream db_;
};

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace core_resultstorage_ut {

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the static type-properties of the ResultStorage class.
///
/// *Class under Test:*
///
/// .. doxygenclass:: ara::core::internal::ResultStorage
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, StaticTypeProperties)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, implicitly verifying :need:`SWS_CORE_00701` and :need:`SWS_CORE_00801`
///
/// ========= ==================================================== ===========================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ===========================================
///     1     Check if ResultStorage is a class type using the     Check returns TRUE, test-expectation holds.
///           std::is_class type-trait.
///     2     Check if ResultStorage is trivially destructible     Check returns TRUE as T is trivially
///           for a trivial type T using a type-trait check.       destructible, test-expectation holds.
///     3     Check if ResultStorage is not trivially destructible Check returns FALSE as T is not trivially
///           for a non-trivial type T using a type-trait check.   destructible, test-expectation holds.
/// ========= ==================================================== ===========================================
///
/// @endverbatim
/// @}

TEST_F(ResultStorageTest, StaticTypeProperties) {
    static_assert(std::is_class<ResultStorage<int, ErrorCode>>::value, "ResultStorage is not a class type");
    static_assert(std::is_trivially_destructible<ResultStorage<TriviallyDestructible, ErrorCode>>::value,
                  "ResultStorage with class type TriviallyDestructible is not trivially destructible");
    static_assert(!std::is_trivially_destructible<ResultStorage<NotTriviallyDestructible, ErrorCode>>::value,
                  "ResultStorage with class type NotTriviallyDestructible is trivially destructible");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage default constructors for trivially and non-trivially destructible T values.
///
/// *Methods under Test:*
///
///     ``ara::core::internal::ResultStorage< T, E, false >::ResultStorage()``
///
///     ``ara::core::internal::ResultStorage< T, E, true >::ResultStorage()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_DefaultConstruct)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222468`
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object of type trivially  The HasValue() API must return true and the 
///           destructible & verify it is value-initialized    contained value must be equal to TRIVIAL_INITVAL.
///           with the defined test constant TRIVIAL_INITVAL.
///     2     Create a ResultStorage object of non-trivially   The HasValue() API must return true and the 
///           destructible type & verify it contains the value and the contained value must be
///           of defined test constant NONTRIVIAL_INITVAL.     equal to NONTRIVIAL_INITVAL.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_DefaultConstruct) {
    // Test Step 1
    ResultStorage<TriviallyDestructible, ErrorCode> rs1;
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), TRIVIAL_INITVAL);

    // Test Step 2
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2 {};
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), NONTRIVIAL_INITVAL);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy constructor for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object with type not      The HasValue() API must return true and the 
///           trivially destructible by copying a const        contained value must be equal to the test value.
///           value & verify it is value-initialized with
///           the defined test constant value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move constructor for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove)
///   :project: ara-core
///
/// *Test Strategy:*  This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object using a type that  The HasValue() API must return true and the 
///           is not trivially destructible by using a defined contained value must be equal to the test-value.
///           test-value & verify that it is value-initialized
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(NotTriviallyDestructible(12));

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage <non-trivial T, ErrorCode E> copy constructor with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(E const& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object of ErrorCode type  The HasValue() API must return false and the
///           by copying a test error-code value. Verify that  contained error code must be equal to the defined
///           it is error-initialized.                         test error-code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(error_);

    // Assert
    EXPECT_FALSE(rs.HasValue());
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> move constructor using CoreErrorDomain value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================= =============================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =============================================
///     1     Create a ResultStorage object of ErrorCode        The HasValue() API must return false and the
///           type with an error value and GetCoreErrorDomain() contained error code value must be equal to  
///           error textual representation & verify that it is  the test error-code value. 
///           error-initialized with the test error code.
/// ========= ================================================= =============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(ErrorCode(41, ara::core::GetCoreErrorDomain()));

    // Assert
    EXPECT_FALSE(rs.HasValue());
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy constructor for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage const& other) 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by copying const value.
///     2     Create rs2 ResultStorage object of type not      The HasValue() API must return true and the
///           trivially destructible by copying rs1 object     contained value must be equal to the defined
///           & verify it is value-initialized with the        test-value initially contained inside the first    
///           defined test value.                              ResultStorage object        
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage <non-trivial T, ErrorCode E> copy constructor with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage const& other) 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by copying const error value.
///     2     Create rs2 ResultStorage object of ErrorCode     The HasValue() API must return false and the
///           type by copying rs1 object & verify it is error  contained error code value must be equal to   
///           -initialized with the defined test constant      error code value.
///           error code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move constructor for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByMove)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by copying const value.
///     2     Create rs2 ResultStorage object of type not      The HasValue() API must return true and the
///           trivially destructible by moving resources       contained value must be equal to value.
///           of rs1 value & verify it is value-initialized
///           with the defined test constant value.
///     3     Verify that rs1 is value-initialized.            The HasValue() API must return true.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.HasValue());
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage <non-trivial T, ErrorCode E> move constructor with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByMove)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by copying const error value.
///     2     Create rs2 ResultStorage object of ErrorCode     The HasValue() API must return false and the
///           type by moving rs1 value & verify it is error-   contained error code value must be equal to  
///           initialized with the defined test constant       error code value.
///           error code value.
///     3     Verify that rs1 is error-initialized.            The HasValue() API must return false.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.HasValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage destructor for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::~ResultStorage() 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ValueIsDestructed_DestructWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create ResultStorage object of type not          dtor_was_called variable is initially FALSE and   
///           trivially destructible by assigning const value  it turns to TRUE when NotTriviallyDestructible  
///           inside a code block.                             destructor is called.
///     2     Verify that NotTriviallyDestructible destructor  The check must be TRUE. dtor_was_called variable 
///           was called.                                      turns to TRUE, because NotTriviallyDestructible 
///                                                            destructor is called at the end of block code.   
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ValueIsDestructed_DestructWithNotTriviallyDestructibleType) {
    {
        // Arrange
        ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);
    }  // Act

    // Assert
    EXPECT_TRUE(NotTriviallyDestructible::dtor_was_called);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> destructor for ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::~ResultStorage()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ErrorIsDestructed_DestructWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create ResultStorage object of ErrorCode type    dtor_was_called variable is initially FALSE and   
///           by assigning error const value inside code       it turns to TRUE when NotTriviallyDestructible  
///           block.                                           destructor is called.
///     2     Verify that NotTriviallyDestructible destructor  The check must be FALSE. dtor_was_called variable 
///           was called.                                      remains FALSE, because ResultStorage object is    
///                                                            constructed with ErrorCode value instead of 
///                                                            NotTriviallyDestructible value (see Step 1).     
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ErrorIsDestructed_DestructWithNotTriviallyDestructibleType) {
    {
        // Arrange
        ResultStorage<NotTriviallyDestructible, ErrorCode> rs(error_);
    }  // Act

    // Assert
    EXPECT_FALSE(NotTriviallyDestructible::dtor_was_called);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator on self, for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ============================================ =================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =================================================
///     1     Create rs ResultStorage object of type not       
///           trivially destructible by assigning value.     
///           Copy rs to itself.
///     2     Verify that rs is value-initialized with     The HasValue() API must return true
///           the defined test constant value.             and the contained value must be equal to value.
/// ========= ============================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    rs = rs;

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when 1 operand is empty, for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.        
///           Copy rs1 to rs2 ResultStorage object of
///           type not trivially destructible.
///     2     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
///     3     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ =============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    // *this has no value/error and other has value
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator for non-trivially destructible T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Create rs2 ResultStorage object of type not
///           trivially destructible by copying tnd2 value.
///           Copy rs2 to rs1 ResultStorage object of
///           type not trivially destructible.
///     3     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value2.                contained value must be equal to value2.
///     4     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value2.                contained value must be equal to value2.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisHasOthersValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    NotTriviallyDestructible tnd2(value2);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(tnd2);

    // Act
    // *this and other has value
    rs1 = rs2;

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value2);
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator, when one instance contains an error and the other a non-trivially destructible value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Create rs2 ResultStorage object of ErrorCode
///           type by assigning error const value.
///           Copy rs_error to rs1 ResultStorage object.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error.                 and contained error-value must be equal to error
///     4     Verify that rs_error is error-initialized with   The HasValue() API must return false and the
///           the defined test constant error.                 contained error-value must be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs_error(error_);

    // Act
    // *this has value and other has error
    rs1 = rs_error;

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs_error.HasValue());
    EXPECT_EQ(rs_error.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> copy assignment operator when ResultStorage is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.
///           Copy rs1 to rs2 ResultStorage object.
///     2     Verify that rs2 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to  
///                                                            error code value.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to  
///                                                            error code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has no value/error and other has error
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> copy assignment operator using CoreErrorDomain value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersError_CopyAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================== ================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.
///     2     Create a ResultStorage object of ErrorCode
///           type with 16 error value and GetCoreErrorDomain()
///           error textual representation.                 
///           Copy rs2 to rs1 ResultStorage object.      
///     3     Verify that rs1 is error-initialized with          The HasValue() API must return false and the
///           the defined test constant error2 code value.       contained error code value must be equal to  
///                                                              error2 code value.
///     4     Verify that rs2 is error-initialized with          The HasValue() API must return false and the
///           the defined test constant error2 code value.       contained error code value must be equal to  
///                                                              error2 code value.
/// ========= ================================================== ================================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisHasOthersError_CopyAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(error2);

    // Act
    // *this and other has error
    rs1 = rs2;

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage objects are constructed with non-trivial T and ErrorCode E values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =============================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.
///     2     Create rs_value ResultStorage object of type not
///           trivially destructible by copying const value.
///           Assign rs_value to rs1 ResultStorage object.
///     3     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
///     4     Verify that rs_error is value-initialized with   The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ =============================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs_value(tnd_);

    // Act
    // *this has error and other has value
    rs1 = rs_value;

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs_value.HasValue());
    EXPECT_EQ(rs_value.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with non-trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs ResultStorage object of type not
///           trivially destructible by copying const value.
///           Convert rs to rvalue and assign it to itself.
///     2     Verify that rs is value-initialized with         The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    rs = std::move(rs);

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with non-trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Construct rvalue ResultStorage object of
///           type not trivially destructible by assigning
///           const value & assign it to rs1 variable.
///     2     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange & Act
    // *this has no value/error and other has value
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(tnd_);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with non-trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Construct rvalue ResultStorage object of type
///           not trivially destructible by assigning tnd2
///            value & Assign this object to rs1.
///     3     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value2.                contained value must be equal to value2.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    NotTriviallyDestructible tnd2(value2);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(tnd2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ==============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ==============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Construct ResultStorage object of ErrorCode
///           type by assigning error const value & assign
///           this object into rs1 variable.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error.                 contained error-value must be equal to error
/// ========= ================================================ ==============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    // *this has value and other has error
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> move assignment operator when ResultStorage is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Construct ResultStorage object of ErrorCode   
///           type by assigning error const value & Assign         
///           this object into rs1 variable.
///     2     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to 
///                                                            error code value.                                                             
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange & Act
    // *this has no value/error and other has error
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<non-trivial T, ErrorCode E> move assignment operator using CoreErrorDomain value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_TestInstancesHoldErrorValues_MoveAssignmentWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode    
///           type by assigning error const value.
///     2     Construct rvalue ResultStorage object of
///           ErrorCode type with 16 error value and       
///           GetCoreErrorDomain() error textual
///           representation (error2 value). Assign this
///           value into rs1 variable.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error2 code value.     contained error code value must be equal to  
///                                                            error2 code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_TestInstancesHoldErrorValues_MoveAssignmentWithNotTriviallyDestructibleType) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this and other have errors
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with not trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.
///     2     Construct rvalue ResultStorage object of type
///           not trivially destructible by assigning const
///           value & assign this object into rs1 variable.
///     3     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has error and other has value
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(tnd_);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Swap()`` API when it is passed the same instance it is invoked on.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_InvokeOnSelfInstance_DoesNothing)
///   :project: ara-core
///
/// *Test Strategy:* This is a boundary value and Interface-based test.
///
/// ========= ================================================ ===============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================================
///     1     Create rs ResultStorage object of type not       The API should have no effect, since Swap() is
///           trivially destructible by assigning const value. called on the object itself.
///           Swap rs content with itself.
/// ========= ================================================ ===============================================
///
/// @endverbatim
/// @}
// unit tests for Swap() method
TEST_F(ResultStorageTest, Swap_InvokeOnSelfInstance_DoesNothing) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    // *this and other are equal
    rs.Swap(rs);

    // Assert
    SUCCEED();
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Swap() when ResultStorage is constructed with non-trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_SwapThisAndOthersValueCorrectly_SwapWithNotTriviallyDestructibleTypeAndThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Create rs2 ResultStorage object of type not
///           trivially destructible by assigning tnd2 value.
///     3     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
///     4     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value2.                contained value must be equal to value2.
///     5     Swap content of rs1 with rs2.
///     6     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value2.                contained value must be equal to value2.
///     7     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersValueCorrectly_SwapWithNotTriviallyDestructibleTypeAndThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    NotTriviallyDestructible tnd2(value2);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(tnd2);

    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value2);

    // Act
    // *this and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Swap()`` API using 2 ResultStorage<non-trivial T, ErrorCode E> instances, both holding error values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_TestInstancesHoldErrors_SwapWithNotTriviallyDestructibleTypeSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode 
///           type by assigning error const value.            
///     2     Create a ResultStorage object of ErrorCode      
///           type by assigning error2 value. It includes  
///           16 error value and GetCoreErrorDomain().                    
///           error textual representation.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value  
///                                                            must be equal to error code value. 
///     4     Verify that rs2 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error2 code value.     contained error code value
///                                                            must be equal to error2 code value.
///     5     Swap content of rs1 with rs2.
///     6     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error2 code value.     contained error code value 
///                                                            must be equal to error2 code value. 
///     7     Verify that rs2 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to
///                                                            error code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_TestInstancesHoldErrors_SwapWithNotTriviallyDestructibleTypeSuccess) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(error2);

    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error2.Value());

    // Act
    // *this and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Swap() when ResultStorage is constructed with ErrorCode T, non-Trivial E and GetCoreErrorDomain().
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_ThisHasErrorAndOtherHasValue_SwapWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =============================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible const value.
///     2     Create rs2 ResultStorage object of ErrorCode
///           type by assigning error const value.
///           error textual representation.
///     3     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
///     4     Verify that rs2 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to
///                                                            error code value.
///     5     Swap content of rs1 with rs2.
///     6     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error code value.      contained error code value must be equal to 
///                                                            error code value.
///     7     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
/// ========= ================================================ =============================================
///
/// @endverbatim
/// @}

TEST_F(ResultStorageTest,
       Swap_ThisHasErrorAndOtherHasValue_SwapWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(error_);

    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());

    // Act
    // *this has value and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Swap() when ResultStorage<non-trivial T, ErrorCode E> is constructed with ErrorCode E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_ThisHasValueAndOtherHasError_SwapWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.
///     2     Create rs2 ResultStorage object of type not
///           trivially destructible by assigning const value.
///     3     Verify that rs1 is error-initialized with        The HasValue() API must return false and the
///           the defined test constant error.                 contained error-value must be equal to error.
///     4     Verify that rs2 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
///     5     Swap content of rs1 with rs2.
///     6     Verify that rs1 is value-initialized with        The HasValue() API must return true and the
///           the defined test constant value.                 contained value must be equal to value.
///     7     Verify that rs2 is value-initialized with        The HasValue() API must return false and the
///           the defined test constant error.                 contained error-value must be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_ThisHasValueAndOtherHasError_SwapWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(tnd_);

    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);

    // Act
    // *this has error and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}


// Tests for ResultStorage with TriviallyDestructible type

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage class for explicit copy constructor of trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object of type            The HasValue() API must return true and the
///           trivially destructible by assigning td const     contained value must be equal to value.
///           value & verify it is value-initialized with the  
///           defined test constant value. 
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage class for explicit move constructor of trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove)
///   :project: ara-core
///
/// *Test Strategy:*  This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object with a trivially   The HasValue() API must return true and the
///           destructible type by moving a defined test-value contained value must be equal to the test-value.
///           & verify it is value-initialized.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(TriviallyDestructible(12));

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial, ErrorCode E> copy constructor of ErroCode value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(E const& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create a ResultStorage object of ErrorCode type  The HasValue() API must return false and the
///           with error const value & verify it is error-     contained error-value must be equal to error.
///           initialized with the defined test const error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(error_);

    // Assert
    EXPECT_FALSE(rs.HasValue());
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> constructor that accepts an rvalue ErrorCode type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ErrorRvalueConstructor_ConstructedErrorIsValid)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =============================================
///     1     Create a ResultStorage object of ErrorCode type  The HasValue() API must return false and the
///           with a test error-code & GetCoreErrorDomain()    contained error code value must be equal to
///           error textual representation & verify that it is the test error-code value.
///           error-initialized with the test error-code.
/// ========= ================================================ =============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ErrorRvalueConstructor_ConstructedErrorIsValid) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(ErrorCode(41, ara::core::GetCoreErrorDomain()));

    // Assert
    EXPECT_FALSE(rs.HasValue());
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy constructor with trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage const& other) 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =============================================
///     1     Create rs1 ResultStorage object of type
///           trivially destructible by assigning const value.
///     2     Create rs2 ResultStorage object of type          The HasValue() API must return true and the
///           trivially destructible by copying rs1 const      contained value must be equal to value.
///           value & verify it is value-initialized with
///           the defined test constant value.
/// ========= ================================================ =============================================
///
/// @endverbatim
/// @}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy constructor with <trivial, ErrorCode E> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage const& other) 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByCopy)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by copying error const value.     
///     2     Create rs2 ResultStorage object of ErrorCode     The HasValue() API must return false and the
///           type by copying rs1 & verify it is error-        contained error code value must be equal to  
///           initialized with the defined test constant       error code value.
///           error code value.          
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move constructor with trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByMove)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ ============================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ============================================
///     1     Create rs1 ResultStorage object of type
///           trivially destructible by assigning const value.
///     2     Create rs2 ResultStorage object of type          The HasValue() API must return true and the
///           trivially destructible by moving rs1 value       contained value must be equal to value.
///           & verify it is value-initialized with
///           the defined test constant value.
///    3      Verify that rs1 is value-initialized.            The HasValue() API must return true.
/// ========= ================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.HasValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> move constructor with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByMove)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.     
///     2     Create rs2 ResultStorage object of ErrorCode     The check for containing a value using HasValue()
///           type by moving rs1 value & verify it is error-   API must be FALSE and contained error code value  
///           initialized with the defined test constant       must be equal to error code value.
///           error code value.          
///     3     Verify that rs1 is error-initialized.            The check for containing a value using HasValue()
///                                                            API must be FALSE.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.HasValue());
}

// copy assignment operator

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs ResultStorage object of type           
///           trivially destructible by assigning td const 
///           value.         
///           Copy rs to itself.
///     2     Verify that rs is value-initialized with         The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    rs = rs;

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type
///           trivially destructible by assigning const value.
///           Copy rs1 to rs2 ResultStorage object of
///           type trivially destructible.
///     2     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
///     3     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    // *this has no value/error and other has value
    ResultStorage<TriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersValue_CopyAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type           
///           trivially destructible by assigning td 
///           const value.
///     2     Create rs2 ResultStorage object of type           
///           trivially destructible by assigning td2 value.             
///           Copy rs2 to rs1.
///     3     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value2.                API must be TRUE and contained value must be
///                                                            equal to value2.
///     4     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value2.                API must be TRUE and contained value must be
///                                                            equal to value2.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersValue_CopyAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    TriviallyDestructible td2(value2);
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(td2);

    // Act
    // *this and other has value
    rs1 = rs2;

    // Assert
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value2);
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage objects are constructed with trivial T and ErrorCode E values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type           
///           trivially destructible by assigning td const
///           value.
///     2     Create rs2 ResultStorage object of ErrorCode         
///           type by assigning error const value.             
///           Assign rs_error to rs1 ResultStorage object.            
///     3     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error code value.      API must be FALSE and contained error-value must 
///                                                            be equal to error code value.
///     4     Verify that rs_error is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error code value.      API must be FALSE and contained error-value must be
///                                                            be equal to error code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs_error(error_);

    // Act
    // *this has value and other has error
    rs1 = rs_error;

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs_error.HasValue());
    EXPECT_EQ(rs_error.error_.Value(), error_.Value());
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage is constructed with <trivial, ErrorCode E> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.            
///           Copy rs1 to rs2 ResultStorage object.
///     2     Verify that rs2 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error code value.      API must be FALSE and contained error-value must 
///                                                            be equal to error code value.
///     3     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error code value.      API must be FALSE and contained error-value must
///                                                            be equal to error code value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has no value/error and other has error
    ResultStorage<TriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> copy assignment operator when both test instances hold different error values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_TestInstancesHoldErrors_CopyAssignmentWithTriviallyDestructibleTypeSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a boundary-value and Interface-based test.
///
/// ========= ================================================= =================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.            
///     2     Create rs2 ResultStorage object of ErrorCode      
///           type with 16 error value and GetCoreErrorDomain()                    
///           error textual representation.                 
///           Copy rs2 to rs1 ResultStorage object.      
///     3     Verify that rs1 is error-initialized with         The check for containing a value using HasValue()
///           the defined test constant error2.                 API must be FALSE and contained error-value must 
///                                                             be equal to error2.
///     4     Verify that rs2 is error-initialized with         The check for containing a value using HasValue()
///           the defined test constant error2.                 API must be FALSE and contained error-value must 
///                                                             be equal to error2.
/// ========= ================================================= =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_TestInstancesHoldErrors_CopyAssignmentWithTriviallyDestructibleTypeSuccess) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error2);

    // Act
    // *this and other have errors
    rs1 = rs2;

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage copy assignment operator when ResultStorage objects are constructed with trivial T and ErrorCode E values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.             
///     2     Create rs_value ResultStorage object of type           
///           trivially destructible by copying td const 
///           value.
///           Assign rs_value to rs1 ResultStorage object.            
///     3     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained error-value must 
///                                                            be equal to value.
///     4     Verify that rs_error is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained error-value must
///                                                            be equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs_value(td_);

    // Act
    // *this has error and other has value
    rs1 = rs_value;

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs_value.HasValue());
    EXPECT_EQ(rs_value.value_.GetValue(), value_);
}

// move assignment operator

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs ResultStorage object of type          
///           trivially destructible by copying td const 
///           value.         
///           Move resources of rs to itself.
///     2     Verify that rs is value-initialized with         The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    rs = std::move(rs);

    // Assert
    EXPECT_TRUE(rs.HasValue());
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Construct rvalue ResultStorage object of           
///           type trivially destructible by assigning  
///           td const value & Assign this object to 
///           rs1 ResultStorage variable.         
///     2     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange & Act
    // *this has no value/error and other has value
    ResultStorage<TriviallyDestructible, ErrorCode> rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td_);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type          
///           trivially destructible by assigning td 
///           const value.
///     2     Construct rvalue ResultStorage object of type           
///           trivially destructible by assigning td2 
///            value & Assign this object to rs2 variable.             
///     3     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value2.                API must be TRUE and contained value must be
///                                                            equal to value2.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    TriviallyDestructible td2(value2);
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> move assignment operator when ResultStorage is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type          
///           trivially destructible by assigning td 
///           const value.
///     2     Construct ResultStorage object of ErrorCode          
///           type by assigning error const value & Assign            
///           this object into rs1 variable.      
///     3     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    // *this has value and other has error
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> move assignment operator when ResultStorage is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Construct ResultStorage object of ErrorCode          
///           type by assigning error const value & Assign            
///           this object into rs1 variable.      
///     2     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange & Act
    // *this has no value/error and other has error
    ResultStorage<TriviallyDestructible, ErrorCode> rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage<trivial T, ErrorCode E> move assignment operator when both test instances hold different error values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasOthersError_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a boundary-value and Interface-based test.
///
/// ========= ================================================== =================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.            
///     2     Construct rvalue ResultStorage object of ErrorCode      
///           type with 16 error value and GetCoreErrorDomain()                    
///           error textual representation (error2 value).                 
///           Assign this object into rs1 variable.      
///     3     Verify that rs1 is error-initialized with          The check for containing a value using HasValue()
///           the defined test constant error2.                  API must be FALSE and contained error-value must 
///                                                              be equal to error2.
/// ========= ================================================== =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersError_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this and other have errors
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move assignment operator when ResultStorage is constructed with trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::operator=(ResultStorage&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.  
///     2     Construct rvalue ResultStorage object of type          
///           trivially destructible by assigning td 
///           const value & Assign this object into rs1.      
///     3     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be 
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has error and other has value
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td_);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

// unit tests for Swap() method

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Swap()`` API when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_DoesNothing_SwapWithTriviallyDestructibleTypeAndThisAndOtherAreEqual)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs ResultStorage object of type          
///           trivially destructible by assigning td const 
///           value.         
///           Swap rs content with itself.
///     2     Verify that swap test is successful by           Generates success.
///           by calling SUCCEED().                               
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Swap_DoesNothing_SwapWithTriviallyDestructibleTypeAndThisAndOtherAreEqual) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    // *this and other are equal
    rs.Swap(rs);

    // Assert
    SUCCEED();
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Swap() when ResultStorage is constructed with trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_SwapThisAndOthersValueCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type           
///           trivially destructible by assigning td const 
///           value. 
///     2     Create rs2 ResultStorage object of type           
///           trivially destructible by assigning tnd2 value. 
///     3     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value. 
///     4     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value2.                API must be TRUE and contained value must be
///                                                            equal to value2.
///     5     Swap content of rs1 with rs2.   
///     6     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value2.                API must be TRUE and contained value must be
///                                                            equal to value2. 
///     7     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersValueCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    TriviallyDestructible td2(value2);
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(td2);

    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value2);

    // Act
    // *this and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value2);
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Swap()`` API when both ResultStorage<T, E> test instances hold different error values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_SwapThisAndOthersErrorCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.            
///     2     Create a ResultStorage object of ErrorCode      
///           type by assigning error2 value. It includes  
///           16 error value and GetCoreErrorDomain().                    
///           error textual representation.   
///     3     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error. 
///     4     Verify that rs2 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error2.                API must be FALSE and contained error-value must
///                                                            be equal to error2.
///     5     Swap content of rs1 with rs2.   
///     6     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error2.                API must be FALSE and contained error-value must
///                                                            be equal to error2. 
///     7     Verify that rs2 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersErrorCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error2);

    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error2.Value());

    // Act
    // *this and other have errors
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Swap()`` API when lhs instance holds the value of a trivially-destructible type and rhs test object holds an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_ThisHasErrorAndOtherHasValue_SwapWithTriviallyDestructibleTypeSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type           
///           trivially destructible by assigning td const
///           value.
///     2     Create rs2 ResultStorage object of ErrorCode      
///           type by assigning error const value.                    
///           error textual representation.
///     3     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value. 
///     4     Verify that rs2 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must
///                                                            be equal to error.
///     5     Swap content of rs1 with rs2.
///     6     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error2. 
///     7     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Swap_ThisHasErrorAndOtherHasValue_SwapWithTriviallyDestructibleTypeSuccess) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error_);

    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());

    // Act
    // *this has value and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Swap()`` API when rhs instance holds the value of a trivially-destructible type and lhs test object holds an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Swap(ResultStorage& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Swap_ThisHasValueAndOtherHasError_SwapWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of ErrorCode
///           type by assigning error const value.            
///     2     Create rs2 ResultStorage object of type           
///           trivially destructible by assigning td const 
///           value.   
///     3     Verify that rs1 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must
///                                                            be equal to error. 
///     4     Verify that rs2 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value.
///     5     Swap content of rs1 with rs2.   
///     6     Verify that rs1 is value-initialized with        The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to value. 
///     7     Verify that rs2 is error-initialized with        The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest,
       Swap_ThisHasValueAndOtherHasError_SwapWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(td_);

    EXPECT_FALSE(rs1.HasValue());
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.value_.GetValue(), value_);

    // Act
    // *this has error and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.HasValue());
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.HasValue());
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Error() when ResultStorage<non-trivial T, ErrorCode E> is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_ConstRefWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Get ErrorCode from "result" by calling Error()   The check returns TRUE.
///           function. Verify that its value is equal to  
///           error value by using Value() function.        
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_ConstRefWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = result.Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Error() when ResultStorage<not-trivial T, ErrorCode E> is constructed with ErrorCode Eobject and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_RValueRefWithNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Get ErrorCode from "result" by casting "result"  The check returns TRUE.
///           to rvalue and then by calling Error(). Verify    
///           that its value is equal to error value by  
///           using Value() function. 
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_RValueRefWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = std::move(result).Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Value()`` API when the test instance is constructed with non-trivial T type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_ConstRefIfAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ===========================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===========================      
///     1     Create "result" ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Verify that the "result" value is equal to the   The check returns TRUE.
///           used test-value by using Value() function.
/// ========= ================================================ ===========================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_ConstRefIfAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);

    // Act & Assert
    EXPECT_EQ(result.Value().GetValue(), tnd_.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ``Value()`` when called on an rvalue test instance constructed with non-trivial T type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_RValueRefIfAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================== =========================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =========================      
///     1     Create "result" ResultStorage object of type not
///           trivially destructible by assigning const value.
///     2     Get Value from "result" by casting "result"        The check shows equality
///           to rvalue and then calling Value(). Verify that    between the contained &
///           its value is equal to test-value by using Value(). test-values.
/// ========= ================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_RValueRefIfAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);

    // Act & Assert
    EXPECT_EQ(std::move(result).Value().GetValue(), tnd_.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Value() failure when ResultStorage<non-trivial T, ErrorCode E> is constructed with ErrorCode E value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_ConstRefElseAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Verify that "result" is error-initialized by     Value() calls Abort() command.
///           calling Value().                                 
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_ConstRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(
        result.Value(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, false>\\]\\[FATAL\\] lval Value\\(\\) called on an instance containing an error");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Value() failure when ResultStorage is constructed with ErrorCode E and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_RValueRefElseAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Convert "result" to rvalue & Verify that         Value() calls Abort() command.
///           this object is error-initialized by calling    
///           Value().                                                  
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_RValueRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(
        std::move(result).Value(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, false>\\]\\[FATAL\\] rval Value\\(\\) called on an instance containing an error");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Error() failure when ResultStorage is constructed with not-trivial T value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_ConstRefElseAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type
///           not trivially destructible by using const value.
///     2     Verify that "result" is value-initialized by     Error() calls Abort() command.
///           calling Error().
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_ConstRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(
        result.Error(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, false>\\]\\[FATAL\\] lval Error\\(\\) called on an instance containing a value");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Error() failure when ResultStorage is constructed with not-trivial T and std::move().
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_RValueRefElseAndNotTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type
///           not trivially destructible by using const value.
///     2     Convert "result" to rvalue & Verify that this     Error() calls Abort() command.
///           object is value-initialized by calling Error().
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_RValueRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(
        std::move(result).Error(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, false>\\]\\[FATAL\\] rval Error\\(\\) called on an instance containing a value");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructError() when ResultStorage is constructed with non-trivial.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructError_NotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type not
///           trivially destructible by using const value.
///     2     Verify that "result" is value-initialized.       The check for containing a value using HasValue()
///                                                            API must be TRUE.
///     3     Redefine "result" ResultStorage object with
///           ErrorCode type and with error const value by
///           using ConstructError().
///     4     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructError_NotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    EXPECT_TRUE(result.HasValue());

    // Act
    result.ConstructError(error_);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructError() when ResultStorage<non-trivial T, ErrorCode E> is constructed with ErrorCode E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructError_ThisHasErrorForNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create result ResultStorage object of ErrorCode           
///           type with error const value.
///     2     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
///     3     Redefine "result" ResultStorage object with          
///           ErrorCode type and with error2 value by
///           using ConstructError().
///     4     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error2.                API must be FALSE and contained error-value must 
///                                                            be equal to error2.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructError_ThisHasErrorForNotTriviallyDestructibleType) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error_.Value());

    // Act
    result.ConstructError(error2);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructValue() when ResultStorage<non-trivial T, ErrorCode E> is constructed with ErrorCode E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructValue_NotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of
///           ErrorCode type with error const value.
///     2     Verify that "result" is error-initialized.       The check for containing a value using HasValue()
///                                                            API must be FALSE.
///     3     Redefine "result" ResultStorage object of type
///           not trivially destructible by using const value.
///     4     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to the used test-value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructValue_NotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    EXPECT_FALSE(result.HasValue());

    // Act
    result.ConstructValue(tnd_);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), tnd_.GetValue());
}


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructValue() when ResultStorage is constructed with non-trivial T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructValue_ThisHasValueForNotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type
///           not trivially destructible by using const value.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant value.                 API must be TRUE and contained value must be
///                                                            equal to the test-value.
///     3     Redefine "result" ResultStorage object of type
///           not trivially destructible by using a new const
///           value with ConstructValue().
///     4     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined second test constant value.          API must be TRUE and contained value must BE
///                                                            equal to the second test-value.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructValue_ThisHasValueForNotTriviallyDestructibleType) {
    // Arrange
    int value = 92;
    const NotTriviallyDestructible tnd2 = NotTriviallyDestructible(value);
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), tnd_.GetValue());

    // Act
    result.ConstructValue(tnd2);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), tnd2.GetValue());
}

// tests for TriviallyDestructible

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Error() when ResultStorage<trivial T, ErrorCode E> is constructed with ErrorCode E object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_ConstRefWithTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Get ErrorCode from "result" by calling Error()   The check returns TRUE.
///           function. Verify that its value is equal to  
///           error value using Value() function.        
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_ConstRefWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = result.Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Error() when ResultStorage is constructed with trivial T object and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_RValueRefWithTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================== =================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Get ErrorCode from "result" by converting "result" The check returns TRUE.
///           to rvalue and then by calling Error(). Verify    
///           that its value is equal to error value by  
///           using Value() function. 
/// ========= ================================================== =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_RValueRefWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = std::move(result).Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Value() when ResultStorage is constructed with trivial T object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_ConstRefIfAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ ===========================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===========================    
///     1     Create "result" ResultStorage object of type
///           trivially destructible by using a const value.
///     2     Verify that the "result" value is equal to the   The check returns TRUE.
///           test-value by using Value() function.
/// ========= ================================================ ===========================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_ConstRefIfAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EQ(result.Value().GetValue(), td_.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage Value() when ResultStorage is constructed with trivial T and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_RValueRefIfAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================      
///     1     Create "result" ResultStorage object of type           
///           trivially destructible by assigning td  
///           const value.   
///     2     Get Value from "result" by casting "result"      The check returns TRUE.
///           to rvalue and then calling Value().     
///           Verify that its value is equal to td value by  
///           using Value() function.       
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_RValueRefIfAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EQ(std::move(result).Value().GetValue(), td_.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Value() failure when ResultStorage<trivial T, ErrorCode E> is constructed with ErrorCode E object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_ConstRefElseAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Verify that "result" is error-initialized by     Value() calls Abort() command.
///           calling Value().                                 
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_ConstRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act & Assert
    EXPECT_EXIT(
        result.Value(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, true>\\]\\[FATAL\\] lval Value\\(\\) called on an instance containing an error");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Value() failure when ResultStorage<trivial T, ErrorCode E> is constructed with ErrorCode E object and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Value() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Value_RValueRefElseAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of          
///           ErrorCode type with error const value.
///     2     Convert "result" to rvalue & Verify that         Value() calls Abort() command.
///           this object is error-initialized by calling    
///           Value().                                                  
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Value_RValueRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act & Assert
    EXPECT_EXIT(
        std::move(result).Value(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, true>\\]\\[FATAL\\] rval Value\\(\\) called on an instance containing an error");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Error() failure when ResultStorage is constructed with trivial T object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_ConstRefElseAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           trivially destructible by assigning td  
///           const value.   
///     2     Verify that "result" is value-initialized by     Error() calls Abort() command.
///           calling Error().                                 
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_ConstRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EXIT(
        result.Error(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, true>\\]\\[FATAL\\] lval Error\\(\\) called on an instance containing a value");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the Error() failure when ResultStorage is constructed with trivial T object and std::move() is used.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::Error() const& 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, Error_RValueRefElseAndTrivialDtorType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-& Fault Injection based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           trivially destructible by assigning td  
///           const value.   
///     2     Convert "result" to rvalue & Verify that this     Error() calls Abort() command.
///           object is value-initialized by calling Error().                                       
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, Error_RValueRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EXIT(
        std::move(result).Error(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::ResultStorage<T, E, true>\\]\\[FATAL\\] rval Error\\(\\) called on an instance containing a value");
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructError() when ResultStorage is constructed with trivial T object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructError_TriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create rs1 ResultStorage object of type            
///           trivially destructible by assigning td const 
///           value. 
///     2     Verify that "result" is value-initialized.       The check for containing a value using HasValue()
///                                                            API must be TRUE.
///     3     Redefine "result" ResultStorage object with          
///           ErrorCode type and with error const value by
///           using ConstructError().
///     4     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructError_TriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);
    EXPECT_TRUE(result.HasValue());

    // Act
    result.ConstructError(error_);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error_.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructError() when ResultStorage<trivial T, ErrorCode E> is constructed with ErrorCode E object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructError_ThisHasErrorForTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create result ResultStorage object of ErrorCode           
///           type with error const value.
///     2     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error-value must 
///                                                            be equal to error.
///     3     Redefine "result" ResultStorage object with          
///           ErrorCode type and with error2 value by
///           using ConstructError().
///     4     Verify that "result" is error-initialized with   The check for containing a value using HasValue()
///           the defined test constant error2.                API must be FALSE and contained error-value must 
///                                                            be equal to error2.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructError_ThisHasErrorForTriviallyDestructibleType) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error_.Value());

    // Act
    result.ConstructError(error2);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), error2.Value());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructValue() when ResultStorage is constructed with ErrorCode E object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructValue_NotTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================= =================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =================================================
///     1     Create "result" ResultStorage object of ErrorCode           
///           type with error const value .
///     2     Verify that "result" is error-initialized.        The check for containing a value using HasValue()
///                                                             API must be FALSE.
///     3     Redefine "result" ResultStorage object of type           
///           not trivially destructible by assigning td  
///           const value with ConstructValue() function.   
///     4     Verify that "result" is value-initialized with    The check for containing a value using HasValue()
///           the defined test constant td.                     API must be TRUE and contained value must BE
///                                                             equal to td.
/// ========= ================================================= =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructValue_TriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);
    EXPECT_FALSE(result.HasValue());

    // Act
    result.ConstructValue(td_);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), td_.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage ConstructValue() when ResultStorage is constructed with trivial T object.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ConstructValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ConstructValue_ThisHasValueForTriviallyDestructibleType)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type
///           not trivially destructible by assigning td
///           const value.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant td.                    API must be TRUE and contained value must be
///                                                            equal to td.
///     3     Redefine "result" ResultStorage object of type           
///           not trivially destructible by assigning td2
///           const value with ConstructValue().
///     4     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant td2.                   API must be TRUE and contained value must be
///                                                            equal to td2.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ConstructValue_ThisHasValueForTriviallyDestructibleType) {
    // Arrange
    int value = 12;
    const TriviallyDestructible td2 = TriviallyDestructible(value);
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), td_.GetValue());

    // Act
    result.ConstructValue(td2);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().GetValue(), td2.GetValue());
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move constructor with <int, ErrorCode> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T&& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, MoveConstructor_OtherHasNoValue)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "rs1" ResultStorage object of type           
///           int by assigning 42 value.
///     2     Create "rs2" ResultStorage object of type           
///           int by moving resources of rs1.   
///     3     Verify that "rs1" is value-initialized.          The check for containing a value using HasValue()
///                                                            API must be TRUE.
///     4     Verify that "rs2" is value-initialized with      The check for containing a value using HasValue()
///           the defined test constant 42.                    API must be TRUE and contained value must be
///                                                            equal to 42.
///     5     Create "rs3" ResultStorage object of type           
///           ErrorCode by assigning error const value.
///     6     Create "rs4" ResultStorage object of type           
///           ErrorCode by moving resources of rs3.
///     7     Verify that "rs3" is error-initialized.          The check for containing a value using HasValue()
///                                                            API must be FALSE.
///     8     Verify that "rs4" is error-initialized with      The check for containing a value using HasValue()
///           the defined test constant error.                 API must be FALSE and contained error value must 
///                                                            be equal to error.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, MoveConstructor_OtherHasNoValue) {
    ResultStorage<int, ErrorCode> rs1(42);

    // Move construct a new ResultStorage object from the first one
    ResultStorage<int, ErrorCode> rs2(std::move(rs1));

    // Verify that rs1 is in a "moved-from" state with has_value_ set to false
    EXPECT_TRUE(rs1.HasValue());

    // Verify that rs2 has the expected value
    EXPECT_TRUE(rs2.HasValue());
    EXPECT_EQ(rs2.Value(), 42);

    ResultStorage<int, ErrorCode> rs3(error_);
    ResultStorage<int, ErrorCode> rs4(std::move(rs3));

    // Verify that rs3 is in a "moved-from" state with has_value_ set to false
    EXPECT_FALSE(rs3.HasValue());

    // Verify that rs4 has the expected error
    EXPECT_FALSE(rs4.HasValue());
    EXPECT_EQ(rs4.Error().Value(), error_.Value());
}
} // namespace core_resultstorage_ut


class TrackedValueType {
   public:
    TrackedValueType() : value_{0} {
        construction_count_ += 1;
    }

    explicit TrackedValueType(const int& v) : value_(v) {
        construction_count_ += 1;
    }

    TrackedValueType(const TrackedValueType& other) : value_(other.value_) {
        construction_count_ += 1;
    }

    TrackedValueType(TrackedValueType&& other) noexcept : value_(std::move(other.value_)) {
        construction_count_ += 1;
    }

    ~TrackedValueType() {
        destruction_count_ += 1;
    }

    static int construction_count_;
    static int destruction_count_;

   private:
    int value_;
};

int TrackedValueType::construction_count_ = 0;
int TrackedValueType::destruction_count_ = 0;

// Helper function to check if a type is const qualified
template <typename T>
constexpr bool is_const = std::is_const<typename std::remove_reference<T>::type>::value;

// Helper function to check if a type is volatile qualified
template <typename T>
constexpr bool is_volatile = std::is_volatile<typename std::remove_reference<T>::type>::type::value;

// Helper function to check if a type is a pointer
template <typename T>
constexpr bool is_pointer = std::is_pointer<typename std::remove_reference<T>::type>::type::value;

// Helper function to check if a type is a reference
template <typename T>
constexpr bool is_reference = std::is_reference<T>::type::value;


namespace core_resultstorage_ut {


/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage move constructor & destructor using a custom ``TrackedValueType`` for tracking number of calls to the constructor and destructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(ResultStorage&& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::~ResultStorage() 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, MoveConstructor_ValueDestructedNoMemoryLeak)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Construct TrackedValueType object and then       construction_count is equal to 2, because 
///           assign this value into obj1 ResultStorage        a TrackedValueType object is firstly constructed   
///           object inside a code block.                      and then it constructed again by using move
///                                                            constructor in the ResultStorage object.
///                                                            destruction_count is equal to 1, because 
///                                                            destructor is called only, when move constructor
///                                                            is called.
///     2     Construct obj2 ResultStorage object by moving    construction_count is equal to 3, because 
///           resources on obj1 to it inside in the same code  TrackedValueType move constructor is called 
///           block.                                           again.    
///     3     Check that construction_count is equal to        This is TRUE, because after the code block end,  
///           destruction_count outside the code block.        destructor is called for all the constructed 
///                                                            TrackedValueType object. construction_count
///                                                            and destruction_count are equal to zero.    
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
// Test that the move constructor of ResultStorage correctly moves the value from obj1 to obj2,
// destructs the moved object's value, and does not result in any memory leaks. We use a TrackedValueType
// to ensure that the object's value is constructed and destructed at the expected times.
TEST_F(ResultStorageTest, MoveConstructor_ValueDestructedNoMemoryLeak) {
    // Arrange
    TrackedValueType::construction_count_ = 0;
    TrackedValueType::destruction_count_ = 0;

    {
        // Construct TrackedValueType and move it to obj1
        ResultStorage<TrackedValueType, ErrorCode> obj1(TrackedValueType(42));

        ASSERT_EQ(TrackedValueType::construction_count_, 2);  // ctor and move ctor
        ASSERT_EQ(TrackedValueType::destruction_count_, 1);   // temporary is destroyed

        // Act
        // Move obj1 to obj2
        ResultStorage<TrackedValueType, ErrorCode> obj2(std::move(obj1));
        ASSERT_EQ(TrackedValueType::construction_count_, 3);
    }

    ASSERT_TRUE(TrackedValueType::construction_count_ == TrackedValueType::destruction_count_);

    TrackedValueType::construction_count_ = 0;
    TrackedValueType::destruction_count_ = 0;
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage constructor with <const int, ErrorCode> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructWithConstValueType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           int by assigning 42 const value.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant 42.                    API must be TRUE and contained value must be
///                                                            equal to 42.
///     3     Verify that value of result has const            The check returns TRUE.
///           type.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructWithConstValueType) {
    // Arrange
    const int value = 42;

    // Act
    ResultStorage<const int, ErrorCode> result(value);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(value, result.Value());
    EXPECT_TRUE(is_const<decltype(result.Value())>);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage constructor with <const int*, ErrorCode> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructWithConstPointerValueType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           const int pointer by assigning 42.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant 42.                    API must be TRUE and contained value must be
///                                                            equal to 42.
///     3     Verify that value of result has const            The checks return TRUE.
///           pointer type.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructWithConstPointerValueType) {
    // Arrange
    const int value = 42;
    const int* ptr = &value;

    // Act
    ResultStorage<const int*, ErrorCode> result(ptr);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(value, *result.Value());
    EXPECT_TRUE(is_pointer<decltype(result.Value())>);
    EXPECT_TRUE(is_const<std::remove_pointer_t<decltype(result.Value())>>);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage constructor with <votatile int, ErrorCode> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructWithVolatileValueType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           votatile int by assigning 42.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant 42.                    API must be TRUE and contained value must be
///                                                            equal to 42.
///     3     Verify that value of result has volatile         The check returns TRUE.
///           type.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructWithVolatileValueType) {
    // Arrange
    volatile int value = 42;

    // Act
    ResultStorage<volatile int, ErrorCode> result(value);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(value, result.Value());
    EXPECT_TRUE(is_volatile<decltype(result.Value())>);
}

/// @page ResultStorageUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ResultStorage constructor with <volatile int*, ErrorCode> value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ResultStorage::ResultStorage(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_resultstorage_ut::TEST_F(ResultStorageTest, ResultStorage_ConstructWithVolatilePointerValueType)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create "result" ResultStorage object of type           
///           votatile int pointer by assigning 42.
///     2     Verify that "result" is value-initialized with   The check for containing a value using HasValue()
///           the defined test constant 42.                    API must be TRUE and contained value must be
///                                                            equal to 42.
///     3     Verify that value of result has volatile         The checks return TRUE.
///           pointer type.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(ResultStorageTest, ResultStorage_ConstructWithVolatilePointerValueType) {
    // Arrange
    volatile int value = 42;
    volatile int* ptr = &value;

    // Act
    ResultStorage<volatile int*, ErrorCode> result(ptr);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(value, *result.Value());
    EXPECT_TRUE(is_pointer<decltype(result.Value())>);
    EXPECT_TRUE(is_volatile<decltype(*result.Value())>);
}

} // namespace core_resultstorage_ut
