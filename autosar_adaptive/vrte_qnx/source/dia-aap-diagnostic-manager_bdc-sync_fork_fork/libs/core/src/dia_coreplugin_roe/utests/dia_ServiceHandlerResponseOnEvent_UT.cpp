/*!
 * \file       dia_ServiceHandlerResponseOnEvent_UT.cpp
 *
 * \brief      ServiceHandler UTs
 *
 * \details    Unit tests for the ServiceHandlerResponseOnEvent
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers

#define FromProtectedToPublic   UTForServiceHandlerROE
#define protected               public
#include "dia_ServiceHandlerResponseOnEvent.h"
#include "dia_ServiceHandlerUDS.h"
#include "dia_EngineServerConfiguration.h"
#undef protected
#undef FromProtectedToPublic

#define FromPrivateToPublic   UTForServiceHandlerROE
#define private               public
#include "dia_ResponseOnEventManager.h"
#include "dia_ServiceAccessInfo.h"
#include <dia_ServiceDetail.h>
#include <dia_MessageBufferUDSWrapper.h>
#undef private
#undef FromPrivateToPublic

#include <dia_MockEngineManager.h>
#include <dia_MockEngineServer.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockSecurityManager.h>
#include <dia_MockSecurityLevel.h>
#include <dia_MockMessageBuffer.h>
#include "mocks/dia_MockResponseOnEventManager.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class UTServiceHandlerResponseOnEvent
   : public ::testing::Test
{
public:
   UTServiceHandlerResponseOnEvent()
      : testing::Test()
   {
   }

   tDiaResult fakeQueryEngineServer( UID f_uid, dia::engine::EngineServer** f_engine );

   void test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType f_subfunction, tDiaResult f_expectedResult );


protected:
   static bool setQueryEngineServerFailed;
   static bool setServiceRepEmpty;
   static bool setSecurityLevelReturnFalse;

   std::shared_ptr<ServiceHandlerResponseOnEvent>         m_ServiceHandlerROE_sp { nullptr };
   dia::engine::MockEngineManager*                        m_MockEngineManager_p { nullptr };
   std::shared_ptr<engine::dia_MockEngineServer>          m_MockEngineServer_sp { nullptr };
   std::shared_ptr<engine::MockEngineServerConfiguration> m_MockEngineServerConfiguration_sp { nullptr };
   std::shared_ptr<engine::ServiceHandlerUDS>             m_ServiceHandlerUDS { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;
};

bool UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed = false;

bool UTServiceHandlerResponseOnEvent::setServiceRepEmpty = false;

bool UTServiceHandlerResponseOnEvent::setSecurityLevelReturnFalse = false;

constexpr uint8_t DIA_C_ROE_ACCEPTED_STRT = 0x22U;

tDiaResult UTServiceHandlerResponseOnEvent::fakeQueryEngineServer( UID f_uid, dia::engine::EngineServer** f_engine )
{
   (void) f_uid;

   if( UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed )
   {
      return DIA_FAILED;
   }

   *f_engine = m_MockEngineServer_sp.get();

   return DIA_SUCCESS;
}

void UTServiceHandlerResponseOnEvent::test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType f_subfunction, tDiaResult f_expectedResult )
{
   ResponseOnEventEventRequest outRequest {};

   TesterSA const        testerAddress { 0x0767U };
   TesterPriority const  testerPriority { 0x01U };
   EventWindowType const windowTime { EventWindowType::powerWindowTime };

   auto message_sp = std::make_shared<ukernel::Message>();

   // set tester data
   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( testerAddress ) );
   message_sp->setPropertyUInt64( "TesterPriority", static_cast<uint64_t>( testerPriority ) );

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to requested subfunction
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( f_subfunction ) ) );

   // set eventWindowTime to powerWindowTime
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( windowTime ) ) );

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test the expected result
   EXPECT_EQ( f_expectedResult, m_ServiceHandlerROE_sp->buildRequestObject( outRequest ) );

   // verify if the ROE outRequest has been populated with the requested data
   EXPECT_EQ( f_subfunction, outRequest.getType() );
   EXPECT_EQ( testerAddress, outRequest.getRequesterTesterSA() );
   EXPECT_EQ( testerPriority, outRequest.getRequesterPriority() );
   EXPECT_EQ( windowTime, outRequest.getEventWindowTime() );
}

void UTServiceHandlerResponseOnEvent::SetUp()
{
   // Instance of ServiceHandler, our testObj
   m_ServiceHandlerROE_sp = std::make_shared<ServiceHandlerResponseOnEvent>( 0x00U );

   // Instance of MockEngineConfiguration
   m_MockEngineServerConfiguration_sp = std::make_shared<engine::MockEngineServerConfiguration>();

   // set manually EngineServerConfiguration mServiceRep map
   // get session
   std::vector<uint8_t> sessions { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   //get securityLevel
   std::vector<UID> secLevels { 1U };
   //bytes length map
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap {};

   bytesLengthMap.insert( { 0U, std::make_pair( 2U, 20U ) } );

   std::shared_ptr<engine::ServiceAccessInfo> accessInfoItem_sp = std::make_shared<engine::ServiceAccessInfo>( DIA_C_ROE_ACCEPTED_STRT, 1U, sessions, secLevels, bytesLengthMap );

   ASSERT_NE( nullptr, accessInfoItem_sp );

   // set security level
   if( !setSecurityLevelReturnFalse )
   {
      accessInfoItem_sp->setSecurityLevels( { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } );ASSERT_EQ( 2U, accessInfoItem_sp->m_secLevelRep.size() );
   }
   else
   {
      ASSERT_EQ( 1U, accessInfoItem_sp->m_secLevelRep.size() );
   }

   if( !setServiceRepEmpty )
   {
      m_MockEngineServerConfiguration_sp->mServiceRep.insert( { DIA_C_ROE_ACCEPTED_STRT, accessInfoItem_sp } );
   }
   else
   {
      m_MockEngineServerConfiguration_sp->mServiceRep.insert( { 0x00U, accessInfoItem_sp } );
   }

   ASSERT_EQ( 1U, m_MockEngineServerConfiguration_sp->mServiceRep.size() );

   // Instace of MockEngineServer
   m_MockEngineServer_sp = std::make_shared<engine::dia_MockEngineServer>( "MockEngineServer", *m_MockEngineServerConfiguration_sp );

   // GetInstance of MockEngineManager
   m_MockEngineManager_p = static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() );

   EXPECT_CALL( *m_MockEngineManager_p, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<dia::engine::EngineServer**>() ) ).
   WillRepeatedly( Invoke( this, &UTServiceHandlerResponseOnEvent::fakeQueryEngineServer ) );

   // Check if correctly instantiated
   ASSERT_NE( nullptr, m_ServiceHandlerROE_sp );
   ASSERT_NE( nullptr, m_MockEngineServerConfiguration_sp );
   ASSERT_NE( nullptr, m_MockEngineServer_sp );
   ASSERT_NE( nullptr, m_MockEngineManager_p );
}

void UTServiceHandlerResponseOnEvent::TearDown()
{
   testing::Mock::AllowLeak( m_MockEngineManager_p );

   m_ServiceHandlerROE_sp             = nullptr;
   m_MockEngineServerConfiguration_sp = nullptr;
   m_MockEngineServer_sp              = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest stopResponseOnEvent, invalid format
///
/// Expected result:
///    Return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_stopResponseOnEvent_invalid_format )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 0x00U stopResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );

   // set dataLength to DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U ) - 1
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength ).Times( 1 ).WillOnce( Return( 2U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest stopResponseOnEvent, validateStorage -> doNotStoreEvent
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_stopResponseOnEvent_success )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 0x00U stopResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );

   // set dataLength to DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength ).Times( 1 ).WillOnce( Return( 3U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, invalid format
///
/// Expected result:
///    Return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_invalid_format )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 3U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );

   // set dataLength to DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH - 1
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength ).Times( 1 ).WillOnce( Return( 5U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, out of range for validateStorageState
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_validateStorageState_out_of_range )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId (onChange) + validStorageState bit -> 0x43U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1 ).WillOnce( Return( 0x43U ) );

   // set dataLength to DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH ( 6U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength ).Times( 1 ).WillOnce( Return( 6U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, out of range for validateEventTimeWindow
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_validateEventTimeWindow_out_of_range )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 3U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );

   // set dataLength to DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH ( 6U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength ).Times( 1 ).WillOnce( Return( 6U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, success validateEventTimeWindow, out of range validateDID
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_validateEventTimeWindow_success_validateDID_out_of_range )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 3U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );

   // set dataLength to DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH ( 6U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 6U ) );

   // set f_eventWindowTime 2U infiniteTimeToResponse, set did out of range
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 3 ).
   WillOnce( Return( static_cast<uint8_t>( EventWindowType::infiniteTimeToResponse ) ) ).
   WillOnce( Return( 0U ) ).
   WillOnce( Return( 1U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, validateEventTimeWindow success, validateDID success, validateSTRT out of range
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_validateEventTimeWindow_success_validateDID_success_validateSTRT_out_of_range )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   //check the instance of ROE
   ASSERT_NE( nullptr, roeManager_sp );

   // insert a did with minimum and maximum length
   ( void ) roeManager_sp->m_didLength.insert( { 1U, { 1U, 1U } } );

   // set configuration for the did length to be smaller than the maxSupportedDidLength
   roeManager_sp->m_configuration.m_maxSupportedDIDLength = 2U;

   // set u8GetSubServiceId to 3U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );

   // set dataLength to ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH ( 6U ) and set bufferLength
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 2 ).WillOnce( Return( 6U ) ).WillOnce( Return( 5U ) );

   // set f_eventWindowTime 2U infiniteTimeToResponse, set did (msb ( 0U ), lsb ( 1U )) and set invalid sid ( 0U )
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 4 ).WillOnce( Return( 2U ) ).WillOnce( Return( 0U ) ).WillOnce( Return( 1U ) ).WillOnce( Return( 0U ) );

   // set manually the MsgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // check the MsgBuffer
   ASSERT_NE( nullptr, m_ServiceHandlerROE_sp->mpMsgBuffer );

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest onChangeOfDataIdentifier, validateEventTimeWindow success, validateDID success, validateSTRT success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_onChangeOfDataIdentifier_validateEventTimeWindow_success_validateDID_success_validateSTRT_success )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // Security
   auto m_MockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();

   ASSERT_NE( nullptr, ukernel::getInstanceOfInterfaceManager() );

   ASSERT_EQ( DIA_SUCCESS, ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_MockSecurityManager_p, 0x00U ) );

   // get ROEManager
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   //check the instance of ROE
   ASSERT_NE( nullptr, roeManager_sp );

   // insert a did with minimum and maximum length
   ( void ) roeManager_sp->m_didLength.insert( { 1U, { 1U, 1U } } );

   // set configuration for the did length to be smaller than the maxSupportedDidLength
   roeManager_sp->m_configuration.m_maxSupportedDIDLength = 2U;

   // set u8GetSubServiceId to 3U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );

   // set dataLength to 6U for ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH and set bufferLength
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 2 ).WillOnce( Return( 6U ) ).WillOnce( Return( 10U ) );

   // set f_eventWindowTime 2U infiniteTimeToResponse, set did (msb ( 0U ), lsb ( 1U )) valid sid ( 0x22U )
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 4 ).
   WillOnce( Return( 2U ) ).
   WillOnce( Return( 0U ) ).
   WillOnce( Return( 1U ) ).
   WillOnce( Return( DIA_C_ROE_ACCEPTED_STRT ) );

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // set m_buffer_p
   uint8_t byteBuf { 1U };

   mock_MessageBuffer.m_buffer_p = &byteBuf;

   // check m_buffer_p
   ASSERT_NE( nullptr, mock_MessageBuffer.m_buffer_p );

   // set manually the MsgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // check the MsgBuffer
   ASSERT_NE( nullptr, m_ServiceHandlerROE_sp->mpMsgBuffer );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateRequest() );

   m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest startResponseOnEvent, invalid message
///
/// Expected result:
///    Return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_startResponseOnEvent_invalid_message_or_invalid_format )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 5U startResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::startResponseOnEvent ) ) );

   // set eventTimeWindow 0U
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1 ).WillOnce( Return( 0U ) );

   // set message buffer dataLength to 0U
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 0U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest startResponseOnEvent, success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_startResponseOnEvent_success )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 5U startResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::startResponseOnEvent ) ) );

   // set eventTimeWindow 0U
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1 ).WillOnce( Return( 0U ) );

   // set message buffer dataLength to 3U
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 3U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest clearResponseOnEvent, invalid message
///
/// Expected result:
///    Return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_clearResponseOnEvent_invalid_message_or_invalid_format )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 6U clearResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( 6U ) );

   // set eventTimeWindow 0U
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1 ).WillOnce( Return( 0U ) );

   // set message buffer dataLength to 0U
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 0U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest clearResponseOnEvent, success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_clearResponseOnEvent_success )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 6U clearResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( 6U ) );

   // set eventTimeWindow 0U
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1 ).WillOnce( Return( 0U ) );

   // set message buffer dataLength to 3U
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 3U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest Invalid request!
///
/// Expected result:
///    Return DIA_E_SUBFUNCTION_NOT_SUPPORTED

TEST_F( UTServiceHandlerResponseOnEvent, validateRequest_invalid_request )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 6U clearResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( 31U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   EXPECT_EQ( DIA_E_SUBFUNCTION_NOT_SUPPORTED, m_ServiceHandlerROE_sp->validateRequest() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateEventTimeWindow no ROEManager instance
///
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateEventTimeWindow_no_roe_instance )
{
   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;

   EXPECT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // test
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateEventTimeWindow( ResponseOnEventType::onDTCStatusChange, EventWindowType::infiniteTimeToResponse ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateEventTimeWindow, powerWindowTime not allowed with storeEvent
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateEventTimeWindow_reject_request )
{
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   //check roeManager_sp
   EXPECT_NE( nullptr, roeManager_sp );

   // set getStorageState
   roeManager_sp->m_isStoreRequired.exchange( true );

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateEventTimeWindow( ResponseOnEventType::onDTCStatusChange, EventWindowType::powerWindowTime ) );

   releaseInstanceOfResponseOnEventManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateEventTimeWindow - incoming windowTime not supported by configuration
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateEventTimeWindow_rejectRequest_windowTimeNotConfigured )
{
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   //check roeManager_sp
   EXPECT_NE( nullptr, roeManager_sp );

   roeManager_sp->m_configuration.m_isEventWindowTimeConfigured = true;
   roeManager_sp->m_configuration.m_eventWindowTime             = EventWindowType::powerWindowTime;

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateEventTimeWindow( ResponseOnEventType::onChangeOfDataIdentifier, EventWindowType::infiniteTimeToResponse ) );

   releaseInstanceOfResponseOnEventManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateEventTimeWindow do not evaluate eventWindowTime
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateEventTimeWindow_needsValidation_false )
{
   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateEventTimeWindow( ResponseOnEventType::ISOSAEReserved, EventWindowType::infiniteTimeToResponse ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateStorageState session invalid
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateStorageState_check_default_session )
{
   ResponseOnEventTypeWrapper f_requestType { 69U };

   // storeEvent is only allowed in Default session
   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateStorageState( f_requestType ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateStorageState no roe instance
///
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateStorageState_no_roe_instance )
{
   ResponseOnEventTypeWrapper f_requestType { 69U };

   // storeEvent is only allowed in Default session
   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;

   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // test
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateStorageState( f_requestType ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateStorageState powerWindowTime
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateStorageState_finite_window_time )
{
   ResponseOnEventTypeWrapper              f_requestType { 69U };
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );

   roeManager_sp->m_windowTime.exchange( EventWindowType::powerWindowTime );

   // storeEvent is only allowed in Default session
   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // test
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateStorageState( f_requestType ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateStorageState infiniteTimeToResponse
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateStorageState_infinite_window_time )
{
   ResponseOnEventTypeWrapper              f_requestType { 69U };
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );

   roeManager_sp->m_windowTime.exchange( EventWindowType::infiniteTimeToResponse );

   // storeEvent is only allowed in Default session
   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateStorageState( f_requestType ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, checkForDefaultSession no engine manager
///
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, checkForDefaultSession_no_engine_manager )
{
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   ASSERT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   // test
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->checkForDefaultSession() );

   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, checkForDefaultSession EngineServer nullptr
///
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, checkForDefaultSession_no_engine_server )
{
   ASSERT_NE( nullptr, engine::getInstanceOfEngineManager() );

   // set queryEngineServer to return nullptr
   UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed = true;

   // test
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->checkForDefaultSession() );

   UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateDID out of range did
///
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateDID_out_of_range )
{
   // DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MIN
   uint16_t out_of_range_did_min { 0xF200U };

   // DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MAX
   uint16_t out_of_range_did_max { 0xF3FFU };

   // test with min
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateDID( out_of_range_did_min ) );

   // test with max
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateDID( out_of_range_did_max ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateDID no roe instance
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateDID_no_roe_manager )
{
   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;

   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // test
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateDID( 1U ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT invariant
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_invariant )
{
   uint8_t const  sid { 0x21U }; // invariant 1
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 1U };

   // expecting DIA_E_OUT_OF_RANGE, STRT is not accepted
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT no Engine Manager
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_no_engine_manager )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 1U };

   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   ASSERT_EQ( nullptr, engine::getInstanceOfEngineManager() );

   // expecting DIA_E_GENERAL_REJECT, engine manager is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;

   strtBuffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT EngineServer return nullptr
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_no_engine_server )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 1U };

   // set queryEngineServer to return nullptr
   UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed = true;

   // expecting DIA_E_GENERAL_REJECT, engine server is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   UTServiceHandlerResponseOnEvent::setQueryEngineServerFailed = false;

   strtBuffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT - validation of STRT's length fails
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_lengthValidation )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 1U };

   // expecting DIA_E_OUT_OF_RANGE, invalid STRT length
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT - validation of STRT's security levels fails
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_unaccepted_security_levels )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 4U };

   UTServiceHandlerResponseOnEvent::setSecurityLevelReturnFalse = true;

   SetUp();

   auto m_MockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();

   ASSERT_EQ( DIA_SUCCESS, ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_MockSecurityManager_p, 0x00U ) );

   // expecting DIA_E_OUT_OF_RANGE, invalid STRT security levels
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   UTServiceHandlerResponseOnEvent::setSecurityLevelReturnFalse = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT - validation of STRT's session fails
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_session_fail )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { 1U };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 4U };

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );

   // expecting DIA_E_OUT_OF_RANGE, STRT cannot be executed in current session
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT - validation of STRT's suppressPosResponseMessageIndication bit fails
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseIndicationBit_notAllowedForSubfunction )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        strtBuffer[] { DIA_C_ROE_ACCEPTED_STRT, 0x00U, engine::defsUds::DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK, 0x00U };
   uint8_t*       strtBuffer_p = strtBuffer;
   uint32_t const strtBufferLength { 4U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = true;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // expecting DIA_E_OUT_OF_RANGE, suppressPosResponseMessageIndication bit not allowed
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT - validation of STRT succeedes
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_success )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        strtBuffer[] { DIA_C_ROE_ACCEPTED_STRT, 0x00U, 0x00U, 0x00U };
   uint8_t*       strtBuffer_p = strtBuffer;
   uint32_t const strtBufferLength { 4U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = false;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // expecting DIA_SUCCESS, STRT is valid
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//------------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_length - validation of STRT's length fails since engineServer is null
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_length_nullEngineServer )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint32_t const strtBufferLength { 4U };

   // expecting DIA_E_GENERAL_REJECT, engineServer is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT_length( nullptr, sid, strtBufferLength ) );
}

// -------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_length - validation of STRT's length fails because SID is not configured
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_length_sidNotConfigured )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint32_t const strtBufferLength { 4U };

   UTServiceHandlerResponseOnEvent::setServiceRepEmpty = true;

   // force the ServiceRep to contain other SID value and trigger STRT: SID not configured
   SetUp();

   // expecting DIA_E_OUT_OF_RANGE, SID is not configured
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT_length( m_MockEngineServer_sp.get(), sid, strtBufferLength ) );

   UTServiceHandlerResponseOnEvent::setServiceRepEmpty = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_length - validation of STRT's length fails due to invalid length
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_length_invalidLength )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint32_t const strtBufferLength { 1U };

   // expecting DIA_E_OUT_OF_RANGE, invalid STRT length
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT_length( m_MockEngineServer_sp.get(), sid, strtBufferLength ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_length - validation of STRT's length succeedes
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_length_validLength )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint32_t const strtBufferLength { 5U };

   // expecting DIA_SUCCESS, valid STRT length
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT_length( m_MockEngineServer_sp.get(), sid, strtBufferLength ) );
}

//----------------------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_securityLevels - validation of STRT's security levels fails since engineServer is null
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_securityLevels_nullEngineServer )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   // expecting DIA_E_GENERAL_REJECT, engineServer is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT_securityLevels( nullptr, sid ) );
}

//------------------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_securityLevels - validation of STRT's security levels fails because secMgr is null
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_securityLevels_nullSecurityManager )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   auto m_MockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();

   ASSERT_NE( nullptr, ukernel::getInstanceOfInterfaceManager() );

   ASSERT_EQ( DIA_SUCCESS, ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_MockSecurityManager_p, 0x00U ) );

   // expecting DIA_E_GENERAL_REJECT, securityManager is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT_securityLevels( m_MockEngineServer_sp.get(), sid ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_MockSecurityManager_p, 0x00U ) );
}

//----------------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_securityLevels - validation of STRT's security levels fails, access being denied
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_securityLevels_accessDenied )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   UTServiceHandlerResponseOnEvent::setSecurityLevelReturnFalse = true;

   SetUp();

   auto m_MockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();

   ASSERT_EQ( DIA_SUCCESS, ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_MockSecurityManager_p, 0x00U ) );

   // expecting DIA_E_OUT_OF_RANGE, invalid STRT security levels
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT_securityLevels( m_MockEngineServer_sp.get(), sid ) );

   UTServiceHandlerResponseOnEvent::setSecurityLevelReturnFalse = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_securityLevels - validation of STRT's succeedes
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_securityLevels_accessAllowed )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   // expecting DIA_SUCCESS, valid STRT security levels
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT_securityLevels( m_MockEngineServer_sp.get(), sid ) );
}

//-------------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_activeSession - validation of STRT's session fails since engineServer is null
/// Expected result:
///    Return DIA_E_GENERAL_REJECT

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_activeSession_nullEngineServer )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   // expecting DIA_E_GENERAL_REJECT, engineServer is nullptr
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ServiceHandlerROE_sp->validateSTRT_activeSession( nullptr, sid ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_activeSession - validation of STRT's allowed session fails
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_activeSession_notAllowed )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );

   // expecting DIA_E_OUT_OF_RANGE, STRT cannot be executed in current session
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT_activeSession( m_MockEngineServer_sp.get(), sid ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_activeSession - validation of STRT's allowed succeedes
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_activeSession_succeedes )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };

   EXPECT_CALL( *m_MockEngineServer_sp, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   // expecting DIA_SUCCESS, STRT can be executed in current session
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT_activeSession( m_MockEngineServer_sp.get(), sid ) );
}

//------------------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit - validation succeedes since STRT has no subfunction
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit_strtHasNoSubfunction )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 4U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = false;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   // expecting DIA_SUCCESS, STRT has not subfunction
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT_suppressPosResponseBit( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//--------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit - validation fails due to incorrect buffer length
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit_invalidBufferLength )
{
   uint8_t const  sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t        buffer { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t*       strtBuffer_p = &buffer;
   uint32_t const strtBufferLength { 1U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = true;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   // expecting DIA_FAILED, invalid buffer length
   EXPECT_EQ( DIA_FAILED, m_ServiceHandlerROE_sp->validateSTRT_suppressPosResponseBit( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//-------------------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit - validation fails since STRT cannot have the bit set
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit_notAllowed )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t       strtBuffer[] { DIA_C_ROE_ACCEPTED_STRT, 0x00U, engine::defsUds::DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK, 0x00U };
   uint8_t*      strtBuffer_p = strtBuffer;

   uint32_t strtBufferLength { 4U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = true;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   // expecting DIA_FAILED, STRT cannot have the suppressPosResponseMessageIndication bit set
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->validateSTRT_suppressPosResponseBit( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit - validation succedees
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, validateSTRT_suppressPosResponseBit_succeedes )
{
   uint8_t const sid { DIA_C_ROE_ACCEPTED_STRT };
   uint8_t       strtBuffer[] { DIA_C_ROE_ACCEPTED_STRT, 0x00U, 0x00U, 0x00U };
   uint8_t*      strtBuffer_p = strtBuffer;

   uint32_t strtBufferLength { 4U };

   ukernel::ServiceDetailItem serviceDetailItem {};

   serviceDetailItem.hasSubFunction = true;

   ukernel::ServiceDetail::m_ServiceDetailMap_Svc[DIA_C_ROE_ACCEPTED_STRT] = serviceDetailItem;

   // expecting DIA_SUCCESS, suppressPosResponseMessageIndication bit is allowed for the specified STRT
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->validateSTRT_suppressPosResponseBit( sid, strtBuffer_p, strtBufferLength ) );

   strtBuffer_p = nullptr;

   // ERASE EVERYTHING!
   ukernel::ServiceDetail::m_ServiceDetailMap_Svc.clear();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - message is null
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_msg_nullptr )
{
   ResponseOnEventEventRequest outRequest {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   mock_MessageBuffer.m_message_sp = nullptr;

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // expecting DIA_E_OUT_OF_RANGE, message is nullptr in buildRequestObject_commonData()
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->buildRequestObject( outRequest ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - subfunction not supported
/// Expected result:
///    Return DIA_E_SUBFUNCTION_NOT_SUPPORTED

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_unsupportedSubfunction )
{
   // test buildRequestObject for ISOSAEReserved subfunction (i.e. not supported by ROE)
   test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType::ISOSAEReserved, DIA_E_SUBFUNCTION_NOT_SUPPORTED );
}

//----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - successfully build a ROE request: startResponseOnEvent
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_success_startResponseOnEvent )
{
   // test buildRequestObject for startResponseOnEvent subfunction
   test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType::startResponseOnEvent, DIA_SUCCESS );
}

//---------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - successfully build a ROE request: stopResponseOnEvent
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_success_stopResponseOnEvent )
{
   // test buildRequestObject for stopResponseOnEvent subfunction
   test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType::stopResponseOnEvent, DIA_SUCCESS );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - successfully build a ROE request: clearResponseOnEvent
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_success_clearResponseOnEvent )
{
   // test buildRequestObject for clearResponseOnEvent subfunction
   test_buildRequestObject_ROEControlSubfunctions( ResponseOnEventType::clearResponseOnEvent, DIA_SUCCESS );
}

//--------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject - successfully build a ROE request: onChangeOfDataIdentifier
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_success_onChangeOfDataIdentifier )
{
   ResponseOnEventEventRequest outRequest {};

   TesterSA const       testerAddress { 0x0767U };
   TesterPriority const testerPriority { 0x01U };

   ResponseOnEventType const eventType { ResponseOnEventType::onChangeOfDataIdentifier };
   EventWindowType const     windowTime { EventWindowType::powerWindowTime };

   uint8_t const didByte1 { 0xF1U };
   uint8_t const didByte2 { 0x8AU };
   uint8_t const strtID { 0x22U };

   auto message_sp = std::make_shared<ukernel::Message>();

   // set tester data
   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( testerAddress ) );
   message_sp->setPropertyUInt64( "TesterPriority", static_cast<uint64_t>( testerPriority ) );

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to 0x03U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( eventType ) ) );

   // set eventWindowTime, DID byte1, DID byte2, STRT ID
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) )
   .Times( 4U )
   .WillOnce( Return( static_cast<uint8_t>( windowTime ) ) )
   .WillOnce( Return( didByte1 ) )
   .WillOnce( Return( didByte2 ) )
   .WillOnce( Return( strtID ) );

   // strtParametersCount is set to 0
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1U ).WillOnce( Return( 0x06U ) );

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // expecting DIA_SUCCESS, successfully built an internal ROE request for onChangeOfDataIdentifier
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->buildRequestObject( outRequest ) );

   // verify if the ROE outRequest has been populated with the proper data
   EXPECT_EQ( testerAddress, outRequest.getRequesterTesterSA() );
   EXPECT_EQ( testerPriority, outRequest.getRequesterPriority() );
   EXPECT_EQ( eventType, outRequest.getType() );
   EXPECT_EQ( windowTime, outRequest.getEventWindowTime() );
   EXPECT_EQ( didByte1, outRequest.getEventTypeParameter( 0U ) );
   EXPECT_EQ( didByte2, outRequest.getEventTypeParameter( 1U ) );
   EXPECT_EQ( strtID, outRequest.getSTRT().getSID() );
   EXPECT_EQ( 0U, outRequest.getSTRT().getParametersCount() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject_commonData fails - message is null
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_commonData_msg_nullptr )
{
   ResponseOnEventEventRequest outRequest {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set message to nullptr
   mock_MessageBuffer.m_message_sp = nullptr;

   // expecting DIA_E_OUT_OF_RANGE, message is nullptr
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->buildRequestObject_commonData( mock_MessageBuffer, outRequest ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject_commonData fails - no tester address provided
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_commonData_noTesterAddress )
{
   ResponseOnEventEventRequest outRequest {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // expecting DIA_E_OUT_OF_RANGE, could not get the tester address from the message
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->buildRequestObject_commonData( mock_MessageBuffer, outRequest ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject_commonData fails - no tester priority provided
/// Expected result:
///    Return DIA_E_OUT_OF_RANGE

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_commonData_noTesterPriority )
{
   ResponseOnEventEventRequest outRequest {};

   TesterSA const testerAddress { 0x0767U };

   auto message_sp = std::make_shared<ukernel::Message>();

   // set tester priority
   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( testerAddress ) );

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // expecting DIA_E_OUT_OF_RANGE, could not get the tester priority from the message
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_ServiceHandlerROE_sp->buildRequestObject_commonData( mock_MessageBuffer, outRequest ) );
}

//-------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject_commonData succeedes - all required data have been provided
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_commonData_success )
{
   ResponseOnEventEventRequest outRequest {};

   TesterSA const       testerAddress { 0x0767U };
   TesterPriority const testerPriority { 0x01U };

   ResponseOnEventType const eventType { ResponseOnEventType::startResponseOnEvent };
   EventWindowType const     windowTime { EventWindowType::infiniteTimeToResponse };

   auto message_sp = std::make_shared<ukernel::Message>();

   // set tester data
   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( testerAddress ) );
   message_sp->setPropertyUInt64( "TesterPriority", static_cast<uint64_t>( testerPriority ) );

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to startResponseOnEvent
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( eventType ) ) );

   // set eventWindowTime to infiniteTimeToResponse
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( windowTime ) ) );

   // expecting DIA_SUCCESS, common data have been provided as expected
   EXPECT_EQ( DIA_SUCCESS, m_ServiceHandlerROE_sp->buildRequestObject_commonData( mock_MessageBuffer, outRequest ) );

   // verify if the ROE outRequest has been populated with the proper data
   EXPECT_EQ( testerAddress, outRequest.getRequesterTesterSA() );
   EXPECT_EQ( testerPriority, outRequest.getRequesterPriority() );
   EXPECT_EQ( eventType, outRequest.getType() );
   EXPECT_EQ( windowTime, outRequest.getEventWindowTime() );
}

//-------------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test ServiceHandlerResponseOnEvent, buildRequestObject_onChangeOfDataIdentifier succeedes
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTServiceHandlerResponseOnEvent, buildRequestObject_onChangeOfDataIdentifier_success )
{
   ResponseOnEventEventRequest outRequest {};

   uint8_t const didByte1 { 0xF1U };
   uint8_t const didByte2 { 0x92U };
   uint8_t const strtID { 0x22U };
   uint8_t const strtParam1 { 0xF1U };
   uint8_t const strtParam2 { 0x8AU };

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set DID byte1, DID byte2, STRT ID, STRT param1, STRT param2
   EXPECT_CALL( mock_MessageBuffer, getDataU8( _ ) )
   .Times( 5U )
   .WillOnce( Return( didByte1 ) )
   .WillOnce( Return( didByte2 ) )
   .WillOnce( Return( strtID ) )
   .WillOnce( Return( strtParam1 ) )
   .WillOnce( Return( strtParam2 ) );

   // strtParametersCount is set to 2
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1U ).WillOnce( Return( 0x08U ) );

   // build an internal ROE request for onChangeOfDataIdentifier
   m_ServiceHandlerROE_sp->buildRequestObject_onChangeOfDataIdentifier( mock_MessageBuffer, outRequest );

   // verify if the ROE outRequest has been populated with the proper data
   EXPECT_EQ( didByte1, outRequest.getEventTypeParameter( 0U ) );
   EXPECT_EQ( didByte2, outRequest.getEventTypeParameter( 1U ) );
   EXPECT_EQ( strtID, outRequest.getSTRT().getSID() );
   EXPECT_EQ( 2U, outRequest.getSTRT().getParametersCount() );
   EXPECT_EQ( strtParam1, outRequest.getSTRT().getParameter( 0U ) );
   EXPECT_EQ( strtParam2, outRequest.getSTRT().getParameter( 1U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest fail
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, vProcessRequest_invalid_request )
{
   std::vector<tArgsType> args {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to stopResponseOnEvent 0x00U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );

   // set invalid length DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U ) - 1
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 2U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   m_ServiceHandlerROE_sp->vProcessRequest( args );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest no roe instance
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, vProcessRequest_no_roe_instance )
{
   std::vector<tArgsType> args {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to stopResponseOnEvent 0x00U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );

   // valid length DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 3U ) );

   // set no roe instance
   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   m_ServiceHandlerROE_sp->vProcessRequest( args );

   MockResponseOnEventManager::useMockSingleton         = false;
   MockResponseOnEventManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, validateRequest, buildRequestObject failed
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, vProcessRequest_buildRequestObject_failed )
{
   std::vector<tArgsType> args {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to stopResponseOnEvent 0x00U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 1 ).WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );

   // valid length DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 3U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   m_ServiceHandlerROE_sp->vProcessRequest( args );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, vProcessRequest, buildRequestObject succeed, processRequest fail
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, vProcessRequest_processRequest_failed )
{
   std::vector<tArgsType> args {};

   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   // set tester & priority
   message_sp->setPropertyUInt64( "TesterAddress", 1U );
   message_sp->setPropertyUInt64( "TesterPriority", 1U );

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set u8GetSubServiceId to stopResponseOnEvent 0x00U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).Times( 2 ).
   WillOnce( Return( static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) ).
   WillOnce( Return( 0x00U ) );

   // valid length DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH ( 3U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 3U ) );

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   m_ServiceHandlerROE_sp->vProcessRequest( args );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, vProcessRequest succeedes
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, vProcessRequest_success )
{
   std::vector<tArgsType> args {};

   // response message length
   uint32_t const requestLength { 3U };

   TesterSA const            testerAddress { 0x0767U };
   TesterPriority const      testerPriority { 0x01U };
   ResponseOnEventType const eventType { ResponseOnEventType::clearResponseOnEvent };

   auto message_sp = std::make_shared<ukernel::Message>();

   // set tester data
   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( testerAddress ) );
   message_sp->setPropertyUInt64( "TesterPriority", static_cast<uint64_t>( testerPriority ) );

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   mock_MessageBuffer.m_bufferSize = requestLength;
   mock_MessageBuffer.m_buffer_p   = new uint8_t[requestLength] { 0x86U, 0x06U, 0x02 };  // dummy data

   // set u8GetSubServiceId to clearResponseOnEvent 0x06U
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId( false ) ).WillRepeatedly( Return( static_cast<uint8_t>( eventType ) ) );

   // valid length DIA_C_ROE_REQUEST_CLEARRESPONSEONEVENT_LENGTH ( 3U )
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).WillRepeatedly( Return( requestLength ) );

   MockResponseOnEventManager::useMockSingleton = true;
   std::shared_ptr<MockResponseOnEventManager> roeManagerMock_sp { std::dynamic_pointer_cast<MockResponseOnEventManager>( getInstanceOfResponseOnEventManager() ) };

   ASSERT_NE( nullptr, roeManagerMock_sp );

   // instruct the roeManager mock to return success when processRequest() is called
   EXPECT_CALL( *roeManagerMock_sp, processRequest( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // the only check we can do is to verify if vSetPosResp() is called, meaning that sendROEPositiveResponse() was also
   // called (i.e. our request was successfully processed and we sent the positive response to the client)
   EXPECT_CALL( mock_MessageBuffer, vSetPosResp() ).Times( 1U );

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // call the tested method
   m_ServiceHandlerROE_sp->vProcessRequest( args );

   MockResponseOnEventManager::useMockSingleton = false;

   delete[]mock_MessageBuffer.m_buffer_p;
   mock_MessageBuffer.m_buffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, sendROEPositiveResponse, no msgBuffer
/// Expected result:
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, sendROEPositiveResponse_msg_nullptr )
{
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   // set manually the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // test
   m_ServiceHandlerROE_sp->sendROEPositiveResponse();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, sendROEPositiveResponse for onChangeOfDataIdentifier subfunction
/// Expected result: a new byte for numberOfIdentifiedEvents param is added to the response message
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, sendROEPositiveResponse_onChangeOfDataIdentifier )
{
   // response message length
   uint32_t const responseDataLength { 8U };

   // response message data
   uint8_t const posResponseSID { 0xC6U };

   ResponseOnEventType const eventType { ResponseOnEventType::onChangeOfDataIdentifier };
   EventWindowType const     windowTime { EventWindowType::powerWindowTime };

   uint8_t const didByte1 { 0xF1U };
   uint8_t const didByte2 { 0x8AU };
   uint8_t const strtID { 0x22U };
   uint8_t const identifiedEventsByte { 0x00U };

   // build the message buffer
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   mock_MessageBuffer.m_bufferSize = responseDataLength;
   mock_MessageBuffer.m_buffer_p   = new uint8_t[responseDataLength] { posResponseSID, static_cast<uint8_t>( eventType ), static_cast<uint8_t>( windowTime ), didByte1, didByte2, strtID, didByte1, didByte2 };

   // set u8GetSubServiceId to 0x03U onChangeOfDataIdentifier
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( eventType ) ) );

   // set the initial length of the response message
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 2U ).WillOnce( Return( responseDataLength ) ).WillOnce( Return( responseDataLength ) );

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // call the tested method
   m_ServiceHandlerROE_sp->sendROEPositiveResponse();

   // verify that the positive response data has been changed since the numberOfIdentifiedEvents byte is
   // added for all subfunctions different of reportActivatedEvents
   EXPECT_EQ( posResponseSID, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[0U] );
   EXPECT_EQ( eventType, static_cast<ResponseOnEventType>( m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[1U] ) );
   EXPECT_EQ( identifiedEventsByte, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[2U] );
   EXPECT_EQ( windowTime, static_cast<EventWindowType>( m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[3U] ) );
   EXPECT_EQ( didByte1, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[4U] );
   EXPECT_EQ( didByte2, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[5U] );
   EXPECT_EQ( strtID, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[6U] );
   EXPECT_EQ( didByte1, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[7U] );
   EXPECT_EQ( didByte2, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[8U] );

   delete[]mock_MessageBuffer.m_buffer_p;
   mock_MessageBuffer.m_buffer_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ServiceHandlerResponseOnEvent, sendROEPositiveResponse for reportActivatedEvents subfunction
/// Expected result: the initial response message remains unchanged
///    Return (void)

TEST_F( UTServiceHandlerResponseOnEvent, sendROEPositiveResponse_reportActivatedEvents )
{
   // response message length
   uint32_t const responseDataLength { 8U };

   // response message data
   uint8_t const posResponseSID { 0xC6U };

   ResponseOnEventType const eventType { ResponseOnEventType::reportActivatedEvents };
   EventWindowType const     windowTime { EventWindowType::powerWindowTime };

   uint8_t const didByte1 { 0xF1U };
   uint8_t const didByte2 { 0x8AU };
   uint8_t const strtID { 0x22U };

   // build the message buffer
   auto message_sp = std::make_shared<ukernel::Message>();

   engine::MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   engine::MockMessageBuffer mock_MessageBuffer { message_sp, pFuncResponseSend };

   mock_MessageBuffer.m_bufferSize = responseDataLength;
   mock_MessageBuffer.m_buffer_p   = new uint8_t[responseDataLength] { posResponseSID, static_cast<uint8_t>( eventType ), static_cast<uint8_t>( windowTime ), didByte1, didByte2, strtID, didByte1, didByte2 };

   // set u8GetSubServiceId to 0x04U reportActivatedEvents
   EXPECT_CALL( mock_MessageBuffer, u8GetSubServiceId ).Times( 1U ).WillOnce( Return( static_cast<uint8_t>( eventType ) ) );

   // set the initial length of the response message
   EXPECT_CALL( mock_MessageBuffer, u32GetDataLength() ).Times( 2U ).WillOnce( Return( responseDataLength ) ).WillOnce( Return( responseDataLength ) );

   // manually set the msgBuffer
   m_ServiceHandlerROE_sp->mpMsgBuffer = &mock_MessageBuffer;

   // call the tested method
   m_ServiceHandlerROE_sp->sendROEPositiveResponse();

   // verify that the positive response data has not been changed since the numberOfIdentifiedEvents byte shall not
   // be added for the reportActivatedEvents subfunction
   EXPECT_EQ( posResponseSID, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[0U] );
   EXPECT_EQ( eventType, static_cast<ResponseOnEventType>( m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[1U] ) );
   EXPECT_EQ( windowTime, static_cast<EventWindowType>( m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[2U] ) );
   EXPECT_EQ( didByte1, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[3U] );
   EXPECT_EQ( didByte2, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[4U] );
   EXPECT_EQ( strtID, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[5U] );
   EXPECT_EQ( didByte1, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[6U] );
   EXPECT_EQ( didByte2, m_ServiceHandlerROE_sp->mpMsgBuffer->m_buffer_p[7U] );

   delete[]mock_MessageBuffer.m_buffer_p;
   mock_MessageBuffer.m_buffer_p = nullptr;
}

} // roe

} // dia
