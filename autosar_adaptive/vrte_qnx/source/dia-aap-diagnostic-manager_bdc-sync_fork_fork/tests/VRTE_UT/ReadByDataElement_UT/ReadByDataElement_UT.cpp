//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <array>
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
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia_EngineManager.h>
#include <dia_MicroCore.h>
#define private   public
#include <dia/vrteplugin/rbdiag/udsservices/ReadByDataElement.h>
#undef private

class ReadByDataElement_UT
   : public Test
{
public:
   ReadByDataElement_UT()
      : ::testing::Test(),
        mpMockEngineManager( nullptr )
   {
   }

   virtual ~ReadByDataElement_UT()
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
      std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
      dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

      ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
      ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
      ProcessProxyHandlerObj.minDataElementLength     = 1;
      ProcessProxyHandlerObj.byteOffset               = 0;

      processProxyHandlerList.resize( 0 );
      processProxyHandlerList.push_back( ProcessProxyHandlerObj );
      rdbi_ptr = std::make_shared<dia::vrteplugin::rbdiag::udsservices::ReadByDataElement>( 0x88, processProxyHandlerList, 1 );
   }

   virtual void TearDown()
   {
      delete mpMockEngineManager;
      dia::engine::EngineManager::mpInstance = nullptr;

      if( nullptr != dia::ukernel::MicroCore::mpInstance )
      {
         delete dia::ukernel::MicroCore::mpInstance;
      }
      dia::ukernel::MicroCore::mpInstance = nullptr;
      rdbi_ptr.reset();
   }

   dia::engine::EngineServer                                                           mMockEngineServer;
   dia::engine::EngineManager*                                                         mpMockEngineManager;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::ReadByDataElement>            rdbi_ptr;
};

dia::tDiaResult ReadByDataElement_UT::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_FAILED;
}

dia::tDiaResult ReadByDataElement_UT::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_SUCCESS;
}

/// Test the vOnCancel call.
/// Check that cancel() is invoked of UdsServiceHandlerWrapper class.
TEST_F( ReadByDataElement_UT, ReadByDataElement_vOnCancel )
{
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( static_cast<ara::core::String>( "isp" ) ) ).Times( 1 );
   EXPECT_CALL( *rdbi_ptr, vCancellationConfirmed() ).Times( 1 );
   rdbi_ptr->vOnCancel();
}


/// Test the onServiceResponse call.
/// Check that vSendNegativeResponse() is invoked with General Reject as the response code.
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseNRC )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( *rdbi_ptr.get(), vSendNegativeResponse( 0x10U ) ).Times( 1 ); // NRC 0x10 GenralReject
   rdbi_ptr->onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that vResReadyAndQuit() is invoked with kPositiveResponse as the response code.
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK )
{
   dia::engine::MessageBuffer mb {};

   std::vector<uint8_t>                                   response_data { 0x88 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( *rdbi_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 4 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 3, _, _ ) ).Times( 1 );
   EXPECT_CALL( *rdbi_ptr.get(), vResReadyAndQuit() ).Times( 1 );
   rdbi_ptr->onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that postEvent() is not invoked since Microcore returns a nullptr.
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_MicrocoreReturnsNull )
{
   dia::ukernel::isMicrocoreReturnsNull = true;
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 1;

   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement rdbi( 0x88, processProxyHandlerList, 0x01 );

   std::vector<uint8_t> response_data { 0x88 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 0 );
   rdbi.onServiceResponse( service_response );
}

/// Test the onServiceResponse call.
/// Check that postEvent() is invoked since there are multiple dataElements.
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_MultipleDataElements )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   ProcessProxyHandlerObj.byteOffset               = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement     rdbi( 0x88, processProxyHandlerList, 0x02 );
   std::vector<uint8_t>                                        response_data { 0x88 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response( std::move( response_data ) );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::engine::MessageBuffer                                  mb {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the vProcessRequest call.
/// Check that process() is invoked for a dataElement.
TEST_F( ReadByDataElement_UT, ReadByDataElement_vProcessRequest )
{
   uint8_t                                                     udsMessage[3] = { 0x22, 0x00, 0x88 };
   dia::engine::MessageBuffer                                  mb {};
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *rdbi_ptr.get(), oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp" ), _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   rdbi_ptr->vProcessRequest( args );
}

/// Test the deactivate call.
/// Check that DIA_SUCCESS is returned.
TEST_F( ReadByDataElement_UT, ReadByDataElement_deactivate )
{
   auto result = rdbi_ptr->deactivate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test the activate call.
/// Check that DIA_FAILED is returned since query to EngineServer fails.
TEST_F( ReadByDataElement_UT, ReadByDataElement_activate_queryEngineServerFails )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadByDataElement_UT::fakeQueryEngineServerFail ) );
   auto result = rdbi_ptr->activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test the activate call.
/// Check that DIA_FAILED is returned due to failure of bAddServiceHandler.
TEST_F( ReadByDataElement_UT, ReadByDataElement_activate_bAddServiceHandlerFails )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadByDataElement_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   auto result = rdbi_ptr->activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test the activate call.
/// Check that DIA_SUCCESS is returned for positive scenario.
TEST_F( ReadByDataElement_UT, ReadByDataElement_activate_OK )
{
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadByDataElement_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   auto result = rdbi_ptr->activate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test the ReadByDataElement onServiceResponse method when Application transmit response with less number of bytes than configured one
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponse_MultipleDataElements_NRC0x10 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement rdbi( 0x88, processProxyHandlerList, 0x03 );

   std::vector<uint8_t>                                   response_data { 0x88 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadByDataElement onServiceResponse method when Application transmit response with more number of bytes than configured one for fixed size data element
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponse_FixedSizeDataElements_NRC0x10 )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 1;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement rdbi( 0x88, processProxyHandlerList, 0x02 );

   std::vector<uint8_t> response_data { 0x88, 0x11 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadByDataElement for DID having single dataelement of fixed size and response length is not equal to configured value
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponse_SingleDataElement_FixedSize_InvalidResponseLengthConfigured )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 3;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement rdbi( 0x88, processProxyHandlerList, 0x03 );
   std::vector<uint8_t>                                    response_data { 0x11, 0x22, 0x33, 0x44 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse  service_response( std::move( response_data ) );

   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadByDataElement for DID having single dataelement of variable size and response length is greater than the configured value
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponse_SingleDataElement_VariableSize_ResponseTooLong )
{
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp" );
   ProcessProxyHandlerObj.minDataElementLength     = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement rdbi( 0x88, processProxyHandlerList, 0x03 );

   std::vector<uint8_t> response_data { 0x11, 0x22, 0x33, 0x44 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadByDataElement for onServiceResponse after cancellation
/// Verify that vResReadyAndQuit is not called
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_after_cancel )
{
   dia::engine::MessageBuffer mb {};

   std::vector<uint8_t> response_data { 0x88 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( *rdbi_ptr.get(), oDiagMsgBuffer() ).Times( 0 );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 0 );
   EXPECT_CALL( mb, vSetDataLength( 4 ) ).Times( 0 );
   EXPECT_CALL( mb, setDataArray( 3, _, _ ) ).Times( 0 );
   EXPECT_CALL( *rdbi_ptr.get(), vResReadyAndQuit() ).Times( 0 );
   rdbi_ptr->processProxyHandlerIterator = rdbi_ptr->processProxyHandlerList.end();
   rdbi_ptr->onServiceResponse( service_response );
}

/// Test the ReadByDataElement for DID having multiple dataelement of fixed size and gap after data elements
/// Request shall be accepted and 0x00 need to be padded at the gap while sending a response
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_GapAfterDataElements )
{
   dia::engine::MessageBuffer                                             mb {};
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   ProcessProxyHandlerObj.byteOffset               = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp2" );
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   ProcessProxyHandlerObj.byteOffset               = 2;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement     rdbi( 0x88, processProxyHandlerList, 0x06 );
   std::vector<uint8_t>                                        response_data1 { 0x11, 0x22 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response1( std::move( response_data1 ) );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );

   rdbi.onServiceResponse( service_response1 );

   std::vector<uint8_t>                                   response_data2 { 0x33, 0x44 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response2( std::move( response_data2 ) );

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 9 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 3, 6, _ ) ).Times( 1 );
   EXPECT_CALL( rdbi, vResReadyAndQuit() ).Times( 1 );

   rdbi.onServiceResponse( service_response2 );
}

/// Test the ReadByDataElement for DID having multiple dataelement of fixed size and gap in between data elements
/// Request shall be accepted and 0x00 need to be padded at the gap while sending a response
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_GapBetweenDataElements )
{
   dia::engine::MessageBuffer                                             mb {};
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   ProcessProxyHandlerObj.byteOffset               = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp2" );
   ProcessProxyHandlerObj.minDataElementLength     = 4;
   ProcessProxyHandlerObj.byteOffset               = 4;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement     rdbi( 0x88, processProxyHandlerList, 0x06 );
   std::vector<uint8_t>                                        response_data1 { 0x11, 0x22 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response1( std::move( response_data1 ) );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );

   rdbi.onServiceResponse( service_response1 );

   std::vector<uint8_t>                                   response_data2 { 0x33, 0x44, 0x55, 0x66 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response2( std::move( response_data2 ) );

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 11 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 3, 8, _ ) ).Times( 1 );
   EXPECT_CALL( rdbi, vResReadyAndQuit() ).Times( 1 );

   rdbi.onServiceResponse( service_response2 );
}

/// Test the ReadByDataElement for DID having multiple dataelement of fixed size and gap in between data element as well as after data elements
/// Request shall be accepted and 0x00 need to be padded at the gap while sending a response
TEST_F( ReadByDataElement_UT, ReadByDataElement_onServiceResponseOK_GapBetweenDataElements_AndAfterDataElements )
{
   dia::engine::MessageBuffer                                             mb {};
   std::vector<dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler> processProxyHandlerList;
   dia::vrteplugin::rbdiag::udsservices::ProcessProxyHandler              ProcessProxyHandlerObj;

   ProcessProxyHandlerObj.processProxy             = mpMockUdsServiceHandlerWrapper;
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp1" );
   ProcessProxyHandlerObj.minDataElementLength     = 2;
   ProcessProxyHandlerObj.byteOffset               = 0;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   ProcessProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( "isp2" );
   ProcessProxyHandlerObj.minDataElementLength     = 4;
   ProcessProxyHandlerObj.byteOffset               = 4;
   processProxyHandlerList.push_back( ProcessProxyHandlerObj );
   dia::vrteplugin::rbdiag::udsservices::ReadByDataElement     rdbi( 0x88, processProxyHandlerList, 12 );
   std::vector<uint8_t>                                        response_data1 { 0x11, 0x22 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      service_response1( std::move( response_data1 ) );
   uint8_t                                                     udsMessage[3] = { 0x22, 0xF1, 0x83 };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, _, _ ) ).Times( 1 );
   EXPECT_CALL( *( dia::ukernel::MicroCore::mpInstance ), postEvent( _ ) ).Times( 1 );

   rdbi.onServiceResponse( service_response1 );

   std::vector<uint8_t>                                   response_data2 { 0x33, 0x44, 0x55, 0x66 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response2( std::move( response_data2 ) );

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 15 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 3, 12, _ ) ).Times( 1 );
   EXPECT_CALL( rdbi, vResReadyAndQuit() ).Times( 1 );

   rdbi.onServiceResponse( service_response2 );
}
