//! @copyright 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.


#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagEventStatus.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;

using bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ERbDiagEventStatus_UT
///    :id: ERbDiagEventStatus_UT
///    :status: accepted
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      * ERbDiagEventStatus operator&(ERbDiagEventStatus X, ERbDiagEventStatus Y)
///         * Input:X, Y[ERbDiagEventStatus, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_and
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_and
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_and
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator|(ERbDiagEventStatus X, ERbDiagEventStatus Y)
///         * Input:X, Y[ERbDiagEventStatus, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_or
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_or
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_or
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator^(ERbDiagEventStatus X, ERbDiagEventStatus Y)
///         * Input:X, Y[ERbDiagEventStatus, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_xor
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_xor
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_xor
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator~(ERbDiagEventStatus X)
///         * Input:X[ERbDiagEventStatus]
///            * 0x01: ERbDiagEventStatus_operator_not
///            * 0x02: ERbDiagEventStatus_operator_not
///            * 0x40: ERbDiagEventStatus_operator_not
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator&=(ERbDiagEventStatus& X, ERbDiagEventStatus Y)
///         * Input:X, Y[ERbDiagEventStatus&, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_and_assign
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_and_assign
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_and_assign
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator|=(ERbDiagEventStatus&, ERbDiagEventStatus)
///         * Input:X, Y[ERbDiagEventStatus&, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_or_assign
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_or_assign
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_or_assign
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ERbDiagEventStatus operator^=(ERbDiagEventStatus&, ERbDiagEventStatus)
///         * Input:X, Y[ERbDiagEventStatus&, ERbDiagEventStatus]
///            * [0x01]
///               * 0x01: ERbDiagEventStatus_operator_xor_assign
///            * [0x02]
///               * 0x02: ERbDiagEventStatus_operator_xor_assign
///            * [0x40]
///               * 0x40: ERbDiagEventStatus_operator_xor_assign
///
///         *Test techniques rationale*:
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * interfaces testing method is not applicable as there are no dedicated methods.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

class ERbDiagEventStatus_UT
   : public Test
{
public:
   virtual ~ERbDiagEventStatus_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// Verify that the bitwise and operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_and )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestFailed ), 0x01U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle & ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x02U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x40U );

   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 0U ) & static_cast<ERbDiagEventStatus>( 0U ) ), 0x00U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 3U ) & static_cast<ERbDiagEventStatus>( 3U ) ), 0x03U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 64U ) & static_cast<ERbDiagEventStatus>( 64U ) ), 0x40U );
}

/// Verify that the bitwise or operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_or )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x03U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x41U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x42U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailed ), 0x01U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle | ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x02U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x40U );

   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 0U ) & static_cast<ERbDiagEventStatus>( 0U ) ), 0x00U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 3U ) & static_cast<ERbDiagEventStatus>( 3U ) ), 0x03U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 64U ) & static_cast<ERbDiagEventStatus>( 64U ) ), 0x40U );
}

/// Verify that the bitwise xor operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_xor )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x03U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x41U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x42U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestFailed ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle ^ ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );

   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 0U ) ^ static_cast<ERbDiagEventStatus>( 0U ) ), 0x00U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 3U ) ^ static_cast<ERbDiagEventStatus>( 3U ) ), 0x00U );
   ASSERT_EQ( static_cast<int>( static_cast<ERbDiagEventStatus>( 64U ) ^ static_cast<ERbDiagEventStatus>( 64U ) ), 0x00U );
}

/// Verify that the bitwise not operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_not )
{
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestFailed ), 0xFEU );
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0xFDU );
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0xBFU );
}

/// Verify that the bitwise and equal operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_and_assign )
{
   ERbDiagEventStatus result;

   result  = ERbDiagEventStatus::kTestFailed;
   result &= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result  = ERbDiagEventStatus::kTestFailed;
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result  = ERbDiagEventStatus::kTestFailed;
   result &= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x01U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result &= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x02U );

   result  = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x40U );
}

/// Verify that the bitwise or equal operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_or_assign )
{
   ERbDiagEventStatus result;

   result  = ERbDiagEventStatus::kTestFailed;
   result |= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x03U );

   result  = ERbDiagEventStatus::kTestFailed;
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x41U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x42U );

   result  = ERbDiagEventStatus::kTestFailed;
   result |= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x01U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result |= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x02U );

   result  = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x40U );
}

/// Verify that the bitwise xor equal operation result is correct
///
/// Test Methods:
/// test_equi_class
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_xor_assign )
{
   ERbDiagEventStatus result;

   result  = ERbDiagEventStatus::kTestFailed;
   result ^= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x03U );

   result  = ERbDiagEventStatus::kTestFailed;
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x41U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x42U );

   result  = ERbDiagEventStatus::kTestFailed;
   result ^= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result  = ERbDiagEventStatus::kTestFailedThisOperationCycle;
   result ^= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result  = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );
}
