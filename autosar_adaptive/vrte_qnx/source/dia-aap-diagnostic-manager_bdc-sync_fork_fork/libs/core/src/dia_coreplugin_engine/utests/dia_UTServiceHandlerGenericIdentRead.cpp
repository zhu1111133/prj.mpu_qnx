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
#include <generics/dia_UTSetupEngine.h>

#include <dia_ServiceHandlerGenericIdentRead.h>

namespace dia {

using namespace engine::defsUds;
namespace engine {

class UTServiceHandlerGenericIdentRead
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:

   void expectPropertyReadOK( uint32_t /*propID*/, std::vector<uint8_t>& propValue )
   {
      mPropValueVec = propValue;
      EXPECT_CALL( *mpConfigManager, getSize( props::DIA_PROP_UT_RAM_U32 ) ).WillRepeatedly( Return( mPropValueVec.size() ) );
      EXPECT_CALL( *mpConfigManager, getProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericIdentRead::fakePropertyReadOK ) );
   }

   tDiaResult fakePropertyReadOK( uint32_t /*propID*/, std::vector<uint8_t>& propValue )
   {
      DIA_TR_INF( "UTServiceHandlerGenericIdentRead::fakePropertyReadOK" );
      propValue = mPropValueVec;

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;


protected:

   std::shared_ptr<ServiceHandlerGenericIdentRead> mpTestObj;
   std::vector<uint8_t>                            mPropValue;
   std::vector<uint8_t>                            mPropValueVec;
};

//-----------------------------------------------------------------------------


void UTServiceHandlerGenericIdentRead::SetUp( void )
{
   mpTestObj = std::make_shared<ServiceHandlerGenericIdentRead>( "dia_ServiceHandlerGenericIdentReadTest", 0x22, (uint16_t) 0x0102 );
   SetupEngine( mpTestObj );

   mPropValue = std::vector<uint8_t>{ 0x25, 0x05, 0x19, 0x66 };
}

//-----------------------------------------------------------------------------

void UTServiceHandlerGenericIdentRead::TearDown( void )
{
   props::releaseInstanceOfPropertyManager();
   TearDownEngine();
}

//-----------------------------------------------------------------------------

// call constructor to increase coverage
TEST_F( UTServiceHandlerGenericIdentRead, constructorCall_with_uint8Argument )
{
   ServiceHandlerGenericIdentRead obj( "dia_ServiceHandlerGenericIdentReadTest", 0x2EU, (uint8_t) 0x01U );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericIdentRead, vProcessRequest_NoArgs )
{
   setMsg( std::vector<uint8_t>{ 0x22, 0x01, 0x02 } );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x22, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericIdentRead, vProcessRequest_ValidProperty )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x22, 0x01, 0x02 } );

   expectPropertyReadOK( props::DIA_PROP_UT_RAM_U32, mPropValue );
   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x62, 0x01, 0x02, 0x25, 0x05, 0x19, 0x66 } );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericIdentRead, vProcessRequest_ValidProperty_ReadFails )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x22, 0x01, 0x02 } );

   EXPECT_CALL( *mpConfigManager, getSize( props::DIA_PROP_UT_RAM_U32 ) ).WillRepeatedly( Return( 4 ) );
   EXPECT_CALL( *mpConfigManager, getProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_FAILED ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x22, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericIdentRead, vProcessRequest_ValidProperty_InvalidFormat_AdditionalData )
{
   mVecArgs.push_back( (tArgsType) props::DIA_PROP_UT_RAM_U32 );
   setMsg( std::vector<uint8_t>{ 0x22, 0x01, 0x02, 0xFF } );

   EXPECT_CALL( *mpConfigManager, getSize( props::DIA_PROP_UT_RAM_U32 ) ).Times( 0 );
   EXPECT_CALL( *mpConfigManager, getProperty( props::DIA_PROP_UT_RAM_U32, An<std::vector<uint8_t>&>() ) ).Times( 0 );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x22, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

} // namespace engine

} // namespace dia
