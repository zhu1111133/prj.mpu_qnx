/**
 * \file
 *
 * \brief      Contains unit tests for class LiFoRingbuffer
 *
 * \details
 *
 * \component
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <LiFoRingbuffer.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

class LiFoRingbuffer_UT
   : public ::testing::Test
{
public:
   LiFoRingbuffer_UT()
      : ::testing::Test(),
      m_testObject( 3U, 0xeeU ) // 3 elements, init value = 0xEE
   {
   }

   void SetUp() override
   {
      m_testObject.reset();
   }

   void TearDown() override
   {
   }

   LiFoRingbuffer<uint8_t> m_testObject;
};

///<dt>Description</dt><dd>Add elements to ring buffer.</dd>
///<dt>Expected result</dt><dd>Check if the elements in ring buffer contained and in the correct order.</dd>
TEST_F( LiFoRingbuffer_UT, test_add_getLast_n )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );

   std::vector<uint8_t> values;

   m_testObject.getLast_n( values, 3U );
   ASSERT_EQ( 3U, values.size() );
   EXPECT_EQ( 3U, values[0U] );
   EXPECT_EQ( 2U, values[1U] );
   EXPECT_EQ( 1U, values[2U] );
}

///<dt>Description</dt><dd>Add more elements to ring buffer as size of ring buffer.</dd>
///<dt>Expected result</dt><dd>Check if the first elements in ring buffer will be overwritten and the requested elements in ring buffer are in the correct order.</dd>
TEST_F( LiFoRingbuffer_UT, test_add_overflow_getLast_n )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );

   std::vector<uint8_t> values;

   m_testObject.getLast_n( values, 3U );
   ASSERT_EQ( 3U, values.size() );
   EXPECT_EQ( 4U, values[0U] );
   EXPECT_EQ( 3U, values[1U] );
   EXPECT_EQ( 2U, values[2U] );
}

///<dt>Description</dt><dd>Reset the ring buffer.</dd>
///<dt>Expected result</dt><dd>Check if the elements of ringbuffer will be initialized with init value after reset.</dd>
TEST_F( LiFoRingbuffer_UT, test_reset )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );

   std::vector<uint8_t> values;

   m_testObject.getLast_n( values, 3U );
   ASSERT_EQ( 3U, values.size() );
   EXPECT_EQ( 3U, values[0U] );
   EXPECT_EQ( 2U, values[1U] );
   EXPECT_EQ( 1U, values[2U] );

   m_testObject.reset();
   m_testObject.getLast_n( values, 3U );
   ASSERT_EQ( 3U, values.size() );
   EXPECT_EQ( 0xeeU, values[0U] );
   EXPECT_EQ( 0xeeU, values[1U] );
   EXPECT_EQ( 0xeeU, values[2U] );
}

///<dt>Description</dt><dd>get_oldest.</dd>
///<dt>Expected result</dt><dd>Check if the oldest element is returned correctly.</dd>
TEST_F(LiFoRingbuffer_UT, test_get_oldest)
{
   m_testObject.add(1U);
   m_testObject.add(2U);
   uint8_t value{ 0 };
   EXPECT_TRUE(m_testObject.get_oldest(value));
   EXPECT_EQ(1U, value);
   EXPECT_TRUE(m_testObject.get_oldest(value));
   EXPECT_EQ(1U, value);
   m_testObject.add(3U);
   m_testObject.add(4U);
   EXPECT_TRUE(m_testObject.get_oldest(value));
   EXPECT_EQ(2U, value);
   m_testObject.add(5U);
   EXPECT_TRUE(m_testObject.get_oldest(value));
   EXPECT_EQ(3U, value);
}

///<dt>Description</dt><dd>pop_oldest.</dd>
///<dt>Expected result</dt><dd>Check that pop_oldest works correctly.</dd>
TEST_F(LiFoRingbuffer_UT, test_pop_oldest)
{
   m_testObject.add(1U);
   m_testObject.add(2U);
   uint8_t value{ 0 };
   EXPECT_TRUE(m_testObject.pop_oldest(value));
   EXPECT_EQ(1U, value);
   EXPECT_TRUE(m_testObject.pop_oldest(value));
   EXPECT_EQ(2U, value);
   EXPECT_FALSE(m_testObject.pop_oldest(value));
   m_testObject.add(3U);
   m_testObject.add(4U);
   EXPECT_TRUE(m_testObject.pop_oldest(value));
   EXPECT_EQ(3U, value);
   EXPECT_TRUE(m_testObject.pop_oldest(value));
   EXPECT_EQ(4U, value);
   EXPECT_FALSE(m_testObject.pop_oldest(value));
}

///<dt>Description</dt><dd>pop_newest.</dd>
///<dt>Expected result</dt><dd>Check that pop_newest works correctly.</dd>
TEST_F(LiFoRingbuffer_UT, test_pop_newest)
{
   m_testObject.add(1U);
   m_testObject.add(2U);
   uint8_t value{ 0 };
   EXPECT_TRUE(m_testObject.pop_newest(value));
   EXPECT_EQ(2U, value);
   EXPECT_TRUE(m_testObject.pop_newest(value));
   EXPECT_EQ(1U, value);
   EXPECT_FALSE(m_testObject.pop_newest(value));
   m_testObject.add(3U);
   m_testObject.add(4U);
   EXPECT_TRUE(m_testObject.pop_newest(value));
   EXPECT_EQ(4U, value);
   EXPECT_TRUE(m_testObject.pop_newest(value));
   EXPECT_EQ(3U, value);
   EXPECT_FALSE(m_testObject.pop_newest(value));
}
