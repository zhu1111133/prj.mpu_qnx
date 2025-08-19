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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include <generics/dia_UTSetupEngine.h>
#include "dia_ServiceHandlerGenericIdentWrite.h"

namespace dia {

namespace engine {

class UTTargetServiceHandlerGenericIdentWrite
   : public ServiceHandlerGenericIdentWrite
{
public:
   UTTargetServiceHandlerGenericIdentWrite()
      : ServiceHandlerGenericIdentWrite( "dia_ServiceHandlerGenericIdentWriteTest", 0x2EU, (uint16_t) 0x0102U )
   {
   }

   virtual tDiaResult checkLength( uint16_t length, uint16_t minValue, uint16_t maxValue )
   {
      return ServiceHandlerGenericIdentWrite::checkLength( length, minValue, maxValue );
   }

   virtual tDiaResult checkASCII( const uint8_t data[], uint16_t length, uint16_t offset, uint16_t count )
   {
      return ServiceHandlerGenericIdentWrite::checkASCII( data, length, offset, count );
   }

   virtual tDiaResult checkZeroTerminated( const uint8_t data[], uint32_t length )
   {
      return ServiceHandlerGenericIdentWrite::checkZeroTerminated( data, length );
   }
};
class dia_UTServiceHandlerGenericIdentWrite
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;


protected:
   std::shared_ptr<UTTargetServiceHandlerGenericIdentWrite> mpTestObj;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericIdentWrite::SetUp( void )
{
   DIA_TR_SCOPE();

   // create the test object
   mpTestObj = std::make_shared<UTTargetServiceHandlerGenericIdentWrite>();
   SetupEngine( mpTestObj );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericIdentWrite::TearDown( void )
{
   TearDownEngine();
}

//-----------------------------------------------------------------------------

// call constructor to increase coverage
TEST_F( dia_UTServiceHandlerGenericIdentWrite, constructorCall_with_uint8Argument )
{
   ServiceHandlerGenericIdentWrite obj( "dia_ServiceHandlerGenericIdentWriteTest", 0x2EU, (uint8_t) 0x01U );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, vProcessRequest_NoArgs )
{
   setMsg( std::vector<uint8_t>{ 0x2EU, 0x01U, 0x02U, 0x25U, 0x05U, 0x19U, 0x66U } );
   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x2EU, engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, vProcessRequest_ValidProperty_SetPropertyFailed )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x2EU, 0x01U, 0x02U, 0x25U, 0x05U, 0x19U, 0x66U } );

   EXPECT_CALL( *mpConfigManager, getSize( props::DIA_PROP_UT_RAM_U32 ) ).WillRepeatedly( Return( 4U ) );
   EXPECT_CALL( *mpConfigManager, setProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t> const&>() ) ).WillOnce( Return( DIA_FAILED ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x2EU, engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, vProcessRequest_ValidProperty_SetPropertySucceeded )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x2EU, 0x01U, 0x02U, 0x25U, 0x05U, 0x19U, 0x66U } );
   EXPECT_CALL( *mpConfigManager, setProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t> const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x6EU, 0x01U, 0x02U } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, vProcessRequest_MsgLenTooLarge_SetPropertySucceeded )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );

   // create vector with props::DIA_PROP_LENGTH_MAX + 500 elements to exceed an internal array size
   std::vector<uint8_t> vect( props::DIA_PROP_LENGTH_MAX + 500, 0x25U );

   // overwrite the first 3 elements
   vect[0] = 0x2EU;
   vect[1] = 0x01U;
   vect[2] = 0x02U;
   setMsg( vect );
   EXPECT_CALL( *mpConfigManager, setProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t> const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x6EU, 0x01U, 0x02U } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkLength_LowerThanMinimum )
{
   // create the test object
   ASSERT_EQ( DIA_FAILED, mpTestObj->checkLength( 0, 5, 25 ) );
}


//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkLength_LargerThanMaximum )
{
   // create the test object
   ASSERT_EQ( DIA_FAILED, mpTestObj->checkLength( 1966, 5, 25 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkLength_WithinRange )
{
   // create the test object
   ASSERT_EQ( DIA_SUCCESS, mpTestObj->checkLength( 15, 5, 25 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkASCII_ok )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, 6 };

   // create the test object

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->checkASCII( data, sizeof( data ), 2, 3 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkASCII_OffsetTooLarge )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, 6 };

   // create the test object

   ASSERT_EQ( DIA_FAILED, mpTestObj->checkASCII( data, sizeof( data ), 15, 3 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkASCII_CountTooLarge )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, 6 };

   // create the test object

   ASSERT_EQ( DIA_FAILED, mpTestObj->checkASCII( data, sizeof( data ), 2, 25 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkASCII_OffsetEqualToZero_CountEqualToLength )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, 6 };

   // create the test object

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->checkASCII( data, sizeof( data ), 0, sizeof( data ) ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test for checkZeroTerminated  functionality with success
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkZeroTerminated_Successed )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, '\0' };

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->checkZeroTerminated( data, sizeof( data ) ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test for checkZeroTerminated  functionality with length 0
///
/// Expected result:
///    return DIA_FAILED
TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkZeroTerminated_Length0 )
{
   uint8_t data[] = { 25, 5, 10, 4, 11, 9, 25, 6 };

   ASSERT_EQ( DIA_FAILED, mpTestObj->checkZeroTerminated( data, 0 ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test for checkASCII  functionality with data[i] element > 127
///
/// Expected result:
///    return DIA_FAILED
TEST_F( dia_UTServiceHandlerGenericIdentWrite, checkASCII_DataElementGreaterThan127 )
{
   uint8_t data[] = { 25, 5, 10, 4, 250, 9, 25, 6 };

   ASSERT_EQ( DIA_FAILED, mpTestObj->checkASCII( data, sizeof( data ), 2, 3 ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    check function vProcessRequest where props::setProperty returns DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT
///    and writeFailed is true. Only check of coverage
TEST_F( dia_UTServiceHandlerGenericIdentWrite, vProcessRequest_writeFailed )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x2EU, 0x01U, 0x02U, 0x25U, 0x05U, 0x19U, 0x66U } );

   EXPECT_CALL( *mpConfigManager, getSize( props::DIA_PROP_UT_RAM_U32 ) ).WillRepeatedly( Return( 4U ) );
   EXPECT_CALL( *mpConfigManager, setProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t> const&>() ) ).WillOnce( Return( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT ) );

   mpTestObj->vProcessRequest( mVecArgs );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
