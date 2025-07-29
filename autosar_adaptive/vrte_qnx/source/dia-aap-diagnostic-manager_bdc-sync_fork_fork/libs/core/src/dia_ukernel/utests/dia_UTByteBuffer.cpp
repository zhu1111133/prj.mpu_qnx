/*!
 * \file
 *
 * \brief      UT for ByteBuffer Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_ByteBuffer.h>

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers


namespace dia {

namespace ukernel {

class UTByteBuffer
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ------------------------------------------------------------------------------------------------

void UTByteBuffer::SetUp()
{
}

// ------------------------------------------------------------------------------------------------

void UTByteBuffer::TearDown()
{
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test constructor (uint8_t array parameter) of ByteBuffer class.
///
/// Expected result:
///    object is created correctly.
TEST_F( UTByteBuffer, constructor_array )
{
   uint8_t data[5];

   std::shared_ptr<ByteBuffer> newTestObj_sp { std::make_shared<ByteBuffer>( data, 5 ) };

   EXPECT_NE( nullptr, newTestObj_sp );
   EXPECT_FALSE( newTestObj_sp->empty() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test constructor (shared_ptr of std::vector<uint8_t> parameter) of ByteBuffer class.
///
/// Expected result:
///    object is created correctly.
TEST_F( UTByteBuffer, constructor_sharedPtrToVector )
{
   auto data_sp { std::make_shared<std::vector<uint8_t>>() };

   std::shared_ptr<ByteBuffer> newTestObj_sp { std::make_shared<ByteBuffer>( data_sp ) };

   EXPECT_NE( nullptr, newTestObj_sp );
   EXPECT_TRUE( newTestObj_sp->empty() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test assignment operator of ByteBuffer class.
///
/// Expected result:
///    data is correct copied.
TEST_F( UTByteBuffer, assignment )
{
   ByteBuffer newTestObj;
   ByteBuffer newTestObj2( newTestObj );

   newTestObj = newTestObj2;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test move operator of ByteBuffer class.
///
/// Expected result:
///    data is correct moved.
TEST_F( UTByteBuffer, move )
{
   uint8_t data[5] = { 0U, 1U, 2U, 3U, 4U };

   ByteBuffer newTestObj { ByteBuffer( data, 5 ) };

   EXPECT_EQ( 5, newTestObj.size() );

   ByteBuffer newTestObj2 = std::move( newTestObj );

   EXPECT_EQ( 0, newTestObj.size() );
   EXPECT_EQ( 5U, newTestObj2.size() );
   EXPECT_EQ( 0U, newTestObj2.at( 0 ) );
   EXPECT_EQ( 1U, newTestObj2.at( 1 ) );
   EXPECT_EQ( 2U, newTestObj2.at( 2 ) );
   EXPECT_EQ( 3U, newTestObj2.at( 3 ) );
   EXPECT_EQ( 4U, newTestObj2.at( 4 ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test move operator of ByteBuffer class.
///
/// Expected result:
///    data is correct moved.
TEST_F( UTByteBuffer, dataNullptr )
{
   std::shared_ptr<std::vector<uint8_t>> data_sp { nullptr };

   ByteBuffer newTestObj { ByteBuffer( data_sp ) };

   EXPECT_EQ( 0U, newTestObj.size() );
   EXPECT_EQ( 0U, newTestObj.at( 0 ) );
   EXPECT_EQ( 0U, newTestObj.at( 2 ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test constructor (shared_ptr of std::vector<uint8_t> parameter) of ByteBuffer class.
///
/// Expected result:
///    object is created correctly.
TEST_F( UTByteBuffer, assignData )
{
   std::shared_ptr<std::vector<uint8_t>> data_sp { nullptr };
   auto                                  data_sp1 { std::make_shared<std::vector<uint8_t>>( std::initializer_list<uint8_t>{ 1U, 2U, 3U } ) };
   auto                                  data_sp2 { std::make_shared<std::vector<uint8_t>>( std::initializer_list<uint8_t>{ 5U, 6U, 7U, 8U } ) };

   std::shared_ptr<ByteBuffer> newTestObj_sp { std::make_shared<ByteBuffer>( data_sp1 ) };

   EXPECT_NE( nullptr, newTestObj_sp );
   EXPECT_EQ( 3U, newTestObj_sp->size() );
   EXPECT_EQ( 1U, newTestObj_sp->at( 0 ) );
   EXPECT_EQ( 2U, newTestObj_sp->at( 1 ) );
   EXPECT_EQ( 3U, newTestObj_sp->at( 2 ) );

   // try adding nullptr
   EXPECT_EQ( DIA_FAILED, newTestObj_sp->assignData( data_sp ) );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_sp->assignData( data_sp2 ) );
   EXPECT_EQ( 4U, newTestObj_sp->size() );
   EXPECT_EQ( 5U, newTestObj_sp->at( 0 ) );
   EXPECT_EQ( 6U, newTestObj_sp->at( 1 ) );
   EXPECT_EQ( 7U, newTestObj_sp->at( 2 ) );
   EXPECT_EQ( 8U, newTestObj_sp->at( 3 ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of  ByteBuffer& ByteBuffer::operator =( const ByteBuffer& f_buffer ) for the case that source and destination are the same object
TEST_F( UTByteBuffer, assignmentSameObject )
{
   uint8_t data[5] = { 0U, 1U, 2U, 3U, 4U };

   ByteBuffer newTestObj( data, 5 );

   EXPECT_EQ( 5U, newTestObj.size() );
   EXPECT_EQ( 0U, newTestObj.at( 0U ) );
   EXPECT_EQ( 1U, newTestObj.at( 1U ) );
   EXPECT_EQ( 2U, newTestObj.at( 2U ) );
   EXPECT_EQ( 3U, newTestObj.at( 3U ) );
   EXPECT_EQ( 4U, newTestObj.at( 4U ) );

   newTestObj = newTestObj;

   EXPECT_EQ( 5U, newTestObj.size() );
   EXPECT_EQ( 0U, newTestObj.at( 0U ) );
   EXPECT_EQ( 1U, newTestObj.at( 1U ) );
   EXPECT_EQ( 2U, newTestObj.at( 2U ) );
   EXPECT_EQ( 3U, newTestObj.at( 3U ) );
   EXPECT_EQ( 4U, newTestObj.at( 4U ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of  ByteBuffer& ByteBuffer::operator =( const ByteBuffer& f_buffer ) for the case that f_buffer.m_data_sp is a nullptr
TEST_F( UTByteBuffer, assignmentNullptr )
{
   ByteBuffer testObject1;

   ASSERT_EQ( 0U, testObject1.size() );

   ByteBuffer testObject2;

   ASSERT_EQ( 0U, testObject2.size() );

   testObject2 = testObject1;
   ASSERT_EQ( 0U, testObject2.size() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of  ByteBuffer& ByteBuffer::operator =( const ByteBuffer& f_buffer ) for the case that f_buffer.m_data_sp is no nullptr
TEST_F( UTByteBuffer, assignmentNotNullptr )
{
   uint8_t data[5] = { 0U, 1U, 2U, 3U, 4U };

   ByteBuffer testObject1( data, 5 );

   ASSERT_EQ( 5U, testObject1.size() );
   ASSERT_EQ( 0U, testObject1.at( 0U ) );
   ASSERT_EQ( 1U, testObject1.at( 1U ) );
   ASSERT_EQ( 2U, testObject1.at( 2U ) );
   ASSERT_EQ( 3U, testObject1.at( 3U ) );
   ASSERT_EQ( 4U, testObject1.at( 4U ) );

   ByteBuffer testObject2;

   ASSERT_EQ( 0U, testObject2.size() );

   testObject2 = testObject1;

   ASSERT_EQ( 5U, testObject2.size() );
   ASSERT_EQ( 0U, testObject2.at( 0U ) );
   ASSERT_EQ( 1U, testObject2.at( 1U ) );
   ASSERT_EQ( 2U, testObject2.at( 2U ) );
   ASSERT_EQ( 3U, testObject2.at( 3U ) );
   ASSERT_EQ( 4U, testObject2.at( 4U ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of ByteBuffer::ByteBuffer( const std::string& f_string, bool f_addNullTerminator )
TEST_F( UTByteBuffer, constructor_string )
{
   std::string testString { "testString" };

   ByteBuffer newTestObj( testString );

   EXPECT_EQ( 10U, newTestObj.size() );
   EXPECT_EQ( 116U, newTestObj.at( 0U ) );
   EXPECT_EQ( 101U, newTestObj.at( 1U ) );
   EXPECT_EQ( 115U, newTestObj.at( 2U ) );
   EXPECT_EQ( 116U, newTestObj.at( 3U ) );
   EXPECT_EQ( 83U, newTestObj.at( 4U ) );
   EXPECT_EQ( 116U, newTestObj.at( 5U ) );
   EXPECT_EQ( 114U, newTestObj.at( 6U ) );
   EXPECT_EQ( 105U, newTestObj.at( 7U ) );
   EXPECT_EQ( 110U, newTestObj.at( 8U ) );
   EXPECT_EQ( 103U, newTestObj.at( 9U ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of ByteBuffer::ByteBuffer( const std::string& f_string, bool f_addNullTerminator ) when f_addNullTerminator is true
TEST_F( UTByteBuffer, constructor_string_addNullTerminator )
{
   std::string testString { "testString" };

   ByteBuffer newTestObj( testString, true );

   EXPECT_EQ( 11U, newTestObj.size() );
   EXPECT_EQ( 116U, newTestObj.at( 0U ) );
   EXPECT_EQ( 101U, newTestObj.at( 1U ) );
   EXPECT_EQ( 115U, newTestObj.at( 2U ) );
   EXPECT_EQ( 116U, newTestObj.at( 3U ) );
   EXPECT_EQ( 83U, newTestObj.at( 4U ) );
   EXPECT_EQ( 116U, newTestObj.at( 5U ) );
   EXPECT_EQ( 114U, newTestObj.at( 6U ) );
   EXPECT_EQ( 105U, newTestObj.at( 7U ) );
   EXPECT_EQ( 110U, newTestObj.at( 8U ) );
   EXPECT_EQ( 103U, newTestObj.at( 9U ) );
   EXPECT_EQ( 0U, newTestObj.at( 10U ) );
}

} // namespace ukernel

} // namespace dia
