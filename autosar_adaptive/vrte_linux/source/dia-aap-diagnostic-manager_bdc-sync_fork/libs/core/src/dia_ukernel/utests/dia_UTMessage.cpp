/*!
 * \file
 *
 * \brief      UT for Message Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_Message.h>
#include <dia_ByteBuffer.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

class UTMessage
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Message> m_spTestObj { nullptr };
   std::shared_ptr<Message> m_spTestObjNoBuffer { nullptr };
   std::shared_ptr<Message> m_spTestObjNoData { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTMessage::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTMessage::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call process on Event but Functor and EventHandler are nullptr.
///
/// Expected result:
///    Functions return no value.
TEST_F( UTMessage, constr_default )
{
   Message msg;

   EXPECT_EQ( 0, msg.getProtocolUID() );
   EXPECT_EQ( tCookieType( nullptr ), msg.getCookie() );
   EXPECT_EQ( 0, msg.size() );
   EXPECT_EQ( nullptr, msg.getData() );
   EXPECT_EQ( 0, msg.getDataU8( 0 ) );
}

TEST_F( UTMessage, constr_copy )
{
   std::vector<uint8_t> data = { 0x01U, 0x02U, 0x03U };
   Message              msg1( std::make_shared<ByteBuffer>( data ) );

   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );
   Message msg2( msg1 );

   EXPECT_EQ( 3, msg2.size() );
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg2.getProtocolUID() );
   EXPECT_EQ( tCookieType( 25 ), msg2.getCookie() );
   bool flag = false;

   msg2.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );
   ASSERT_NE( nullptr, msg2.getData() );
   EXPECT_EQ( data, *( msg2.getData() ) );
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0 ) );
}

TEST_F( UTMessage, constr_move )
{
   std::vector<uint8_t> data = { 0x01U, 0x02U, 0x03U };
   Message              msg1( std::make_shared<ByteBuffer>( data ) );

   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );
   Message msg2( std::move( msg1 ) );

   EXPECT_EQ( 3, msg2.size() );
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg2.getProtocolUID() );
   EXPECT_EQ( tCookieType( 25 ), msg2.getCookie() );
   bool flag = false;

   msg2.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );
   ASSERT_NE( nullptr, msg2.getData() );
   EXPECT_EQ( data, *( msg2.getData() ) );
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0 ) );

   EXPECT_EQ( 0, msg1.size() );
   EXPECT_EQ( 0, msg1.getProtocolUID() );
   EXPECT_EQ( tCookieType( nullptr ), msg1.getCookie() );
   flag = false;
   EXPECT_NE( DIA_SUCCESS, msg1.getPropertyBool( "flag", flag ) );
   EXPECT_FALSE( flag );
   EXPECT_EQ( nullptr, msg1.getData() );
}

TEST_F( UTMessage, constr_copy_from_shared )
{
   std::vector<uint8_t> data = { 0x01U, 0x02U, 0x03U };
   auto                 msg1 = std::make_shared<Message>( std::make_shared<ByteBuffer>( data ) );

   msg1->setCookie( 25 );
   msg1->setPropertyBool( "flag", true );
   msg1->setProtocol( "UDS" );
   Message msg2( msg1 );

   EXPECT_EQ( 3, msg2.size() );
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg2.getProtocolUID() );
   EXPECT_EQ( tCookieType( 25 ), msg2.getCookie() );
   bool flag = false;

   msg2.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );
   ASSERT_NE( nullptr, msg2.getData() );
   EXPECT_EQ( data, *( msg2.getData() ) );
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0 ) );
}

TEST_F( UTMessage, constr_copy_from_shared_nullptr )
{
   std::shared_ptr<Message> msg1 = nullptr;
   Message                  msg2( msg1 );

   EXPECT_EQ( 0, msg2.size() );
   EXPECT_EQ( 0, msg2.getProtocolUID() );
   EXPECT_EQ( tCookieType( nullptr ), msg2.getCookie() );
   bool flag = false;

   EXPECT_NE( DIA_SUCCESS, msg2.getPropertyBool( "flag", flag ) );
   EXPECT_FALSE( flag );
   EXPECT_EQ( nullptr, msg2.getData() );
}

TEST_F( UTMessage, constr_from_shared_bytebuffer_nullptr )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   EXPECT_EQ( 0, msg.size() );
   EXPECT_EQ( 0, msg.getProtocolUID() );
   EXPECT_EQ( tCookieType( nullptr ), msg.getCookie() );
   bool flag = false;

   EXPECT_NE( DIA_SUCCESS, msg.getPropertyBool( "flag", flag ) );
   EXPECT_FALSE( flag );
   EXPECT_EQ( nullptr, msg.getData() );
}

TEST_F( UTMessage, getPropertyBool_does_not_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   bool flag = false;

   EXPECT_NE( DIA_SUCCESS, msg.getPropertyBool( "flag", flag ) );
   EXPECT_FALSE( flag );
}

TEST_F( UTMessage, getPropertyBool_does_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   msg.setPropertyBool( "flag", true );

   bool flag = false;

   EXPECT_EQ( DIA_SUCCESS, msg.getPropertyBool( "flag", flag ) );
   EXPECT_TRUE( flag );
}

TEST_F( UTMessage, getPropertyUInt64_does_not_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   uint64_t val = 25U;

   EXPECT_NE( DIA_SUCCESS, msg.getPropertyUInt64( "uint64_t", val ) );
   EXPECT_EQ( 25U, val ); // we don't change the value, but return a failure
}

TEST_F( UTMessage, getPropertyUInt64_does_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   msg.setPropertyUInt64( "uint64_t", 74U );

   uint64_t val = 25U;

   EXPECT_EQ( DIA_SUCCESS, msg.getPropertyUInt64( "uint64_t", val ) );
   EXPECT_EQ( 74U, val );
}

TEST_F( UTMessage, getPropertyString_does_not_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   std::string str { "Hey" };

   EXPECT_NE( DIA_SUCCESS, msg.getPropertyString( "string", str ) );
   EXPECT_EQ( std::string( "Hey" ), str );
}

TEST_F( UTMessage, getPropertyString_does_exist )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   msg.setPropertyString( "string", "Hello" );

   std::string str { "Hey" };

   EXPECT_EQ( DIA_SUCCESS, msg.getPropertyString( "string", str ) );
   EXPECT_EQ( std::string( "Hello" ), str );
}

TEST_F( UTMessage, getData_not_available )
{
   std::shared_ptr<ByteBuffer> buffer = nullptr;
   Message                     msg( buffer );

   EXPECT_EQ( std::shared_ptr<std::vector<uint8_t>>( nullptr ), msg.getData() );
}

TEST_F( UTMessage, getData_available )
{
   std::vector<uint8_t> data = { 0x01U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<Message>( std::make_shared<ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   auto dataRx = msg->getData();

   ASSERT_NE( nullptr, dataRx );
   EXPECT_EQ( 3, dataRx->size() );
   EXPECT_EQ( 0x01U, dataRx->at( 0 ) );
   EXPECT_EQ( 0x02U, dataRx->at( 1 ) );
   EXPECT_EQ( 0x03U, dataRx->at( 2 ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMessage, isInternal )
{
   Message msg;

   EXPECT_FALSE( msg.isInternal() );
   msg.setInternal( false );
   EXPECT_FALSE( msg.isInternal() );
   msg.setInternal( true );
   EXPECT_TRUE( msg.isInternal() );
   msg.setInternal( false );
   EXPECT_FALSE( msg.isInternal() );
   msg.setInternal();
   EXPECT_TRUE( msg.isInternal() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMessage, isValidationSuppressed )
{
   Message msg;

   EXPECT_FALSE( msg.isValidationSuppressed() );
   msg.setSuppressValidation( false );
   EXPECT_FALSE( msg.isValidationSuppressed() );
   msg.setSuppressValidation( true );
   EXPECT_TRUE( msg.isValidationSuppressed() );
   msg.setSuppressValidation( false );
   EXPECT_FALSE( msg.isValidationSuppressed() );
   msg.setSuppressValidation();
   EXPECT_TRUE( msg.isValidationSuppressed() );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
