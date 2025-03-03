/*!
 * \file
 *
 * \brief      unit test for DoIP_Buffer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <DoIP_Buffer.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers

namespace dia {

namespace doip {

class Buffer_UT
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyIntoBuffer )
{
   DoIpBuffer buffer;

   buffer.init( 5U );

   EXPECT_EQ( 5U, buffer.getMaxSize() );

   const uint8_t* buffer_p = buffer.get();

   uint8_t  data[] { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU };
   uint32_t len { 5U };

   EXPECT_EQ( DIA_SUCCESS, buffer.copyIntoBuffer( data, len, 0U ) );

   EXPECT_EQ( 0xAAU, buffer_p[0U] );
   EXPECT_EQ( 0xBBU, buffer_p[1U] );
   EXPECT_EQ( 0xCCU, buffer_p[2U] );
   EXPECT_EQ( 0xDDU, buffer_p[3U] );
   EXPECT_EQ( 0xEEU, buffer_p[4U] );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyIntoBuffer_failed_1 )
{
   DoIpBuffer buffer;

   buffer.init( 4U );

   ASSERT_EQ( 4U, buffer.getMaxSize() );

   uint8_t  data[] { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU };
   uint32_t len { 5U };

   EXPECT_EQ( DIA_FAILED, buffer.copyIntoBuffer( data, len, 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyIntoBuffer_failed_2 )
{
   DoIpBuffer buffer;

   buffer.init( 5U );

   ASSERT_EQ( 5U, buffer.getMaxSize() );

   uint8_t  data[] { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU };
   uint32_t len { 5U };
   uint32_t startIndex { 1U };

   EXPECT_EQ( DIA_FAILED, buffer.copyIntoBuffer( data, len, startIndex ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyIntoBuffer_failed_f_data_p_is_nullptr )
{
   DoIpBuffer buffer;

   buffer.init( 5U );

   ASSERT_EQ( 5U, buffer.getMaxSize() );

   uint32_t len { 5U };
   uint32_t startIndex { 1U };

   EXPECT_EQ( DIA_FAILED, buffer.copyIntoBuffer( nullptr, len, startIndex ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyIntoBuffer_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   uint8_t  data[] { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU };
   uint32_t len { 5U };
   uint32_t startIndex { 1U };

   EXPECT_EQ( DIA_FAILED, buffer.copyIntoBuffer( data, len, startIndex ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyFromBuffer_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   uint32_t const destinationStartIndex { 0U };
   DoIpBuffer     sourceBuffer;

   sourceBuffer.init( 5U );
   size_t const lenBytesToCopy { 5U };

   EXPECT_EQ( DIA_FAILED, buffer.copyFromBuffer( destinationStartIndex, sourceBuffer, lenBytesToCopy ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyFromBuffer_failed_f_sourceBuffer_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   buffer.init( 5U );

   uint32_t const destinationStartIndex { 0U };
   DoIpBuffer     sourceBuffer;
   size_t const   lenBytesToCopy { 5U };

   EXPECT_EQ( DIA_FAILED, buffer.copyFromBuffer( destinationStartIndex, sourceBuffer, lenBytesToCopy ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyFromBuffer_failed_buffer_too_small_but_usable )
{
   DoIpBuffer buffer;

   buffer.init( 4U );

   DoIpBuffer sourceBuffer;

   sourceBuffer.init( 5U );
   sourceBuffer.set( 0U, 0x0AU );
   sourceBuffer.set( 1U, 0x0BU );
   sourceBuffer.set( 2U, 0x0CU );
   sourceBuffer.set( 3U, 0x0DU );
   sourceBuffer.set( 4U, 0x0EU );

   uint32_t const destinationStartIndex { 0U };
   size_t const   lenBytesToCopy { 5U };

   EXPECT_EQ( DIA_FAILED, buffer.copyFromBuffer( destinationStartIndex, sourceBuffer, lenBytesToCopy ) );

   EXPECT_EQ( 0x0AU, buffer.get( 0U ) );
   EXPECT_EQ( 0x0BU, buffer.get( 1U ) );
   EXPECT_EQ( 0x0CU, buffer.get( 2U ) );
   EXPECT_EQ( 0x0DU, buffer.get( 3U ) );
   EXPECT_EQ( 0xFFU, buffer.get( 4U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_copyFromBuffer_failed_buffer_too_small )
{
   DoIpBuffer buffer;

   buffer.init( 4U );

   DoIpBuffer sourceBuffer;

   sourceBuffer.init( 5U );
   sourceBuffer.set( 0U, 0x0AU );
   sourceBuffer.set( 1U, 0x0BU );
   sourceBuffer.set( 2U, 0x0CU );
   sourceBuffer.set( 3U, 0x0DU );
   sourceBuffer.set( 4U, 0x0EU );

   uint32_t const destinationStartIndex { 6U };
   size_t const   lenBytesToCopy { 5U };

   EXPECT_EQ( DIA_FAILED, buffer.copyFromBuffer( destinationStartIndex, sourceBuffer, lenBytesToCopy ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_set_u8_failed_index_too_high )
{
   DoIpBuffer buffer;

   buffer.init( 1U );

   uint8_t const value { 0xAAU };

   buffer.set( 1U, value );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_set_u8_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   uint8_t const value { 0xAAU };

   buffer.set( 0U, value );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_getU16_failed_index_too_high )
{
   DoIpBuffer buffer;

   buffer.init( 1U );
   buffer.set( 0U, 0x55U );

   EXPECT_EQ( 0xFFFFU, buffer.getU16( 1U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_getU16_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   EXPECT_EQ( 0xFFFFU, buffer.getU16( 1U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_setU16_failed_index_too_high )
{
   DoIpBuffer buffer;

   buffer.init( 1U );
   buffer.setU16( 0U, 0x55AAU );
   EXPECT_EQ( 0xFFFFU, buffer.getU16( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_setU16_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   buffer.setU16( 0U, 0x55AAU );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_getU32_failed_index_too_high )
{
   DoIpBuffer buffer;

   buffer.init( 3U );
   EXPECT_EQ( 0xFFFFFFFFU, buffer.getU32( 0U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_getU32_failed_m_buffer_p_is_nullptr )
{
   DoIpBuffer buffer;

   buffer.setU32( 0U, 0xAABBCCDDU );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( Buffer_UT, test_getU16FromIndex_failed_index_too_high )
{
   DoIpBuffer buffer;

   buffer.init( 4U );
   buffer.setU32( 0U, 0xAABBCCDDU );

   EXPECT_EQ( 0xBBAAU, buffer.getU16FromIndex( 0U ) );
   EXPECT_EQ( 0xFFFFU, buffer.getU16FromIndex( 3U ) );
}

} // namespace doip

} // namespace dia
