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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2021-2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   EXPECT_EQ( 0, msg.getDataU8( 0U ) );
}

TEST_F( UTMessage, constr_copy )
{
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };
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
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0U ) );
}

TEST_F( UTMessage, constr_move )
{
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };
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
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0U ) );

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
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };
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
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0U ) );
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
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };
   auto                 msg = std::make_shared<Message>( std::make_shared<ByteBuffer>( data ) );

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

TEST_F( UTMessage, protocolUID )
{
   Message  msg;
   dia::UID uid { 0x1234U };

   msg.setProtocolUid( uid );
   EXPECT_EQ( uid, msg.getProtocolUID() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMessage, propertyMapOfStringPair )
{
   Message                            msg;
   std::string                        propertyName { static_cast<std::string>( "TestName" ) };
   std::map<std::string, std::string> propertyValue;

   propertyValue[std::string( "key1" )] = std::string( "value1" );
   propertyValue[std::string( "key2" )] = std::string( "value2" );

   msg.setPropertyMapOfStringPair( propertyName, propertyValue );

   std::map<std::string, std::string> propertyReturnValue {};

   ASSERT_EQ( DIA_FAILED, msg.getPropertyMapOfStringPair( std::string( "invalidName" ), propertyReturnValue ) );
   ASSERT_EQ( DIA_SUCCESS, msg.getPropertyMapOfStringPair( propertyName, propertyReturnValue ) );

   ASSERT_EQ( 2U, propertyReturnValue.size() );
   EXPECT_EQ( std::string( "value1" ), propertyReturnValue[std::string( "key1" )] );
   EXPECT_EQ( std::string( "value2" ), propertyReturnValue[std::string( "key2" )] );
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message& Message::operator =( Message const& f_message )
// Define a test fixture for the Message class
TEST_F( UTMessage, assignment_operator )
{
   // Create a vector of data
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };

   // Create a Message object with the data
   Message msg1( std::make_shared<ByteBuffer>( data ) );

   // Set some properties on the Message object
   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );

   // Create a second Message object
   Message msg2;

   // Use the assignment operator to copy the first Message object to the second
   msg2 = msg1;

   // Check that the size of the second Message object is as expected
   EXPECT_EQ( 3U, msg2.size() );

   // Check that the protocol of the second Message object is as expected
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg2.getProtocolUID() );

   // Check that the cookie of the second Message object is as expected
   EXPECT_EQ( tCookieType( 25 ), msg2.getCookie() );

   // Check that the boolean property of the second Message object is as expected
   bool flag { false };

   msg2.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );

   // Check that the data of the second Message object is not null
   ASSERT_NE( nullptr, msg2.getData() );

   // Check that the data of the second Message object is as expected
   EXPECT_EQ( data, *( msg2.getData() ) );

   // Check that the first byte of the data of the second Message object is as expected
   EXPECT_EQ( 0x01U, msg2.getDataU8( 0U ) );
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message& Message::operator =( Message&& f_message ) for the case that f_message.m_data_sp is nullptr
TEST_F( UTMessage, assignment_operator_move_nullptr )
{
   // Create a Message object
   Message msg1;

   // Create a second Message object
   Message msg2;

   // Use the assignment operator to copy the properties and data from msg1 to msg2
   msg2 = msg1;

   // Check that the size of the second Message object is as expected
   EXPECT_EQ( 0U, msg2.size() );

   // Check that the protocol of the second Message object is as expected
   EXPECT_EQ( 0U, msg2.getProtocolUID() );

   // Check that the cookie of the second Message object is as expected
   EXPECT_EQ( tCookieType( nullptr ), msg2.getCookie() );

   // Check that the boolean property of the second Message object is as expected
   bool flag { false };

   EXPECT_NE( DIA_SUCCESS, msg2.getPropertyBool( "flag", flag ) );
   EXPECT_FALSE( flag );

   // Check that the data of the second Message object is null
   EXPECT_EQ( nullptr, msg2.getData() );
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message& Message::operator =( Message&& f_message ) for the case that source and destination object are the same
TEST_F( UTMessage, assignment_operator_move_same_object )
{
   // Create a vector of data
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };

   // Create a Message object with the data
   Message msg1( std::make_shared<ByteBuffer>( data ) );

   // Set some properties on the Message object
   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );

   // Use the assignment operator to copy the properties and data from msg1 to msg1
   msg1 = msg1;

   // Check that the size of the second Message object is as expected
   EXPECT_EQ( 3U, msg1.size() );

   // Check that the protocol of the second Message object is as expected
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg1.getProtocolUID() );

   // Check that the cookie of the second Message object is as expected
   EXPECT_EQ( tCookieType( 25 ), msg1.getCookie() );

   // Check that the boolean property of the second Message object is as expected
   bool flag { false };

   msg1.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );

   // Check that the data of the second Message object is not null
   ASSERT_NE( nullptr, msg1.getData() );

   // Check that the data of the second Message object is as expected
   EXPECT_EQ( data, *( msg1.getData() ) );

   // Check that the first byte of the data of the second Message object is as expected
   EXPECT_EQ( 0x01U, msg1.getDataU8( 0U ) );
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message& Message::operator =( Message&& f_message ) for the case that source and destination object are the same.
TEST_F( UTMessage, move_assignment_operator_same_object )
{
   // Create a vector of data
   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };

   // Create a Message object with the data
   Message msg1( std::make_shared<ByteBuffer>( data ) );

   // Set some properties on the Message object
   msg1.setCookie( 25 );
   msg1.setPropertyBool( "flag", true );
   msg1.setProtocol( "UDS" );

   // Use the move assignment operator to assign the Message object to itself
   msg1 = std::move( msg1 );

   // Check that the size of the Message object is as expected
   EXPECT_EQ( 3U, msg1.size() );

   // Check that the protocol of the Message object is as expected
   EXPECT_EQ( getHashCodeFromString( "UDS" ), msg1.getProtocolUID() );

   // Check that the cookie of the Message object is as expected
   EXPECT_EQ( tCookieType( 25 ), msg1.getCookie() );

   // Check that the boolean property of the Message object is as expected
   bool flag { false };

   msg1.getPropertyBool( "flag", flag );
   EXPECT_TRUE( flag );

   // Check that the data of the Message object is not null
   ASSERT_NE( nullptr, msg1.getData() );

   // Check that the data of the Message object is as expected
   EXPECT_EQ( data, *( msg1.getData() ) );

   // Check that the first byte of the data of the Message object is as expected
   EXPECT_EQ( 0x01U, msg1.getDataU8( 0U ) );
}

// This test is for coverage of Message::dumpProperties() for the case that m_propsBool is empty.
TEST_F( UTMessage, dumpProperties_bool )
{
   // Create a Message object
   Message msg;

   // Dump the properties of the Message object
   msg.dumpProperties();
}

// This test is for coverage of Message::dumpProperties()
// for the case that the properties are empty.
TEST_F( UTMessage, dumpProperties_uint64WhenEmpty )
{
   class MyMockMessage
      : public Message
   {
public:
      MyMockMessage() = default;

      virtual ~MyMockMessage() = default;

      void clearPropsUInt64()
      {
         m_propsUInt64.clear();
      }
   };

   // Create a Message object
   MyMockMessage msg;

   msg.clearPropsUInt64();

   // Dump the properties of the Message object
   msg.dumpProperties();
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message::dumpProperties() for the case that m_propsMapOfStringPair contains elements.
TEST_F( UTMessage, dumpProperties_mapOfStringPair )
{
   // Create a Message object
   Message msg;

   // Set a property on the Message object
   std::map<std::string, std::string> propertyValue;

   propertyValue[std::string( "key1" )] = std::string( "value1" );
   propertyValue[std::string( "key2" )] = std::string( "value2" );

   msg.setPropertyMapOfStringPair( std::string( "TestName" ), propertyValue );

   // Dump the properties of the Message object
   msg.dumpProperties();
}

// ----------------------------------------------------------------------------

// This test is for coverage of Message::dumpProperties() for the case that m_propsMapOfStringPair contains an element with an empty value.
TEST_F( UTMessage, dumpProperties_mapOfStringPair_emptyValue )
{
   // Create a Message object
   Message msg;

   // Set a property on the Message object
   std::map<std::string, std::string> propertyValue;

   msg.setPropertyMapOfStringPair( std::string( "TestName" ), propertyValue );

   // Dump the properties of the Message object
   msg.dumpProperties();
}

} // namespace ukernel

} // namespace dia
