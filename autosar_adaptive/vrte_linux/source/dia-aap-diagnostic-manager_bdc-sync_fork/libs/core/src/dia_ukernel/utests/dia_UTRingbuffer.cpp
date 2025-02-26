/**
 * \file
 *
 * \brief      Contains unit tests for class dia_Ringbuffer
 *
 * \details
 *
 * \component
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_Ringbuffer.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

namespace dia {

namespace ukernel {

class dia_Ringbuffer_UT
   : public ::testing::Test
{
public:
   dia_Ringbuffer_UT()
      : ::testing::Test(),
        m_testObject( 5U, 0xeeU )                // 5 elements, init value = 0xEE
   {
   }

   void SetUp() override
   {
      m_testObject.reset();
   }

   void TearDown() override
   {
   }

   dia_Ringbuffer<uint8_t> m_testObject;
};


///<dt>Description</dt><dd>Reset the ring buffer.</dd>
///<dt>Expected result</dt><dd>Check if the elements of ringbuffer will be initialized with init value after reset.</dd>
TEST_F( dia_Ringbuffer_UT, test_reset )
{
   uint8_t value { 0U };

   EXPECT_FALSE( m_testObject.popRange( 0U, 0U ) );

   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );

   EXPECT_TRUE( m_testObject.getFirst( value ) );
   EXPECT_EQ( 1U, value );

   m_testObject.reset();
   EXPECT_FALSE( m_testObject.getFirst( value ) );
}

///<dt>Description</dt><dd>getFirst.</dd>
///<dt>Expected result</dt><dd>Check if the oldest element is returned correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_getFirst )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   uint8_t value { 0U };

   EXPECT_TRUE( m_testObject.getFirst( value ) );
   EXPECT_EQ( 1U, value );
   EXPECT_TRUE( m_testObject.getFirst( value ) );
   EXPECT_EQ( 1U, value );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   EXPECT_TRUE( m_testObject.getFirst( value ) );
   EXPECT_EQ( 2U, value );
   m_testObject.add( 7U );
   EXPECT_TRUE( m_testObject.getFirst( value ) );
   EXPECT_EQ( 3U, value );
}

///<dt>Description</dt><dd>popFirst.</dd>
///<dt>Expected result</dt><dd>Check that popFirst works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popFirst )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   uint8_t value { 0U };

   EXPECT_TRUE( m_testObject.popFirst( value ) );
   EXPECT_EQ( 1U, value );
   EXPECT_TRUE( m_testObject.popFirst( value ) );
   EXPECT_EQ( 2U, value );
   EXPECT_FALSE( m_testObject.popFirst( value ) );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   EXPECT_TRUE( m_testObject.popFirst( value ) );
   EXPECT_EQ( 3U, value );
   EXPECT_TRUE( m_testObject.popFirst( value ) );
   EXPECT_EQ( 4U, value );
   EXPECT_FALSE( m_testObject.popFirst( value ) );
}

///<dt>Description</dt><dd>popLast.</dd>
///<dt>Expected result</dt><dd>Check that popLast works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popLast )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   uint8_t value { 0U };

   EXPECT_TRUE( m_testObject.popLast( value ) );
   EXPECT_EQ( 2U, value );
   EXPECT_TRUE( m_testObject.popLast( value ) );
   EXPECT_EQ( 1U, value );
   EXPECT_FALSE( m_testObject.popLast( value ) );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   EXPECT_TRUE( m_testObject.popLast( value ) );
   EXPECT_EQ( 4U, value );
   EXPECT_TRUE( m_testObject.popLast( value ) );
   EXPECT_EQ( 3U, value );
   EXPECT_FALSE( m_testObject.popLast( value ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeOneElemFirstPos )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   EXPECT_TRUE( m_testObject.popRange( 0U, 0U ) );
   EXPECT_EQ( 1U, m_testObject.getNbofElems() );
   EXPECT_EQ( 2U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 1U ) );
}


///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeOneElemLastPos )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 1U ) );
   EXPECT_EQ( 1U, m_testObject.getNbofElems() );
   EXPECT_EQ( 1U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 1U ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeOneElemMiddlePos )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 1U ) );
   EXPECT_EQ( 2U, m_testObject.getNbofElems() );
   EXPECT_EQ( 1U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 3U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 2U ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeOneElemMiddlePosAfterOverflow )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   m_testObject.add( 7U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 1U ) );
   EXPECT_EQ( 4U, m_testObject.getNbofElems() );
   EXPECT_EQ( 3U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 5U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 6U, m_testObject.getElem( 2U ) );
   EXPECT_EQ( 7U, m_testObject.getElem( 3U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 4U ) );
}


///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeSeveralElemsAtStart )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   EXPECT_TRUE( m_testObject.popRange( 0U, 3U ) );
   EXPECT_EQ( 1U, m_testObject.getNbofElems() );
   EXPECT_EQ( 6U, m_testObject.getElem( 0 ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 1U ) );

   m_testObject.add( 7U );
   m_testObject.add( 8U );
   m_testObject.add( 9U );
   m_testObject.add( 10U );
   EXPECT_TRUE( m_testObject.popRange( 0U, 4U ) );
   EXPECT_EQ( 0U, m_testObject.getNbofElems() );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 0U ) );

   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   EXPECT_TRUE( m_testObject.popRange( 0U, 30U ) );
   EXPECT_EQ( 0U, m_testObject.getNbofElems() );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 0U ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeSeveralElemsAtEnd )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 4U ) );
   EXPECT_EQ( 1U, m_testObject.getNbofElems() );
   EXPECT_EQ( 2U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 1U ) );

   m_testObject.add( 7U );
   m_testObject.add( 8U );
   m_testObject.add( 9U );
   m_testObject.add( 10U );
   EXPECT_TRUE( m_testObject.popRange( 2U, 40U ) );
   EXPECT_EQ( 2U, m_testObject.getNbofElems() );
   EXPECT_EQ( 2U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 7U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 2U ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeSeveralElemsInMiddle )
{
   m_testObject.add( 1U );
   m_testObject.add( 2U );
   m_testObject.add( 3U );
   m_testObject.add( 4U );
   m_testObject.add( 5U );
   m_testObject.add( 6U );
   m_testObject.add( 7U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 3U ) );
   EXPECT_EQ( 2U, m_testObject.getNbofElems() );
   EXPECT_EQ( 3U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 7U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 2U ) );

   m_testObject.add( 8U );
   m_testObject.add( 9U );
   m_testObject.add( 10U );
   EXPECT_TRUE( m_testObject.popRange( 1U, 2U ) );
   EXPECT_EQ( 3U, m_testObject.getNbofElems() );
   EXPECT_EQ( 3U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 9U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 10U, m_testObject.getElem( 2U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 3U ) );

   m_testObject.add( 1U );
   m_testObject.add( 2U );
   EXPECT_TRUE( m_testObject.popRange( 3U, 3U ) );
   EXPECT_EQ( 4U, m_testObject.getNbofElems() );
   EXPECT_EQ( 3U, m_testObject.getElem( 0U ) );
   EXPECT_EQ( 9U, m_testObject.getElem( 1U ) );
   EXPECT_EQ( 10U, m_testObject.getElem( 2U ) );
   EXPECT_EQ( 2U, m_testObject.getElem( 3U ) );
   EXPECT_EQ( 0xEEU, m_testObject.getElem( 4U ) );
}

///<dt>Description</dt><dd>popRange.</dd>
///<dt>Expected result</dt><dd>Check that popRange works correctly.</dd>
TEST_F( dia_Ringbuffer_UT, test_popRangeSeveralElemsInMiddleInLargeRingbuffer )
{
   dia_Ringbuffer<uint8_t> testObject( 70, 0xEE );

   for( uint8_t index = 0U; index < 100; ++index )
   {
      testObject.add( index );
   }

   EXPECT_TRUE( testObject.popRange( 10U, 29U ) );
   EXPECT_EQ( 50U, testObject.getNbofElems() );

   for( uint16_t index = 0U; index < 10; ++index )
   {
      EXPECT_EQ( index + 30, testObject.getElem( index ) );
   }

   for( uint16_t index = 10U; index < 50; ++index )
   {
      EXPECT_EQ( index + 50, testObject.getElem( index ) );
   }

   EXPECT_EQ( 0xEEU, testObject.getElem( 50U ) );

   for( uint8_t index = 100U; index < 120; ++index )
   {
      testObject.add( index );
   }

   EXPECT_TRUE( testObject.popRange( 50U, 59U ) );
   EXPECT_EQ( 60U, testObject.getNbofElems() );

   for( uint16_t index = 0U; index < 10; ++index )
   {
      EXPECT_EQ( index + 30, testObject.getElem( index ) );
   }

   for( uint16_t index = 10U; index < 50; ++index )
   {
      EXPECT_EQ( index + 50, testObject.getElem( index ) );
   }

   for( uint16_t index = 50U; index < 60; ++index )
   {
      EXPECT_EQ( index + 60, testObject.getElem( index ) );
   }

   EXPECT_EQ( 0xEEU, testObject.getElem( 60U ) );
}

} // namespace ukernel

} // namespace dia
