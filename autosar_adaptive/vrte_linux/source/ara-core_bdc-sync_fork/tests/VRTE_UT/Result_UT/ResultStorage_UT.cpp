//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <type_traits>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"

#define private public
#include "ara/core/internal/result_storage.h"
#undef private

#include "gtest/gtest.h"

using ara::core::ErrorCode;
using ara::core::internal::ResultStorage;

class TriviallyDestructible {
    int value_;

   public:
    explicit TriviallyDestructible(const int& v) : value_(v) {
    }
    const int& GetValue() const {
        return value_;
    }
};

class NotTriviallyDestructible {
    int value_;

   public:
    static bool dtor_was_called;
    ~NotTriviallyDestructible() {
        dtor_was_called = true;
    }
    explicit NotTriviallyDestructible(const int& v) : value_(v) {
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

TEST_F(ResultStorageTest, StaticTypeProperties) {
    static_assert(std::is_class<ResultStorage<int, ErrorCode>>::value, "ResultStorage is not a class type");
    static_assert(std::is_trivially_destructible<ResultStorage<TriviallyDestructible, ErrorCode>>::value,
                  "ResultStorage with class type TriviallyDestructible is not trivially destructible");
    static_assert(!std::is_trivially_destructible<ResultStorage<NotTriviallyDestructible, ErrorCode>>::value,
                  "ResultStorage with class type NotTriviallyDestructible is trivially destructible");
}

TEST_F(ResultStorageTest,
       ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(NotTriviallyDestructible(12));

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(error_);

    // Assert
    EXPECT_FALSE(rs.has_value_);
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(ErrorCode(41, ara::core::GetCoreErrorDomain()));

    // Assert
    EXPECT_FALSE(rs.has_value_);
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithNotTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_FALSE(rs1.has_value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithNotTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.has_value_);
}

TEST_F(ResultStorageTest, ResultStorage_ValueIsDestructed_DestructWithNotTriviallyDestructibleType) {
    {
        // Arrange
        ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);
    }  // Act

    // Assert
    EXPECT_TRUE(NotTriviallyDestructible::dtor_was_called);
}

TEST_F(ResultStorageTest, ResultStorage_ErrorIsDestructed_DestructWithNotTriviallyDestructibleType) {
    {
        // Arrange
        ResultStorage<NotTriviallyDestructible, ErrorCode> rs(error_);
    }  // Act

    // Assert
    EXPECT_FALSE(NotTriviallyDestructible::dtor_was_called);
}

// copy assignment operator
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    rs = rs;

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    // *this has no value/error and other has value
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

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
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value2);
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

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
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs_error.has_value_);
    EXPECT_EQ(rs_error.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has no value/error and other has error
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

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
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error2.Value());
}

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
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs_value.has_value_);
    EXPECT_EQ(rs_value.value_.GetValue(), value_);
}

// move assignment operator
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    rs = std::move(rs);

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange & Act
    // *this has no value/error and other has value
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(tnd_);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    NotTriviallyDestructible td2(value2);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(td2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);

    // Act
    // *this has value and other has error
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithNotTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange & Act
    // *this has no value/error and other has error
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

TEST_F(
    ResultStorageTest,
    AssignmentOperator_ThisHasOthersError_MoveAssignmentWithNotTriviallyDestructibleTypeAndBothThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this and other has error
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(error2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has error and other has value
    rs1 = ResultStorage<NotTriviallyDestructible, ErrorCode>(tnd_);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

// unit tests for Swap() method
TEST_F(ResultStorageTest, Swap_DoesNothing_SwapWithNotTriviallyDestructibleTypeAndThisAndOtherAreEqual) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs(tnd_);

    // Act
    // *this and other are equal
    rs.Swap(rs);

    // Assert
    SUCCEED();
}

TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersValueCorrectly_SwapWithNotTriviallyDestructibleTypeAndThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    NotTriviallyDestructible tnd2(value2);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(tnd2);

    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value2);

    // Act
    // *this and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersErrorCorrectly_SwapWithNotTriviallyDestructibleTypeAndThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(error2);

    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error2.Value());

    // Act
    // *this and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       Swap_ThisHasErrorAndOtherHasValue_SwapWithNotTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(tnd_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(error_);

    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());

    // Act
    // *this has value and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       Swap_ThisHasValueAndOtherHasError_SwapWithNotTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<NotTriviallyDestructible, ErrorCode> rs2(tnd_);

    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);

    // Act
    // *this has error and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

// Tests for ResultStorage with TriviallyDestructible type

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(TriviallyDestructible(12));

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByExplicitCopy) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(error_);

    // Assert
    EXPECT_FALSE(rs.has_value_);
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByExplicitMove) {
    // Arrange & Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs(ErrorCode(41, ara::core::GetCoreErrorDomain()));

    // Assert
    EXPECT_FALSE(rs.has_value_);
    EXPECT_EQ(rs.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByCopy) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(rs1);

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedValueIsValid_ConstructWithTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_FALSE(rs1.has_value_);
}

TEST_F(ResultStorageTest, ResultStorage_ConstructedErrorIsValid_ConstructWithTriviallyDestructibleTypeByMove) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(std::move(rs1));

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.has_value_);
}

// copy assignment operator
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_CopySelfAssignmentWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    rs = rs;

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameValue_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    // *this has no value/error and other has value
    ResultStorage<TriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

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
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value2);
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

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
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs_error.has_value_);
    EXPECT_EQ(rs_error.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisAndOtherHasSameError_CopyAssignmentWithTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has no value/error and other has error
    ResultStorage<TriviallyDestructible, ErrorCode> rs2 = rs1;

    // Assert
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersError_CopyAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error2);

    // Act
    // *this and other has error
    rs1 = rs2;

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error2.Value());
}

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
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs_value.has_value_);
    EXPECT_EQ(rs_value.value_.GetValue(), value_);
}

// move assignment operator
TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveSelfAssignmentWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    rs = std::move(rs);

    // Assert
    EXPECT_TRUE(rs.has_value_);
    EXPECT_EQ(rs.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest, AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasValue) {
    // Arrange & Act
    // *this has no value/error and other has value
    ResultStorage<TriviallyDestructible, ErrorCode> rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td_);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersValue_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    TriviallyDestructible td2(value2);
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);

    // Act
    // *this has value and other has error
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, AssignmentOperator_ThisHasError_MoveAssignmentWithTriviallyDestructibleTypeAndOtherHasError) {
    // Arrange & Act
    // *this has no value/error and other has error
    ResultStorage<TriviallyDestructible, ErrorCode> rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error_);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasOthersError_MoveAssignmentWithTriviallyDestructibleTypeAndBothThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this and other has error
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(error2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
}

TEST_F(ResultStorageTest,
       AssignmentOperator_ThisHasValue_MoveAssignmentWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);

    // Act
    // *this has error and other has value
    rs1 = ResultStorage<TriviallyDestructible, ErrorCode>(td_);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
}

// unit tests for Swap() method
TEST_F(ResultStorageTest, Swap_DoesNothing_SwapWithTriviallyDestructibleTypeAndThisAndOtherAreEqual) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs(td_);

    // Act
    // *this and other are equal
    rs.Swap(rs);

    // Assert
    SUCCEED();
}

TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersValueCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasValue) {
    // Arrange
    int value2 = 16;
    TriviallyDestructible td2(value2);
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(td2);

    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value2);

    // Act
    // *this and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value2);
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       Swap_SwapThisAndOthersErrorCorrectly_SwapWithTriviallyDestructibleTypeAndThisAndOtherHasError) {
    // Arrange
    auto error2 = ErrorCode(16, ara::core::GetCoreErrorDomain());
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error2);

    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error2.Value());

    // Act
    // *this and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error2.Value());
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest,
       Swap_ThisHasErrorAndOtherHasValue_SwapWithTriviallyDestructibleTypeAndThisHasValueAndOtherHasError) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(td_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(error_);

    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());

    // Act
    // *this has value and other has error
    rs1.Swap(rs2);

    // Assert
    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);
}

TEST_F(ResultStorageTest,
       Swap_ThisHasValueAndOtherHasError_SwapWithTriviallyDestructibleTypeAndThisHasErrorAndOtherHasValue) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> rs1(error_);
    ResultStorage<TriviallyDestructible, ErrorCode> rs2(td_);

    EXPECT_FALSE(rs1.has_value_);
    EXPECT_EQ(rs1.error_.Value(), error_.Value());
    EXPECT_TRUE(rs2.has_value_);
    EXPECT_EQ(rs2.value_.GetValue(), value_);

    // Act
    // *this has error and other has value
    rs1.Swap(rs2);

    // Assert
    EXPECT_TRUE(rs1.has_value_);
    EXPECT_EQ(rs1.value_.GetValue(), value_);
    EXPECT_FALSE(rs2.has_value_);
    EXPECT_EQ(rs2.error_.Value(), error_.Value());
}

TEST_F(ResultStorageTest, Error_ConstRefWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = result.Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

TEST_F(ResultStorageTest, Error_RValueRefWithNotTriviallyDestructibleType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = std::move(result).Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

TEST_F(ResultStorageTest, Value_ConstRefIfAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);

    // Act & Assert
    EXPECT_EQ(result.Value().GetValue(), tnd_.GetValue());
}

TEST_F(ResultStorageTest, Value_RValueRefIfAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);

    // Act & Assert
    EXPECT_EQ(std::move(result).Value().GetValue(), tnd_.GetValue());
}

TEST_F(ResultStorageTest, Value_ConstRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(result.Value(), testing::KilledBySignal(SIGABRT), ".*__ value\\(\\) called but NOT a value!.*");
}

TEST_F(ResultStorageTest, Value_RValueRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(error_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(std::move(result).Value(), testing::KilledBySignal(SIGABRT),
                ".*__ value\\(\\) called but NOT a value!.*");
}

TEST_F(ResultStorageTest, Error_ConstRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(result.Error(), testing::KilledBySignal(SIGABRT), ".*__ error\\(\\) called but NOT an error!.*");
}

TEST_F(ResultStorageTest, Error_RValueRefElseAndNotTrivialDtorType) {
    // Arrange
    ResultStorage<NotTriviallyDestructible, ErrorCode> result(tnd_);
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT(std::move(result).Error(), testing::KilledBySignal(SIGABRT),
                ".*__ error\\(\\) called but NOT an error!.*");
}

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
TEST_F(ResultStorageTest, Error_ConstRefWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = result.Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

TEST_F(ResultStorageTest, Error_RValueRefWithTriviallyDestructibleType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act
    auto error = std::move(result).Error();

    // Assert
    EXPECT_EQ(error.Value(), error_.Value());
}

TEST_F(ResultStorageTest, Value_ConstRefIfAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EQ(result.Value().GetValue(), td_.GetValue());
}

TEST_F(ResultStorageTest, Value_RValueRefIfAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EQ(std::move(result).Value().GetValue(), td_.GetValue());
}

TEST_F(ResultStorageTest, Value_ConstRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act & Assert
    EXPECT_EXIT(result.Value(), testing::KilledBySignal(SIGABRT), ".*__ value\\(\\) called but NOT a value!.*");
}

TEST_F(ResultStorageTest, Value_RValueRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(error_);

    // Act & Assert
    EXPECT_EXIT(std::move(result).Value(), testing::KilledBySignal(SIGABRT),
                ".*__ value\\(\\) called but NOT a value!.*");
}

TEST_F(ResultStorageTest, Error_ConstRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EXIT(result.Error(), testing::KilledBySignal(SIGABRT), ".*__ error\\(\\) called but NOT an error!.*");
}

TEST_F(ResultStorageTest, Error_RValueRefElseAndTrivialDtorType) {
    // Arrange
    ResultStorage<TriviallyDestructible, ErrorCode> result(td_);

    // Act & Assert
    EXPECT_EXIT(std::move(result).Error(), testing::KilledBySignal(SIGABRT),
                ".*__ error\\(\\) called but NOT an error!.*");
}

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

TEST_F(ResultStorageTest, MoveConstructor_OtherHasNoValue) {
    ResultStorage<int, ErrorCode> rs1(42);

    // Move construct a new ResultStorage object from the first one
    ResultStorage<int, ErrorCode> rs2(std::move(rs1));

    // Verify that rs1 is in a "moved-from" state with has_value_ set to false
    EXPECT_FALSE(rs1.HasValue());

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

class TrackedValueType {
   public:
    TrackedValueType() {
        num_instances_ += 1;
        db_ << "Constructing TrackedValueType at address " << this << "\n";
    }

    explicit TrackedValueType(const int& v) : value_(v) {
        num_instances_ += 1;
        db_ << "Constructing TrackedValueType at address " << this << "\n";
    }

    TrackedValueType(const TrackedValueType& other) : value_(other.value_) {
        num_instances_ += 1;
        db_ << "Copy constructing TrackedValueType at address " << this << "\n";
    }

    TrackedValueType(TrackedValueType&& other) noexcept : value_(std::move(other.value_)) {
        num_instances_ += 1;
        db_ << "Move constructing TrackedValueType at address " << this << "\n";
    }

    ~TrackedValueType() {
        num_instances_ -= 1;
        db_ << "Destructing TrackedValueType at address " << this << "\n";
    }

    const int& GetValue() const {
        return value_;
    }

    static int GetNumInstances() {
        return num_instances_;
    }

   private:
    static int num_instances_;
    int value_;
    DebugStream db_;
};

int TrackedValueType::num_instances_ = 0;

// Test that the move constructor of ResultStorage correctly moves the value from obj1 to obj2,
// destructs the moved object's value, and does not result in any memory leaks. We use a TrackedValueType
// to ensure that the object's value is constructed and destructed at the expected times.
//
// Expected console output:
//
// - "Constructing TrackedValueType at address [memory_address1]"
// - "Move constructing TrackedValueType at address [memory_address2]"
// - "Destructing TrackedValueType at address [memory_address1]"
// - "Move constructing TrackedValueType at address [memory_address3]"
// - "Destructing TrackedValueType at address [memory_address2]"
// - "Destructing TrackedValueType at address [memory_address3]"
// - MoveConstructor_ValueDestructedNoMemoryLeak Test End
TEST_F(ResultStorageTest, MoveConstructor_ValueDestructedNoMemoryLeak) {
    // Arrange
    int initial_num_instances = TrackedValueType::GetNumInstances();

    {
        // Construct TrackedValueType and move it to obj1
        ResultStorage<TrackedValueType, ErrorCode> obj1(TrackedValueType(42));

        // The number of TrackedValueType instances will increase by 1
        EXPECT_EQ(TrackedValueType::GetNumInstances(), initial_num_instances + 1);

        {
            // Act
            // Move obj1 to obj2
            // obj2 has TrackedValueType instance and obj1 will no longer has TrackedValueType instance
            ResultStorage<TrackedValueType, ErrorCode> obj2(std::move(obj1));

            // Assert
            // Check that obj1's value has been destructed and it has no value
            EXPECT_FALSE(obj1.HasValue());

            // Check that obj2 has the correct value
            EXPECT_TRUE(obj2.HasValue());
            EXPECT_EQ(obj2.Value().GetValue(), 42);

            // Check that there are no memory leaks
            // obj2 will have TrackedValueType
            EXPECT_EQ(TrackedValueType::GetNumInstances(), initial_num_instances + 1);
        }

        // obj2 is destructed and hence ~TrackedValueType()
        EXPECT_EQ(TrackedValueType::GetNumInstances(), initial_num_instances);
    }

    // no further dtor's are called
    EXPECT_EQ(TrackedValueType::GetNumInstances(), initial_num_instances);

    db_ << "MoveConstructor_ValueDestructedNoMemoryLeak Test End\n";
}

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
