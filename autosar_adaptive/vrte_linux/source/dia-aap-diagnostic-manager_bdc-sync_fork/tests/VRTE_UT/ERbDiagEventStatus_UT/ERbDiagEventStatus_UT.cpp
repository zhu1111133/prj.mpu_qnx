/**
 * \file       ERbDiagEventStatus_UT.cpp
 *
 * \brief      Contains unit tests for class bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus
 *
 * \details    Component Testing for bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagEventStatus Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */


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

/// Test the functionality of operator &
/// Verify that the bitwise and operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_and )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed & ERbDiagEventStatus::kTestFailed ), 0x01U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle & ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x02U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle & ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x40U );
}

/// Test the functionality of operator |
/// Verify that the bitwise or operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_or )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x03U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x41U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x42U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed | ERbDiagEventStatus::kTestFailed ), 0x01U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle | ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x02U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle | ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x40U );
}

/// Test the functionality of operator ^
/// Verify that the bitwise xor operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_xor )
{
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x03U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x41U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x42U );

   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailed ^ ERbDiagEventStatus::kTestFailed ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestFailedThisOperationCycle ^ ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0x00U );
   ASSERT_EQ( static_cast<int>( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ^ ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0x00U );
}

/// Test the functionality of operator ~
/// Verify that the bitwise not operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_not )
{
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestFailed ), 0xFEU );
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestFailedThisOperationCycle ), 0xFDU );
   ASSERT_EQ( static_cast<int>( ~ERbDiagEventStatus::kTestNotCompletedThisOperationCycle ), 0xBFU );
}

/// Test the functionality of operator &=
/// Verify that the bitwise and operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_and_assign )
{
   ERbDiagEventStatus result;
   result = ERbDiagEventStatus::kTestFailed; 
   result &= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result = ERbDiagEventStatus::kTestFailed; 
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result = ERbDiagEventStatus::kTestFailed; 
   result &= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x01U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result &= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x02U );

   result = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle; 
   result &= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x40U );
}

/// Test the functionality of operator |=
/// Verify that the bitwise or operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_or_assign )
{
   ERbDiagEventStatus result;
   result = ERbDiagEventStatus::kTestFailed; 
   result |= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x03U );

   result = ERbDiagEventStatus::kTestFailed; 
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x41U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x42U );

   result = ERbDiagEventStatus::kTestFailed; 
   result |= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x01U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result |= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x02U );

   result = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle; 
   result |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x40U );
}

/// Test the functionality of operator ^=
/// Verify that the bitwise xor operation result is correct
TEST_F( ERbDiagEventStatus_UT, ERbDiagEventStatus_operator_xor_assign )
{
   ERbDiagEventStatus result;
   result = ERbDiagEventStatus::kTestFailed; 
   result ^= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x03U );

   result = ERbDiagEventStatus::kTestFailed; 
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x41U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x42U );

   result = ERbDiagEventStatus::kTestFailed; 
   result ^= ERbDiagEventStatus::kTestFailed;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result = ERbDiagEventStatus::kTestFailedThisOperationCycle; 
   result ^= ERbDiagEventStatus::kTestFailedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );

   result = ERbDiagEventStatus::kTestNotCompletedThisOperationCycle; 
   result ^= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;
   ASSERT_EQ( static_cast<int>( result ), 0x00U );
}
