/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_MessageBufferUDS.h>
#include <dia_LookupKey.h>

namespace dia {

namespace engine {

class dia_MyLookupKey
   : public LookupKey
{
public:
   //! class destructor
   ~dia_MyLookupKey() override
   {
   }

   dia_MyLookupKey( uint8_t sid, uint16_t parameter, uint16_t srvLen = UDS_U16_LENGTH_NOT_USED )
      : LookupKey( sid, (uint16_t) parameter, srvLen )
   {
   }

   dia_MyLookupKey( uint8_t sid, uint8_t parameter, uint16_t srvLen = UDS_U16_LENGTH_NOT_USED )
      : LookupKey( sid, (uint8_t) parameter, srvLen )
   {
   }

   dia_MyLookupKey( const MessageBuffer& msgBuffer )
      : LookupKey( msgBuffer )
   {
   }

   dia_MyLookupKey( const LookupKey& key )
      : LookupKey( key )
   {
   }

   dia_MyLookupKey( void )
      : LookupKey()
   {
   }

   const LookupKey::tsKeyFormat& getKeyFormat( void ) const
   {
      return mKeyFormatRep[mSID];
   }

   LookupKey::tsKeyFormat* getKeyFormatRep( void )
   {
      return mKeyFormatRep;
   }

protected:
   //! class constructor
   //dia_MyLookupKey ( void ) {}
};

// ----------------------------------------------------------------------------------------------------------------- //

class dia_UTLookupKey
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTLookupKey::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTLookupKey::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_2byte_DID )
{
   dia_MyLookupKey myKey( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, (uint16_t) 0xFF00 );

   const LookupKey::tsKeyFormat& keyFormat = myKey.getKeyFormat();

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, keyFormat.mSID );
   EXPECT_EQ( LookupKey::eParameterWord, keyFormat.mParaType );
   EXPECT_EQ( LookupKey::eLengthUnknown, keyFormat.mLengthType );

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, myKey.getSID() );
   EXPECT_EQ( 0xFF00, (uint16_t) myKey.getSubFuncID() );
   EXPECT_EQ( 0, myKey.getSizeOfSubFuncID() );     // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_2byte_DID_2 )
{
   dia_MyLookupKey myKey( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, (uint16_t) 0xFF00, sizeof( uint16_t ) );

   const LookupKey::tsKeyFormat& keyFormat = myKey.getKeyFormat();

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, keyFormat.mSID );
   EXPECT_EQ( LookupKey::eParameterWord, keyFormat.mParaType );
   EXPECT_EQ( LookupKey::eLengthSpecified, keyFormat.mLengthType );

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, myKey.getSID() );
   EXPECT_EQ( 0xFF00, (uint16_t) myKey.getSubFuncID() );
   EXPECT_EQ( 2, myKey.getSizeOfSubFuncID() );     // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_extractFromMessage_routineControl_with_2Byte_DID )
{
   static uint8_t   buffer[] = { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01, 0xFF, 0x00, 0x81, 0xF0, 0x5A }; // clear flashed calibration data
   MessageBufferUDS msg( buffer, uint16_t( sizeof buffer ), nullptr );

   dia_MyLookupKey myKey1( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, (uint16_t) 0xFF00 ); // this 1st key will provide the format info
   dia_MyLookupKey myKey2( msg );

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, myKey2.getSID() );
   EXPECT_EQ( 0xFF00, (uint16_t) myKey2.getSubFuncID() );
   EXPECT_EQ( 0, myKey2.getSizeOfSubFuncID() );     // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_extractFromMessage_clearErrorMemory_without_DID )
{
   static uint8_t   buffer[] = { 0x14, 0xFF, 0xFF, 0xFF };
   MessageBufferUDS msg( buffer, uint16_t( sizeof buffer ), nullptr );

   dia_MyLookupKey myKey1( 0x14, UDS_U8_PARAMETER_NOT_USED ); // this 1st key will provide the format info
   dia_MyLookupKey myKey2( msg );

   EXPECT_EQ( 0x14, myKey2.getSID() );
   EXPECT_EQ( 0U, myKey2.getSubFuncID() );        // because DID was not specified
   EXPECT_EQ( 0U, myKey2.getSizeOfSubFuncID() );  // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_extractFromMessage_sessionControl_with_1Byte_DID )
{
   static uint8_t   buffer[] = { 0x10, 0x60 };
   MessageBufferUDS msg( buffer, uint16_t( sizeof buffer ), nullptr );

   dia_MyLookupKey myKey1( 0x10, (uint8_t) 0x60 ); // this 1st key will provide the format info
   dia_MyLookupKey myKey2( msg );

   EXPECT_EQ( 0x10, myKey2.getSID() );
   EXPECT_EQ( 0x00000060U, myKey2.getSubFuncID() );      // because DID was not specified
   EXPECT_EQ( 0U, myKey2.getSizeOfSubFuncID() );         // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTLookupKey, constructor_extractFromMessage_readDataByIdentifier_with_2Byte_DID )
{
   static uint8_t   buffer[] = { 0x22, 0x12, 0x34 };
   MessageBufferUDS msg( buffer, uint16_t( sizeof buffer ), nullptr );

   dia_MyLookupKey myKey1( 0x22, (uint16_t) 0x1234 ); // this 1st key will provide the format info
   dia_MyLookupKey myKey2( msg );

   EXPECT_EQ( 0x22, myKey2.getSID() );
   EXPECT_EQ( 0x00001234U, myKey2.getSubFuncID() );      // because DID was not specified
   EXPECT_EQ( 0U, myKey2.getSizeOfSubFuncID() );         // because length was not specified
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of default constructor
///
/// Expected result:
///    Return valid object
TEST_F( dia_UTLookupKey, defaultConstructorSuccess )
{
   dia_MyLookupKey myKey;

   EXPECT_NE( nullptr, &myKey );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that mParaType is eParameterUnknown when parameter is UDS_U16_PARAMETER_NOT_USED
///
/// Expected result:
///    mParaType = eParameterUnknown
TEST_F( dia_UTLookupKey, constructorParameterNotUsed )
{
   dia_MyLookupKey myKey( 0x00, UDS_U16_PARAMETER_NOT_USED, UDS_U16_LENGTH_NOT_USED );

   EXPECT_EQ( LookupKey::eParameterUnknown, myKey.getParaType() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that mLength is set when parameter is not UDS_U16_PARAMETER_NOT_USED
///
/// Expected result:
///    mLenth was set
TEST_F( dia_UTLookupKey, constructorLenghtUsed )
{
   uint8_t         param  = 0xAA;
   uint16_t        srvLen = 0x01;
   dia_MyLookupKey myKey( 0x00, param, srvLen );

   EXPECT_EQ( srvLen, myKey.getSizeOfSubFuncID() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that mLenght is set when it was set in mKeyFormatRep before using the Constructor
///
/// Expected result:
///    mLenth was set
TEST_F( dia_UTLookupKey, constructorMsgBufferLenghtByMsgBuffer )
{
   LookupKey::tsKeyFormat* myKeyFormatRep;
   static uint8_t          buffer[] = { 0x22, 0x12 };
   MessageBufferUDS        msg( buffer, uint16_t( sizeof buffer ), nullptr );

   dia_MyLookupKey myKey1( 0x22, (uint16_t) 0x1234, 0x01 ); // this 1st key will provide the format info
   dia_MyLookupKey myKey2( msg );

   EXPECT_EQ( 2U, myKey2.getSizeOfSubFuncID() );

   myKeyFormatRep = myKey2.getKeyFormatRep();
   myKeyFormatRep[0x22].vClear();
   dia_MyLookupKey myKey3( msg );

   EXPECT_EQ( 0U, myKey3.getSizeOfSubFuncID() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of Copy Constructorr
///
/// Expected result:
///    Copy Object
TEST_F( dia_UTLookupKey, copyConstructorSuccess )
{
   dia_MyLookupKey myKey1( 0x22, (uint16_t) 0x1234, 0x01 );
   dia_MyLookupKey myKey2( myKey1 );

   EXPECT_EQ( true, myKey1 == myKey2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of Assignment Constructorr
///
/// Expected result:
///    Assign Object
TEST_F( dia_UTLookupKey, assignmentConstructorSuccess )
{
   // dia_MyLookupKey myKey1( 0x22, (uint16_t) 0x1234, 0x01 );
   // dia_MyLookupKey myKey2( );

   dia_MyLookupKey* myKey1 = new dia_MyLookupKey( 0x22, (uint16_t) 0x1234, 0x01 );
   dia_MyLookupKey* myKey2 = new dia_MyLookupKey();

   EXPECT_EQ( false, *myKey1 == *myKey2 );

   *myKey2 = *myKey1;
   EXPECT_EQ( true, *myKey1 == *myKey2 );

   myKey2  = myKey1;
   *myKey2 = *myKey1;
   EXPECT_EQ( false, *myKey1 != *myKey2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of isLess
///
/// Expected result:
///    Return correct result
TEST_F( dia_UTLookupKey, isLessSuccess )
{
   dia_MyLookupKey myKey1sameSid( 0x01, (uint16_t) 0x1234 );
   dia_MyLookupKey myKey2sameSid( 0x01, (uint16_t) 0x1234 );

   EXPECT_EQ( false, myKey1sameSid < myKey2sameSid );
   EXPECT_EQ( false, myKey1sameSid > myKey2sameSid );
   EXPECT_EQ( true, myKey1sameSid <= myKey2sameSid );
   EXPECT_EQ( true, myKey1sameSid >= myKey2sameSid );

   dia_MyLookupKey myKey1difSid( 0x01, (uint16_t) 0x1234 );
   dia_MyLookupKey myKey2difSid( 0x02, (uint16_t) 0x1234 );

   EXPECT_EQ( true, myKey1difSid < myKey2difSid );
   EXPECT_EQ( false, myKey2difSid < myKey1difSid );
   EXPECT_EQ( false, myKey1difSid > myKey2difSid );
   EXPECT_EQ( true, myKey2difSid > myKey1difSid );
   EXPECT_EQ( true, myKey1difSid <= myKey2difSid );
   EXPECT_EQ( true, myKey2difSid >= myKey1difSid );

   dia_MyLookupKey myKey1difParaType( 0x01, (uint8_t) 0x01 );
   dia_MyLookupKey myKey2difParaType( 0x01, (uint16_t) 0x01 );

   EXPECT_EQ( true, myKey1difParaType < myKey2difParaType );
   EXPECT_EQ( false, myKey2difParaType < myKey1difParaType );

   dia_MyLookupKey myKey1difPara( 0x01, (uint16_t) 0x01 );
   dia_MyLookupKey myKey2difPara( 0x01, (uint16_t) 0x02 );

   EXPECT_EQ( true, myKey1difPara < myKey2difPara );
   EXPECT_EQ( false, myKey2difPara < myKey1difPara );

   dia_MyLookupKey myKey1difLengthType( 0x01, (uint16_t) 0x01 );
   dia_MyLookupKey myKey2difLengthType( 0x01, (uint16_t) 0x01, 0x01 );

   EXPECT_EQ( true, myKey1difLengthType < myKey2difLengthType );
   EXPECT_EQ( false, myKey2difLengthType < myKey1difLengthType );

   dia_MyLookupKey myKey1difLength( 0x01, (uint16_t) 0x01, 0x01 );
   dia_MyLookupKey myKey2difLength( 0x01, (uint16_t) 0x01, 0x02 );

   EXPECT_EQ( true, myKey1difLength < myKey2difLength );
   EXPECT_EQ( false, myKey2difLength < myKey1difLength );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
