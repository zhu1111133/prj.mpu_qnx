//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;

#include <dia/vrteplugin/rbdiag/udsservices/ReadExtDataRecordByDataElement.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia_error.h>
#include <dia_EngineManager.h>
#include <dia_MicroCore.h>


class ReadExtDataRecordByDataElement_UT
   : public Test
{
public:
   ReadExtDataRecordByDataElement_UT()
      : ::testing::Test(),
        mpMockEngineManager( nullptr )
   {
   }

   virtual ~ReadExtDataRecordByDataElement_UT()
   {
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine );
   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine );

protected:
   virtual void SetUp()
   {
      dia::ukernel::isMicrocoreReturnsNull = false;
      dia::ukernel::MicroCore::mpInstance  = dia::ukernel::MicroCore::getInstance();

      mpMockEngineManager            = dia::engine::getInstanceOfEngineManager();
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      ASSERT_NE( nullptr, dia::ukernel::MicroCore::mpInstance );
      ASSERT_NE( nullptr, mpMockEngineManager );
      ASSERT_NE( nullptr, mpMockUdsServiceHandlerWrapper );
      std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
      dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;

      ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
      ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
      ProcessProxyHandlerObj.minDataElementLength     = 1;
      ProcessProxyHandlerObj.byteOffset               = 0;
      processProxyHandlerList.resize( 0 );
      processProxyHandlerList.push_back( ProcessProxyHandlerObj );
      readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 0x01 );
      ASSERT_NE( nullptr, readExtendedDataElement_ptr );
   }

   virtual void TearDown()
   {
      delete mpMockEngineManager;
      dia::engine::EngineManager::mpInstance = nullptr;

      delete dia::ukernel::MicroCore::mpInstance;
      dia::ukernel::MicroCore::mpInstance = nullptr;
      readExtendedDataElement_ptr.reset();
   }

   dia::engine::EngineServer                                                             mMockEngineServer;
   dia::engine::EngineManager*                                                           mpMockEngineManager;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>   mpMockUdsServiceHandlerWrapper;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement> readExtendedDataElement_ptr;
};

dia::tDiaResult ReadExtDataRecordByDataElement_UT::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;

   if( nullptr != engine )
   {
      *engine = &mMockEngineServer;
   }

   return dia::DIA_FAILED;
}

dia::tDiaResult ReadExtDataRecordByDataElement_UT::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;

   if( nullptr != engine )
   {
      *engine = &mMockEngineServer;
   }

   return dia::DIA_SUCCESS;
}

/// Test the vOnCancel call.
/// Check that cancel() is invoked of UdsServiceHandlerWrapper class.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_vOnCancel )
{
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( _ ) ).Times( 1 );
   readExtendedDataElement_ptr->vOnCancel();
}

/// Test the vOnCancel call.
/// Check that cancel() is not invoked of UdsServiceHandlerWrapper class.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_vOnCancel_processProxy_is_nullptr )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = nullptr;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   processProxyHandlerList.resize( 0 );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   auto testObj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 0x01 );

   ASSERT_NE( nullptr, testObj );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( _ ) ).Times( 0 );
   EXPECT_CALL( *testObj, vCancellationConfirmed() ).Times( 1 );

   testObj->vOnCancel();
}

/// Test the onServiceResponse call.
/// Send kGeneralReject UdsServiceNegativeResponseCode with empty response data.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_onServiceResponseNRC )
{
   dia::engine::MessageBuffer                             mb {};
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 3 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that vResReadyAndQuit() is invoked with kPositiveResponse as the response code.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_onServiceResponseOK )
{
   dia::engine::MessageBuffer                             mb {};
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( { 0x88U } );

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 3 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that postEvent() is not invoked since Microcore returns a nullptr.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_onServiceResponseOK_MicrocoreReturnsNull )
{
   dia::ukernel::isMicrocoreReturnsNull = true;
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement readExtendedDataElement( 0x88U, processProxyHandlerList, 0x01 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse               service_response( { 0x88U } );

   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 0 );
   readExtendedDataElement.onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that postEvent() is invoked since there are multiple dataElements.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_onServiceResponseOK_MultipleDataElements )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement readExtendedDataElement( 0x88U, processProxyHandlerList, 0x01 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse               service_response( { 0x88U } );
   uint8_t                                                              udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::engine::MessageBuffer                                           mb {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock          udsServiceRequest;

   EXPECT_CALL( readExtendedDataElement, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   readExtendedDataElement.onServiceResponse( service_response );
}

/// Test the vProcessRequest call.
/// Check that process() is invoked for a dataElement.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_vProcessRequest )
{
   uint8_t                                                     udsMessage[3] = { 0x22U, 0x00U, 0x88U };
   dia::engine::MessageBuffer                                  mb {};
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp" ), _ ) ).Times( 1 );
   readExtendedDataElement_ptr->vProcessRequest( args );
}

/// Test the deactivate call.
/// Check that DIA_SUCCESS is returned.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_deactivate )
{
   auto result = readExtendedDataElement_ptr->deactivate();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test the activate call.
/// Check that DIA_FAILED is returned since query to EngineServer fails.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_activate_queryEngineServerFails )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadExtDataRecordByDataElement_UT::fakeQueryEngineServerFail ) );
   auto result { readExtendedDataElement_ptr->activate() };

   ASSERT_EQ( dia::DIA_FAILED, result );
}

/// Test the activate call.
/// Check that DIA_FAILED is returned due to failure of bAddServiceHandler.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_activate_bAddServiceHandlerFails )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadExtDataRecordByDataElement_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   auto result { readExtendedDataElement_ptr->activate() };

   ASSERT_EQ( dia::DIA_FAILED, result );
}

/// Test the activate call.
/// Check that DIA_SUCCESS is returned for positive scenario.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_activate_OK )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadExtDataRecordByDataElement_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   auto result { readExtendedDataElement_ptr->activate() };

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test the onServiceResponse call.
/// Check that padding is added.
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_onServiceResponseOK_PaddingAdded )
{
   dia::engine::MessageBuffer                             mb {};
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( {} );

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 3 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the ReadExtDataRecordByDataElement for dataelement of fixed size and response length is not equal to configured value
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_2 )
{
   dia::engine::MessageBuffer                             mb {};
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( { 0x11U, 0x22U, 0x33U, 0x44U } );

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 3 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the ReadExtDataRecordByDataElement onServiceResponse method when Application transmit response with less number of bytes than configured one
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_3 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;
   dia::engine::MessageBuffer                                               mb {};

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 0x03 );
   ASSERT_NE( nullptr, readExtendedDataElement_ptr );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( { 0x88U } );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the ReadExtDataRecordByDataElement onServiceResponse method when Application transmit response with more number of bytes than configured one for fixed size data element
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_4 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;
   dia::engine::MessageBuffer                                               mb {};

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 0x02 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( { 0x88U, 0x11U } );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
}

/// Test the ReadExtDataRecordByDataElement onServiceResponse method when multiple data Elements are configured and Application transmit NRC
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_5 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;
   dia::engine::MessageBuffer                                               mb {};
   uint8_t                                                                  udsMessage[3] = { 0x22, 0xF1, 0x83 };

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );

   readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 0x02 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( { 0x88U } );
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response_negative( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 4 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response_negative );
}

/// Test the ReadExtDataRecordByDataElement onServiceResponse method when maxResponseLength received is invalid for vector dataElement
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_6 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;
   dia::engine::MessageBuffer                                               mb {};

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 4;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );

   readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 3 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( { 0x88U, 0x89U, 0x90U, 0x91U } );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response_positive( { 0x88U, 0x89U, 0x90U, 0x91U } );

   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 6 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response_positive );
}

/// Test the ReadExtDataRecordByDataElement onServiceResponse method when vector data element is configured properly and response size is greater then maximum value
TEST_F( ReadExtDataRecordByDataElement_UT, ReadExtDataRecordByDataElement_PaddingUsecase_7 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::Process_Proxy_Handler              ProcessProxyHandlerObj;
   dia::engine::MessageBuffer                                               mb {};

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 4;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.byteOffset               = 0;
   ProcessProxyHandlerObj.minDataElementLength     = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );

   readExtendedDataElement_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadExtDataRecordByDataElement>( 0x88U, processProxyHandlerList, 6 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( { 0x88U, 0x89U, 0x90U, 0x91U } );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *readExtendedDataElement_ptr, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response );
   EXPECT_CALL( *readExtendedDataElement_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response_psoitive( { 0x88U, 0x89U, 0x90U, 0x91U } );

   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 8 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 2, _, _ ) ).Times( 1 );
   readExtendedDataElement_ptr->onServiceResponse( service_response_psoitive );
}
