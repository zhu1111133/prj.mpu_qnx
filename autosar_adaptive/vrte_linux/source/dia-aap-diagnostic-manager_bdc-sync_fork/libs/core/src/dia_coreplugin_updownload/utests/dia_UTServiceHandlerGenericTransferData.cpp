/*!
 * \file
 *
 * \brief
 *
 * \details     This file contains UnitTests (UT) for the ServiceHandlerGenericTransferData.
 *
 * \component   Diagnostics
 *
 * \ingroup     dia_coreplugin_updownload_UT
 *
 * \copyright   (c) 2014 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include "matchers/SessionEventIdEq.h"
#include <dia_MockEngineServer.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockUpDownloadManager.h>
#include <dia_MockDataset.h>
#include "dia_EngineBodyUDS.h"
#include "dia_MessageBufferUDS.h"
#include "dia_ServiceHandlerGenericTransferData.h"
#include "generics/dia_UTSetupEngine.h"

namespace dia {

namespace updownload {

class dia_TestServiceHandlerGenericTransferData
   : public ServiceHandlerGenericTransferData
{
public:
   dia_TestServiceHandlerGenericTransferData()
   {
   }

   ~dia_TestServiceHandlerGenericTransferData() override
   {
   }

   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override
   {
      ServiceHandlerGenericTransferData::vProcessRequest( vecArgs );
   }

//   virtual tDiaResult validateData ( std::vector<uint8_t>& data ) { return ServiceHandlerGenericTransferData::validateData(data); }
//   virtual tDiaResult checkLength ( uint32_t length, uint32_t minValue, uint32_t maxValue ) { return ServiceHandlerGenericTransferData::checkLength(length,minValue,maxValue); }
};

class dia_UTServiceHandlerGenericTransferData
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

   virtual void checkForNegativeResponse( uint8_t sid, uint8_t nrc, engine::MessageBuffer& msg )
   {
      uint8_t* pResult = msg.u8GetBuffer();

      ASSERT_EQ( 3, msg.u32GetDataLength() );
      ASSERT_EQ( 0x7F, pResult[0] );
      ASSERT_EQ( sid, pResult[1] );
      ASSERT_EQ( nrc, pResult[2] );
   }

protected:
   //dia_MockApplication* mpMockApplication;
   engine::dia_MockEngineServer*                      mpSetupMockEngine;
   engine::MockEngineServerConfiguration*             mpMockConfig;
   std::shared_ptr<ServiceHandlerGenericTransferData> mpTestObj;
   MockUpDownloadManager*                             mpDataDownloadManager;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericTransferData::SetUp()
{
   mpTestObj = std::make_shared<ServiceHandlerGenericTransferData>();
   ASSERT_NE( nullptr, mpTestObj );
   SetupEngine( mpTestObj );

   //mpMockApplication = dia_MockApplication::getInstance();

   MockUpDownloadManager::preventSingletonCreation = false;
   mpDataDownloadManager                           = (MockUpDownloadManager*) getInstanceOfUpDownloadManager();
   EXPECT_NE( (MockUpDownloadManager*) 0, mpDataDownloadManager );

   mpMockConfig = new engine::MockEngineServerConfiguration;

   std::vector<uint8_t> vec;

   vec.push_back( (uint8_t) 0x60 ); //add production session
   mpMockConfig->loadSessions( vec );

   mpSetupMockEngine = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockConfig );

   engine::EngineBodyUDS* pBodyUDS = new engine::EngineBodyUDS( *mpSetupMockEngine );

   if( pBodyUDS )
   {
      // compose concrete engine
      mpSetupMockEngine->setBody( *pBodyUDS );
   }
   mpSetupMockEngine->setup();
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericTransferData::TearDown()
{
   TearDownEngine();

   //dia_MockApplication::deleteInstance();
   releaseInstanceOfUpDownloadManager();
   MockUpDownloadManager::preventSingletonCreation = false;

   delete mpSetupMockEngine;
   mpSetupMockEngine = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericTransferData, DISABLED_vProcessRequest )
{
   std::vector<tArgsType> vecArgs;

   static uint8_t           buffer[13] = { 13, 0x36, 0x01, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9 };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), nullptr );

   (void) mpSetupMockEngine->bAddServiceHandler( mpTestObj );
   // \todo to be clarified: how to setup mockDataSet in a proper way ?
   std::string     datasetName = "MyDataset";
   dia_MockDataset mockDataset( datasetName, 0, 10, 1 );


   EXPECT_CALL( *mpSetupMockEngine, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);
   //EXPECT_CALL(*mpDataDownloadManager, transferData(An<std::vector<uint8_t>&>(),An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_SUCCESS));
   //EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
   EXPECT_CALL( mockDataset, getSize() ).WillRepeatedly( Return( 10 ) );

   mpTestObj->vProcessRequest( vecArgs );

   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 2, msg.u32GetDataLength() );
   ASSERT_EQ( 0x76, pResult[0] );
   ASSERT_EQ( 0x01, pResult[1] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericTransferData, DISABLED_vProcessRequest_ValidationFailed )
{
   std::vector<tArgsType> vecArgs;

   // simulate incoming request using a compression (not supported)
   static uint8_t           buffer[3] = { 3, 0x36, 0x01 };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), nullptr );

   (void) mpSetupMockEngine->bAddServiceHandler( mpTestObj );

   EXPECT_CALL( *mpSetupMockEngine, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);
   //EXPECT_CALL(*mpDataDownloadManager, transferData(An<std::vector<uint8_t>&>(),An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_E_OUT_OF_RANGE)); //Times(0);

   mpTestObj->vProcessRequest( vecArgs );

   checkForNegativeResponse( 0x36, DIA_E_U8_UDS_OUT_OF_RANGE, msg );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericTransferData, DISABLED_vProcessRequest_NoPointerToDownloadManager )
{
   std::vector<tArgsType> vecArgs;

   static uint8_t           buffer[13] = { 13, 0x36, 0x01, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9 };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), nullptr );

   (void) mpSetupMockEngine->bAddServiceHandler( mpTestObj );

   // destroy singleton and prevent recreation
   releaseInstanceOfUpDownloadManager();
   MockUpDownloadManager::preventSingletonCreation = true;

   EXPECT_CALL( *mpSetupMockEngine, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);

   mpTestObj->vProcessRequest( vecArgs );

   checkForNegativeResponse( 0x36, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, msg );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericTransferData, DISABLED_vProcessRequest_transferDataFailed )
{
   std::vector<tArgsType> vecArgs;

   static uint8_t           buffer[13] = { 13, 0x36, 0x01, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9 };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), nullptr );

   (void) mpSetupMockEngine->bAddServiceHandler( mpTestObj );
   // \todo to be clarified: how to setup mockDataSet in a proper way ?
   std::string     datasetName = "MyDataset";
   dia_MockDataset mockDataset( datasetName, 0, 10, 1 );

   EXPECT_CALL( *mpSetupMockEngine, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);
   //EXPECT_CALL(*mpDataDownloadManager, transferData(An<std::vector<uint8_t>&>(),An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_E_CONDITIONS_NOT_CORRECT));
   //EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
   EXPECT_CALL( mockDataset, getSize() ).WillRepeatedly( Return( 10 ) );

   mpTestObj->vProcessRequest( vecArgs );

   checkForNegativeResponse( 0x36, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, msg );
}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_RequestWithoutData)
//{
//   std::vector<tArgsType> vecArgs;
//
//   static uint8_t buffer[3] = { 2, 0x36, 0x01 };
//   engine::MessageBufferUDS msg(&buffer[0],uint16_t(sizeof buffer),0);
//
//   (void) mpSetupMockEngine->bAddServiceHandler(mpTestObj);
//   dia_MockDataset mockDataset;
//
//   EXPECT_CALL(*mpSetupMockEngine, getMessageBuffer()).WillRepeatedly(Return(&msg));
//   EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);
//   EXPECT_CALL(*mpDataDownloadManager, transferData(An<std::vector<uint8_t>&>(),An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_E_OUT_OF_RANGE));
//   EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
//   EXPECT_CALL(mockDataset, getSize()).WillRepeatedly(Return(10));
//
//   mpTestObj->vProcessRequest(vecArgs);
//
//   checkForNegativeResponse(0x36,DIA_E_OUT_OF_RANGE,msg);
////
////   std::vector<uint8_t> requestData;
////   requestData.push_back(0x36);
////   requestData.push_back(0x01);
////
////   // create the test object
////   dia_TestServiceHandlerGenericTransferData testObj;
////
////   ASSERT_EQ(DIA_E_OUT_OF_RANGE,testObj.validateData(requestData));
//}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_InvalidBSN)
//{
//   std::vector<tArgsType> vecArgs;
//
//   static uint8_t buffer[4] = { 3, 0x36, 0x00, 0xD0 };
//   engine::MessageBufferUDS msg(&buffer[0],uint16_t(sizeof buffer),0);
//
//   (void) mpSetupMockEngine->bAddServiceHandler(mpTestObj);
//   dia_MockDataset mockDataset;
//
//   EXPECT_CALL(*mpSetupMockEngine, getMessageBuffer()).WillRepeatedly(Return(&msg));
//   EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);
//   EXPECT_CALL(*mpDataDownloadManager, transferData(An<std::vector<uint8_t>&>(),An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER));
//   EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
//   EXPECT_CALL(mockDataset, getSize()).WillRepeatedly(Return(10));
//
//   mpTestObj->vProcessRequest(vecArgs);
//
//   checkForNegativeResponse(0x36,DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER,msg);
////   std::vector<uint8_t> requestData;
////   requestData.push_back(0x36);
////   requestData.push_back(0x00);
////   requestData.push_back(0xD0);
////
////   // create the test object
////   dia_TestServiceHandlerGenericTransferData testObj;
////
////   ASSERT_EQ(DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER,testObj.validateData(requestData));
//}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_NoPointerToDownloadManager)
//{
//   std::vector<uint8_t> requestData;
//   requestData.push_back(0x36);
//   requestData.push_back(0x01);
//   requestData.push_back(0x01);
//   requestData.push_back(0x02);
//   requestData.push_back(0x03);
//   requestData.push_back(0x04);
//   requestData.push_back(0x05);
//
//   // create the test object
//   dia_TestServiceHandlerGenericTransferData testObj;
//
//   // destroy singleton and prevent recreation
//   releaseInstanceOfUpDownloadManager();
//   MockUpDownloadManager::preventSingletonCreation = true;
//
//   ASSERT_EQ(DIA_E_CONDITIONS_NOT_CORRECT,testObj.validateData(requestData));
//}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_NoDownloadRequestedBefore)
//{
//   std::vector<uint8_t> requestData;
//   requestData.push_back(0x36);
//   requestData.push_back(0x01);
//   requestData.push_back(0x01);
//   requestData.push_back(0x02);
//   requestData.push_back(0x03);
//   requestData.push_back(0x04);
//   requestData.push_back(0x05);
//
//   // create the test object
//   dia_TestServiceHandlerGenericTransferData testObj;
//
//   EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(ReturnNull());
//
//   ASSERT_EQ(DIA_E_SEQUENCE_ERROR,testObj.validateData(requestData));
//}

//-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_DatasetSetNotMatched)
//{
//   std::vector<uint8_t> requestData;
//   requestData.push_back(0x36);
//   requestData.push_back(0x01);
//   requestData.push_back(0x01);
//   requestData.push_back(0x02);
//   requestData.push_back(0x03);
//   requestData.push_back(0x04);
//   requestData.push_back(0x05);
//
//   // create the test object
//   dia_TestServiceHandlerGenericTransferData testObj;
//   dia_MockDataset mockDataset; //("MockDataset",0x01020304,6,0);
//
//   EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
//   EXPECT_CALL(mockDataset, getSize()).WillRepeatedly(Return(6));
//
//   ASSERT_EQ(DIA_E_TRANSFER_DATA_SUSPENDED,testObj.validateData(requestData));
//}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTServiceHandlerGenericTransferData, validateData_OK)
//{
//   std::vector<uint8_t> requestData;
//   requestData.push_back(0x36);
//   requestData.push_back(0x01);
//   requestData.push_back(0x01);
//   requestData.push_back(0x02);
//   requestData.push_back(0x03);
//   requestData.push_back(0x04);
//   requestData.push_back(0x05);
//
//   // create the test object
//   dia_TestServiceHandlerGenericTransferData testObj;
//   dia_MockDataset mockDataset; //("MockDataset",0x01020304,6,0);
//
//   EXPECT_CALL(*mpDataDownloadManager, getRequestedDataset()).WillRepeatedly(Return(&mockDataset));
//   EXPECT_CALL(mockDataset, getSize()).WillRepeatedly(Return(5));
//
//   ASSERT_EQ(DIA_SUCCESS,testObj.validateData(requestData));
//}

} // namespace updownload

} // namespace dia
