/**
 * \file       SerializerUtil_UT.cpp
 *
 * \brief      Contains unit tests for class SerializerUtil
 *
 * \details
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2020-2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ara/diag/internal/typed_interface/typed_interface_serializer_util.h"

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

using namespace ara::diag::internal::typed_interface;

class SerializerUtil_UT
   : public Test
{
public:
   virtual ~SerializerUtil_UT()
   {
   }

   static bool is_little;
protected:
   virtual void SetUp()
   {
      const int      val { 0x01 };
      const void*    valp = static_cast<const void*>( &val );
      const uint8_t* ptr  = static_cast<const uint8_t*>( valp );

      is_little = ( *ptr == 0x01 );
   }

   virtual void TearDown()
   {
   }
};

bool SerializerUtil_UT::is_little { true };

///<dt>Description</dt><dd>Test serialization and deserialization of uint8_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, uint8_t )
{
   size_t               readbytes = 0;
   uint8_t              value     = 88;
   uint8_t              buffer[sizeof( uint8_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 1, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, buffer[0] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, value );
   ASSERT_EQ( 1, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( uint8_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of int8_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, int8_t )
{
   size_t               readbytes = 0;
   int8_t               value     = -88;
   uint8_t              buffer[sizeof( int8_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 1, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0xA8, buffer[0] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( -88, value );
   ASSERT_EQ( 1, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( int8_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of uint16_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, uint16_t )
{
   size_t               readbytes = 0;
   uint16_t             value     = 88;
   uint8_t              buffer[sizeof( uint16_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 2, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 88, buffer[1] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, value );
   ASSERT_EQ( 2, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( uint16_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of int16_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, int16_t )
{
   size_t               readbytes = 0;
   int16_t              value     = -88;
   uint8_t              buffer[sizeof( int16_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 2, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0xFF, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0xA8, buffer[1] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( -88, value );
   ASSERT_EQ( 2, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( int16_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of uint32_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, uint32_t )
{
   size_t               readbytes = 0;
   uint32_t             value     = 88;
   uint8_t              buffer[sizeof( uint32_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 4, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0, buffer[1] );
   ASSERT_EQ( 0, buffer[2] );
   ASSERT_EQ( 88, buffer[3] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, value );
   ASSERT_EQ( 4, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( uint32_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of int32_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, int32_t )
{
   size_t               readbytes = 0;
   int32_t              value     = -88;
   uint8_t              buffer[sizeof( int32_t )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 4, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0xFF, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0xFF, buffer[1] );
   ASSERT_EQ( 0xFF, buffer[2] );
   ASSERT_EQ( 0xA8, buffer[3] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( -88, value );
   ASSERT_EQ( 4, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( int32_t ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of bool.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, bool )
{
   size_t               readbytes = 0;
   bool                 value     = true;
   uint8_t              buffer[1];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 1, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 1, buffer[0] );
   value = false;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( true, value );
   ASSERT_EQ( 1, readbytes );
   ret = SerializerUtil::serialize( buffer, 0, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of float.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, float )
{
   size_t               readbytes = 0;
   float                value     = 1.1f;
   uint8_t              buffer[sizeof( float )];
   std::vector<uint8_t> request_data {};
   size_t               size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 4, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0x3F, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0x8C, buffer[1] );
   ASSERT_EQ( 0xCC, buffer[2] );
   ASSERT_EQ( 0xCD, buffer[3] );
   value = 0;
   ret   = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 1.1f, value );
   ASSERT_EQ( 4, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( float ) - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of ara::core::Array of int16_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, Array_int16_t )
{
   size_t                       readbytes = 0;
   ara::core::Array<int16_t, 2> value { 88, -88 };
   uint8_t                      buffer[sizeof( int16_t ) * 2];
   std::vector<uint8_t>         request_data {};
   size_t                       size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 4, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 88, buffer[1] );
   ASSERT_EQ( 0xFF, buffer[2] );
   ASSERT_EQ( 0xA8, buffer[3] );
   value[0] = 0;
   value[1] = 0;
   ret      = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, value[0] );
   ASSERT_EQ( -88, value[1] );
   ASSERT_EQ( 4, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( int16_t ) * 2 - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of ara::core::Array of bool.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, Array_bool )
{
   size_t                    readbytes = 0;
   ara::core::Array<bool, 2> value { true, false };
   uint8_t                   buffer[2];
   std::vector<uint8_t>      request_data {};
   size_t                    size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 2, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 1, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0, buffer[1] );
   value[0] = false;
   value[1] = true;
   ret      = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( true, value[0] );
   ASSERT_EQ( false, value[1] );
   ASSERT_EQ( 2, readbytes );
   ret = SerializerUtil::serialize( buffer, 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of ara::core::Vector of int16_t.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, Vector_int16_t )
{
   size_t                     readbytes = 0;
   ara::core::Vector<int16_t> value { 88, -88 };
   uint8_t                    buffer[sizeof( int16_t ) * 2];
   std::vector<uint8_t>       request_data { 0x01 };
   size_t                     size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 4, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 0, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 88, buffer[1] );
   ASSERT_EQ( 0xFF, buffer[2] );
   ASSERT_EQ( 0xA8, buffer[3] );
   value[0] = 0;
   value[1] = 0;
   ret      = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( 88, value[0] );
   ASSERT_EQ( -88, value[1] );
   ASSERT_EQ( 4, readbytes );
   ret = SerializerUtil::serialize( buffer, sizeof( int16_t ) * 2 - 1, &value );
   ASSERT_FALSE( ret );
   ret = SerializerUtil::deserialize( request_data, &value, &readbytes );
   ASSERT_FALSE( ret );
}

///<dt>Description</dt><dd>Test serialization and deserialization of ara::core::Vector of bool.</dd>
///<dt>Expected result</dt><dd>Successfull serialization and deserialization.</dd>
TEST( SerializerUtil_UT, Vector_bool )
{
   size_t                  readbytes = 0;
   ara::core::Vector<bool> value { true, false };
   uint8_t                 buffer[2];
   size_t                  size = SerializerUtil::computeSerializedSize( &value );

   ASSERT_EQ( 2, size );
   bool ret = SerializerUtil::serialize( buffer, sizeof( buffer ), &value );

   ASSERT_TRUE( ret );
   ASSERT_EQ( 1, buffer[0] ); // network byte order / big endian
   ASSERT_EQ( 0, buffer[1] );
   value[0] = false;
   value[1] = true;
   ret      = SerializerUtil::deserialize( buffer, &value, &readbytes );
   ASSERT_TRUE( ret );
   ASSERT_EQ( true, value[0] );
   ASSERT_EQ( false, value[1] );
   ASSERT_EQ( 2, readbytes );
   ret = SerializerUtil::serialize( buffer, 1, &value );
   ASSERT_FALSE( ret );
}
