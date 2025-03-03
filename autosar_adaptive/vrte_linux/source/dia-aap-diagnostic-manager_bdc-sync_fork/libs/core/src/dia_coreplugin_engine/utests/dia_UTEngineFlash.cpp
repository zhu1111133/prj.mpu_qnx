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
 * \copyright  (c) 2016-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include <gtest/gtest.h>

#include <limits.h>
#include <iostream>

#if 0

#include <dia_defsPlatform.h>
#include <dia_EngineFlash.h>
#include <dia_EngineFlashConfiguration.h>
#include <dia_FactoryPluginPDXFlashing.h>
#include <dia_FileDir.h>

#include <dia_MockEngineFlash.h>
#include <dia_MockEngineFlashConfiguration.h>
#include <dia_MockFactoryPluginPDXFlashing.h>
#include <dia_MockApplication.h>
#include "matchers/SessionEventIdEq.h"

#include <dia_MockEngineManager.h>
#include <dia_MockEngineServer.h>
#include <dia_MockEngineConfigGen3g.h>
#include <dia_MockSession.h>
#include <dia_Mockdia_SessionController.h>
#include <dia_MockConfigManager.h>

//#include "dia_osal_mock.h"
//#include <dia_MockEngineBody.h>
//#include <dia_MockEngineConfiguration.h>
//#include <dia_MockHashCalculator.h>
//#include "matchers/ByteStreamDataEq.h"
//#include "common/framework/engine/dia_Engine.h"

#include <dia_utilities.h>

using namespace ::testing;

//const uint8_t engineName[] = "MyTestEngine";
//
////-----------------------------------------------------------------------------
//
//class dia_MyTestEngine
//   : public Engine
//{
//public:
//   dia_MyTestEngine ( const char* name, EngineBody& body, EngineConfiguration& config ) : Engine(name,body,config) {}
//   dia_MyTestEngine ( const char* name, EngineConfiguration& config ) : Engine(name,config) {}
//
//   bool isSetupDone ( void ) { return (mIsSetupDone == true) ? true : false; }
//};

namespace dia {

namespace engine {

//-----------------------------------------------------------------------------

class UTEngineFlash
   : public ::testing::Test //,
{
public:
   tDiaResult fakeQueryEngineServer( UID id, EngineServer** engine )
   {
      if( ( DIA_UID_ENGINE_CUSTOMER_UDS == id ) && ( mpMockEngineServer ) )
      {
         *engine = mpMockEngineServer;

         return DIA_SUCCESS;
      }
      else
      {
         return DIA_FAILED;
      }
   };

   tDiaResult fakeGetProperty( uint32_t, std::vector<uint8_t>& data )
   {
      DIA_TR_INF( "Entered fakeGetProperty() = '%s'", ukernel::utils::vector2string( mFakePropertyData ).c_str() );
      data = mFakePropertyData;

      return DIA_SUCCESS;
   }

   tDiaResult executeSystemCommand( const std::string& cmdString )
   {
      if( cmdString.empty() )
      {
         return DIA_E_EMPTY_STRING;
      }

      DIA_TR_INF( "  +--> Executing command '%s'", cmdString.c_str() );
      int resultCode = system( cmdString.c_str() );

      if( WIFSIGNALED( resultCode ) && ( ( WTERMSIG( resultCode ) == SIGINT ) || ( WTERMSIG( resultCode ) == SIGQUIT ) ) )
      {
         DIA_TR_INF( "  +--> COMMAND EXECUTION FAILED !!!" );

         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   virtual void setupFlashEngine( void )
   {
      (void) mpEngine->setup();
   }

protected:
   dia_MockApplication*   mpApplication;
   MockEngineManager*     mpMockEngineManager;
   dia_MockConfigManager* mpConfigManager;

   dia_MockSession*           mpMockSession;
   dia_MockSessionController* mpMockSessionController;
   dia_EngineConfigGen3g*     mpMockConfig;
   dia_MockEngineServer*      mpMockEngineServer;

//   dia_HashCalculator* mpHashCalc;
   MockEngineFlash*              mpEngine;
   MockEngineFlashConfiguration* mpEngineConfig;

   std::vector<uint8_t> mFakePropertyData;
};

//-----------------------------------------------------------------------------

void UTEngineFlash::SetUp( void )
{
   dia_MockApplication::useMockSingleton = true;

   mpApplication                       = (dia_MockApplication*) getInstanceOfApplication();
   MockEngineManager::useMockSingleton = true;
   mpMockEngineManager                 = (MockEngineManager*) getInstanceOfEngineManager();
   mpConfigManager                     = (dia_MockConfigManager*) getInstanceOfConfigManager();

   mpMockConfig            = OSAL_NEW dia_MockEngineConfigGen3g();
   mpMockEngineServer      = OSAL_NEW dia_MockEngineServer( DIA_NAME_ENGINE_CUSTOMER_UDS, *mpMockConfig );
   mpMockSessionController = OSAL_NEW dia_MockSessionController( *mpMockEngineServer );
   mpMockSession           = OSAL_NEW dia_MockSession( 0x01, *mpMockEngineServer );

//   mpHashCalc = getInstanceOfHashCalculator();
   dia::MockFactoryPluginPDXFlashing::useMockSingleton = true;
//   dia::FactoryPluginPDXFlashing* pdxFlashingFactory = getInstanceOfFactoryPluginPDXFlashing();
//   if ( pdxFlashingFactory )
//   {
   char folderName1[2000];

   (void) snprintf( folderName1, sizeof( folderName1 ), "/tmp/pdconfig" );
   char folderName2[2000];

   (void) snprintf( folderName2, sizeof( folderName2 ), "/tmp/cddefconfig" );
   dia::FactoryPluginPDXFlashing::addPDXFolder( std::string( folderName1 ) );
   dia::FactoryPluginPDXFlashing::addPDXFolder( std::string( folderName2 ) );
//   }

   DIA_TR_INF( "Setting Start Mode ..." );
   getInstanceOfFactoryPluginPDXFlashing()->setStartMode( false );
   DIA_TR_INF( "Setting Up Flash Engine ..." );
   getInstanceOfFactoryPluginPDXFlashing()->setup();
   DIA_TR_INF( "Getting Flash Engine Configuration ..." );
   mpEngineConfig = (MockEngineFlashConfiguration*) getInstanceOfFactoryPluginPDXFlashing()->getEngineConfiguration(); //->DIA_NEW MockEngineFlashConfiguration("MyTestFlashEngineConfig");
   mpEngine       = (MockEngineFlash*) getInstanceOfFactoryPluginPDXFlashing()->getEngine();                           //DIA_NEW MockEngineFlash("MyTestFlashEngine",*mpEngineConfig);
   DIA_TR_INF( "Engine '%s' ceated.", mpEngine->getName() );

   std::string pathToUT( __FILE__ );
   std::string dirPathToData = pathToUT.substr( 0, pathToUT.find_last_of( "/" ) + 1 );

   dirPathToData += "data";
   std::string pdxFile( "OdxFTest.pdx" );
   std::string pathToTmp( "/tmp" );
   std::string cfgFolderPD( "/tmp/pdconfig" );
   std::string cfgFolderCDDef( "/tmp/cddefconfig" );

//   dia_FileDir dirPD(cfgFolderPD,DIA_EN_FILE_PERMISSION_READ_AND_WRITE);
//   if ( !dirPD.doesExist() )
//   {
   char cmd0[2000];

//    (void) snprintf(cmd1, sizeof(cmd1), "rm -rf %s", cfgFolderPD.c_str());
   (void) snprintf( cmd0, sizeof( cmd0 ), "rm -rf %s", cfgFolderPD.c_str() );
//    DIA_TR_INF("  +--> Creating '%s/pdconfig'",cfgFolderPD.c_str());
   DIA_TR_INF( "  +--> Removing '%s'", cfgFolderPD.c_str() );
   std::string cmdString0( cmd0 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString0 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO REMOVE PDX FOLDER '%s' !!!", cfgFolderPD.c_str() );
//       DIA_TR_INF("  +--> FAILED TO CREATE PDX FOLDER '%s/pdconfig' !!!", dirPathToData.c_str());
   }
//   }

   char cmd1[2000];

//    (void) snprintf(cmd1, sizeof(cmd1), "mkdir %d/pdconfig", dirPathToData.c_str());
   (void) snprintf( cmd1, sizeof( cmd1 ), "mkdir %s", cfgFolderPD.c_str() );
//    DIA_TR_INF("  +--> Creating '%s/pdconfig'",cfgFolderPD.c_str());
   DIA_TR_INF( "  +--> Creating '%s'", cfgFolderPD.c_str() );
   std::string cmdString1( cmd1 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString1 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO CREATE PDX FOLDER '%s' !!!", cfgFolderPD.c_str() );
//       DIA_TR_INF("  +--> FAILED TO CREATE PDX FOLDER '%s/pdconfig' !!!", dirPathToData.c_str());
   }
//   }

   char cmd2[2000];

   (void) snprintf( cmd2, sizeof( cmd2 ), "cp -f %s/%s /tmp/pdconfig", dirPathToData.c_str(), pdxFile.c_str() );
   DIA_TR_INF( "  +--> Copying '%s/%s to /tmp/pdconfig'", dirPathToData.c_str(), pdxFile.c_str() );
   std::string cmdString2( cmd2 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString2 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO MOVE PDX CONTAINER '%s' to /tmp/pdconfig !!!", pdxFile.c_str() );
   }

//   dia_FileDir dirCDDef(cfgFolderCDDef,DIA_EN_FILE_PERMISSION_READ_AND_WRITE);
//   if ( !dirPD.doesExist() )
//   {
   char cmd5[2000];

//    (void) snprintf(cmd1, sizeof(cmd1), "rm -rf %s", cfgFolderPD.c_str());
   (void) snprintf( cmd5, sizeof( cmd5 ), "rm -rf %s", cfgFolderCDDef.c_str() );
//    DIA_TR_INF("  +--> Creating '%s/pdconfig'",cfgFolderPD.c_str());
   DIA_TR_INF( "  +--> Removing '%s'", cfgFolderCDDef.c_str() );
   std::string cmdString5( cmd5 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString5 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO REMOVE PDX FOLDER '%s' !!!", cfgFolderCDDef.c_str() );
//       DIA_TR_INF("  +--> FAILED TO CREATE PDX FOLDER '%s/pdconfig' !!!", dirPathToData.c_str());
   }

   char cmd3[2000];

//    (void) snprintf(cmd3, sizeof(cmd3), "mkdir %s/cddefconfig", dirPathToData.c_str());
//    DIA_TR_INF("  +--> Creating '%s/cddefconfig'",dirPathToData.c_str());
   (void) snprintf( cmd3, sizeof( cmd3 ), "mkdir %s", cfgFolderCDDef.c_str() );
   DIA_TR_INF( "  +--> Creating '%s'", cfgFolderCDDef.c_str() );
   std::string cmdString3( cmd3 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString3 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO CREATE PDX FOLDER '%s/cddefconfig' !!!", dirPathToData.c_str() );
   }
//   }

   char cmd4[2000];

   (void) snprintf( cmd4, sizeof( cmd4 ), "cp -f %s/%s /tmp/cddefconfig", dirPathToData.c_str(), pdxFile.c_str() );
   DIA_TR_INF( "  +--> Copying '%s/%s to /tmp/cddefconfig'", dirPathToData.c_str(), pdxFile.c_str() );
   std::string cmdString4( cmd4 );

   //      std::string cmdString = "rm -f " + pdxFolderName + mPDXContainer; // command used to retrieve the list of shared libraries in the given folder
   if( executeSystemCommand( cmdString4 ) != DIA_SUCCESS )
   {
      DIA_TR_INF( "  +--> FAILED TO MOVE PDX CONTAINER '%s' to /tmp/cddefconfig !!!", pdxFile.c_str() );
   }

//   mFakePropertyData.clear();
//   for ( int i=0; i < dirPathToData.length(); i++ )
//   {
//      mFakePropertyData.push_back(dirPathToData.at(i));
//   }
   mFakePropertyData.clear();

   for( size_t i = 0; i < pathToTmp.length(); ++i )
   {
      mFakePropertyData.push_back( pathToTmp.at( i ) );
   }
}

//-----------------------------------------------------------------------------

void UTEngineFlash::TearDown( void )
{
   delete mpMockSession;
   mpMockSession = nullptr;

   delete mpMockSessionController;
   mpMockSessionController = nullptr;

   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;

   delete mpMockConfig;
   mpMockConfig = nullptr;

   releaseInstanceOfEngineManager();
//   MockEngineManager::preventSingletonCreation = false;
   mpMockEngineManager                 = nullptr;
   MockEngineManager::useMockSingleton = false;

   releaseInstanceOfApplication();
   mpApplication                         = nullptr;
   dia_MockApplication::useMockSingleton = false;

   releaseInstanceOfFactoryPluginPDXFlashing();
   dia::MockFactoryPluginPDXFlashing::useMockSingleton = false;
   dia::FactoryPluginPDXFlashing::clearPDXContent();

   mpEngine       = nullptr;
   mpEngineConfig = nullptr;
}

//-----------------------------------------------------------------------------

//TEST_F(UTEngineFlash, constructor)
//{
//////   const uint8_t engineName[] = { 'M','y','T','e','s','t','E','n','g','i','n','e' };
////   dia_MockEngineConfiguration engineConfig;
////
////   // we want to fake the hash code calculation
////   releaseInstanceOfHashCalculator();
////   dia_MockHashCalculator::useMockSingleton = true;
////   mpHashCalc = getInstanceOfHashCalculator();
////
////   EXPECT_CALL(*((dia_MockHashCalculator*) mpHashCalc), getHashCode(An<const uint8_t*>(),An<uint16_t>() /*ByteStreamDataEq(engineName,12),12)*/)).WillOnce(Return(25));
////
////   dia_MyTestEngine engine((const char*) engineName,engineConfig);
////
////   EXPECT_STREQ((const char*) engineName,engine.getName());
////   EXPECT_EQ(25,engine.getUID());
////   EXPECT_FALSE(engine.isServer());
////   EXPECT_FALSE(engine.isClient());
////   EXPECT_EQ(&engineConfig,&(engine.getConfiguration()));
//////   EXPECT_EQ((MessageBuffer*) 0, engine.getMessageBuffer());
//   EXPECT_STREQ(DIA_NAME_ENGINE_PDXFLASHING_UDS /*"MyTestFlashEngine"*/,mpEngine->getName());
//}

//-----------------------------------------------------------------------------

//TEST_F(UTEngineFlash, setup_ok)
//{
////   dia_MockEngineBody mockEngineBody;
////   dia_MockEngineConfiguration mockEngineConfig;
////   dia_MyTestEngine engine((const char*) engineName,mockEngineBody,mockEngineConfig);
////
////   EXPECT_CALL(mockEngineBody, setup()).WillOnce(Return(DIA_SUCCESS));
//
//   EXPECT_FALSE(mpEngine->isSetupDone());
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->setup());
//   EXPECT_STREQ("Idle",mpEngine->mock_getStateName());
//   EXPECT_TRUE(mpEngine->isSetupDone());
//}

//-----------------------------------------------------------------------------

TEST_F( UTEngineFlash, start )
{
//   dia_MockEngineBody mockEngineBody;
//   dia_MockEngineConfiguration mockEngineConfig;
//   dia_MyTestEngine engine((const char*) engineName,mockEngineConfig);
//   engine.setBody(mockEngineBody);
//
//   EXPECT_CALL(mockEngineBody, setup()).WillOnce(Return(DIA_SUCCESS));
//
//   EXPECT_FALSE(engine.isSetupDone());
//   EXPECT_EQ(DIA_SUCCESS,engine.setup());
//   EXPECT_TRUE(engine.isSetupDone());
   std::vector<tArgsType> args;

   EXPECT_CALL( *mpEngineConfig, getCRCCalculationMode() ).WillRepeatedly( Return( false ) );
//   EXPECT_CALL(*mpConfigManager,getProperty(DIA_PROP_SUPPLIER_PDX_FOLDER,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this,&UTEngineFlash::fakeGetProperty));

//   setupFlashEngine();
   EXPECT_EQ( DIA_SUCCESS, mpEngine->startControl( /*)>mock_startControl(*/ args, false ) );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evStart
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evUnpacked
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evCatalogAvailable

//   getInstanceOfApplication()->postMessage(DIA_NEW EventReqRx(pMsgUDS)); //lint !e429: custodial pointer is freed by after engine has processed the message

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( An<UID>(), An<EngineServer**>() ) ).WillOnce( Invoke( this, &dia::UTEngineFlash::fakeQueryEngineServer ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   EXPECT_CALL( *mpMockEngineServer, getActiveSession() ).WillRepeatedly( Return( mpMockSession ) );

   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evFlashContainerOk

   //////////////////////////////////////////////////////////////////////////////
   // switch session
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t sessionResponse[2] = { 0x50, 0x60 };

   mpEngine->onSessionChangeResponse( sessionResponse, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evProcessed

   //////////////////////////////////////////////////////////////////////////////
   // expected idents
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evExpectedIdent|evWriteDataByID|evDataDownload|evUnknownJob

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t rdbiResponse[19] = { 19, 0x62, 0xC0, 0x08, 'V','I','D','_','1','B','2','3','4','X','2','3','4','5','6' }; //'V','a','r','i','a','n','t','_','I','D' };
   uint8_t rdbiResponse[11] = { 0x62, 0xC0, 0x08, 'O', 'd', 'x', 'F', 'T', 'e', 's', 't' };

   mpEngine->onReadIdentResponse( rdbiResponse, 11, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evResponseReceived

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evProcessingFailed|evProcessed

   //////////////////////////////////////////////////////////////////////////////
   // DataBlocks WDBI
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evWriteDataByID

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t wdbiResponse3050[3] = { 0x6E, 0x30, 0x50 };

   mpEngine->onWDBIResponse( wdbiResponse3050, 3, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evWriteDataByID

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t wdbiResponse3100[3] = { 0x6E, 0x31, 0x00 };

   mpEngine->onWDBIResponse( wdbiResponse3100, 3, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evResponseReceived


//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t wdbiResponse[4] = { 3, 0x6E, 0x31, 0x00 };
//   mpEngine->onWDBIResponse(wdbiResponse,4,0);
   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataDownload

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t downloadResponse[4] = { 0x74, 0x20, 0x02, 0x00 };                                                 // 2 bytes for block length value; 512 bytes per block

   mpEngine->onDownloadResponse( downloadResponse, 4, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evProcessingFailed|evProcessed

   // block #1

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse01[2] = { 0x76, 0x01 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse01, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #2

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse02[2] = { 0x76, 0x02 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse02, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #3

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse03[2] = { 0x76, 0x03 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse03, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #4

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse04[2] = { 0x76, 0x04 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse04, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #5

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse05[2] = { 0x76, 0x05 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse05, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #6

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse06[2] = { 0x76, 0x06 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse06, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #7

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse07[2] = { 0x76, 0x07 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse07, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #8

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferDataResponse08[2] = { 0x76, 0x08 };                                                       // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( transferDataResponse08, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred

   // block #9

//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse09[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse09,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived

   //----

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evDataTransferFailed|evDataTransferred
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t transferExitResponse[1] = { 0x77 };                                                               // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferExitResponse( transferExitResponse, 1, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evProcessingFailed|evProcessed

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDone

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t sessionResponse2[2] = { 0x50, 0x01 };

   mpEngine->onSessionChangeResponse( sessionResponse2, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evProcessed

   //##########################################################################
   // 2nd run
   //##########################################################################

   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evStart
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evUnpacked
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evCatalogAvailable

//   getInstanceOfApplication()->postMessage(DIA_NEW EventReqRx(pMsgUDS)); //lint !e429: custodial pointer is freed by after engine has processed the message

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( An<UID>(), An<EngineServer**>() ) ).WillOnce( Invoke( this, &dia::UTEngineFlash::fakeQueryEngineServer ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   EXPECT_CALL( *mpMockEngineServer, getActiveSession() ).WillRepeatedly( Return( mpMockSession ) );

   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evFlashContainerOk

   //////////////////////////////////////////////////////////////////////////////
   // switch session
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _sessionResponse[2] = { 0x50, 0x60 };

   mpEngine->onSessionChangeResponse( _sessionResponse, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evProcessed

   //////////////////////////////////////////////////////////////////////////////
   // expected idents
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evExpectedIdent|evWriteDataByID|evDataDownload|evUnknownJob

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t rdbiResponse[19] = { 19, 0x62, 0xC0, 0x08, 'V','I','D','_','1','B','2','3','4','X','2','3','4','5','6' }; //'V','a','r','i','a','n','t','_','I','D' };
   uint8_t _rdbiResponse[11] = { 0x62, 0xC0, 0x08, 'O', 'd', 'x', 'F', 'T', 'e', 's', 't' };

   mpEngine->onReadIdentResponse( _rdbiResponse, 11, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evResponseReceived

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evProcessingFailed|evProcessed

   //////////////////////////////////////////////////////////////////////////////
   // DataBlocks WDBI
   //////////////////////////////////////////////////////////////////////////////

   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evWriteDataByID

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _wdbiResponse3050[3] = { 0x6E, 0x30, 0x50 };

   mpEngine->onWDBIResponse( _wdbiResponse3050, 3, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evWriteDataByID

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _wdbiResponse3100[3] = { 0x6E, 0x31, 0x00 };

   mpEngine->onWDBIResponse( _wdbiResponse3100, 3, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evResponseReceived


//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t wdbiResponse[4] = { 3, 0x6E, 0x31, 0x00 };
//   mpEngine->onWDBIResponse(wdbiResponse,4,0);
   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataDownload

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _downloadResponse[4] = { 0x74, 0x20, 0x02, 0x00 };                                                // 2 bytes for block length value; 512 bytes per block

   mpEngine->onDownloadResponse( _downloadResponse, 4, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evProcessingFailed|evProcessed

   // block #1

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse01[2] = { 0x76, 0x01 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse01, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #2

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse02[2] = { 0x76, 0x02 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse02, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #3

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse03[2] = { 0x76, 0x03 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse03, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #4

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse04[2] = { 0x76, 0x04 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse04, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #5

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse05[2] = { 0x76, 0x05 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse05, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #6

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse06[2] = { 0x76, 0x06 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse06, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #7

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse07[2] = { 0x76, 0x07 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse07, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransferFailed|evDataTransferred

   // block #8

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferDataResponse08[2] = { 0x76, 0x08 };                                                      // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferDataResponse( _transferDataResponse08, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred

   // block #9

//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse09[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse09,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived

   //----

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                             // evDataTransferFailed|evDataTransferred
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _transferExitResponse[1] = { 0x77 };                                                              // 2 bytes for block length value; 512 bytes per block

   mpEngine->onTransferExitResponse( _transferExitResponse, 1, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evResponseReceived
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evProcessingFailed|evProcessed

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdReqRx ) ) ).Times( 1 );    //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() );                                                // evDone

   EXPECT_CALL( *mpApplication, postMessage( SessionEventIdEq( DiagSession::enEvIdConfTxOk ) ) ).Times( 1 ); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
   uint8_t _sessionResponse2[2] = { 0x50, 0x01 };

   mpEngine->onSessionChangeResponse( _sessionResponse2, 2, 0 );
   EXPECT_EQ( DIA_SUCCESS, mpEngine->mock_processMessage() ); // evProcessed
}

//-----------------------------------------------------------------------------

//TEST_F(UTEngineFlash, start_withCRCCalculation)
//{
//   std::vector<tArgsType> args;
//
//   EXPECT_CALL(*mpEngineConfig,getCRCCalculationMode()).WillRepeatedly(Return(true));
////   EXPECT_CALL(*mpConfigManager,getProperty(DIA_PROP_SUPPLIER_PDX_FOLDER,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this,&UTEngineFlash::fakeGetProperty));
//
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->startControl(args,false));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evStart
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evUnpacked
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evCatalogAvailable
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//
//   EXPECT_CALL(*mpMockEngineManager, queryEngineServer(An<UID>(), An<EngineServer**>())).WillOnce(Invoke(this, &dia::UTEngineFlash::fakeQueryEngineServer));
//   EXPECT_CALL(*mpMockEngineServer, getSessionController()).WillRepeatedly(Return(mpMockSessionController));
//   EXPECT_CALL(*mpMockEngineServer, getActiveSession()).WillRepeatedly(Return(mpMockSession));
//
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evFlashContainerOk
//
//   //////////////////////////////////////////////////////////////////////////////
//   // switch session
//   //////////////////////////////////////////////////////////////////////////////
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t sessionResponse[2] = { 0x50, 0x60 };
//   mpEngine->onSessionChangeResponse(sessionResponse,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evProcessed
//
//   //////////////////////////////////////////////////////////////////////////////
//   // expected idents
//   //////////////////////////////////////////////////////////////////////////////
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evExpectedIdent|evWriteDataByID|evDataDownload|evUnknownJob
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
////   uint8_t rdbiResponse[19] = { 19, 0x62, 0xC0, 0x08, 'V','I','D','_','1','B','2','3','4','X','2','3','4','5','6' }; //'V','a','r','i','a','n','t','_','I','D' };
//   uint8_t rdbiResponse[11] = { 0x62, 0xC0, 0x08, 'O','d','x','F','T','e','s','t' };
//   mpEngine->onReadIdentResponse(rdbiResponse,11,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evProcessingFailed|evProcessed
//
//   //////////////////////////////////////////////////////////////////////////////
//   // DataBlocks WDBI
//   //////////////////////////////////////////////////////////////////////////////
//
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evWriteDataByID
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t wdbiResponse3050[3] = { 0x6E, 0x30, 0x50 };
//   mpEngine->onWDBIResponse(wdbiResponse3050,3,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evWriteDataByID
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t wdbiResponse3100[3] = { 0x6E, 0x31, 0x00 };
//   mpEngine->onWDBIResponse(wdbiResponse3100,3,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//
//
////   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
////   uint8_t wdbiResponse[4] = { 3, 0x6E, 0x31, 0x00 };
////   mpEngine->onWDBIResponse(wdbiResponse,4,0);
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataDownload
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t downloadResponse[4] = { 0x74, 0x20, 0x02, 0x00 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onDownloadResponse(downloadResponse,4,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evProcessingFailed|evProcessed
//
//   // block #1
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse01[2] = { 0x76, 0x01 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse01,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #2
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse02[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse02,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #3
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse03[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse03,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #4
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse04[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse04,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #5
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse05[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse05,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #6
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse06[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse06,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #7
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse07[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse07,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #8
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse08[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse07,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
//
//   // block #9
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferDataResponse09[2] = { 0x76, 0x02 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferDataResponse(transferDataResponse09,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//
//   //----
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
////   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransferFailed|evDataTransferred
////   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDataTransfer
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t transferExitResponse[1] = { 0x77 }; // 2 bytes for block length value; 512 bytes per block
//   mpEngine->onTransferExitResponse(transferExitResponse,1,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evResponseReceived
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evProcessingFailed|evProcessed
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdReqRx))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evDone
//
//   EXPECT_CALL(*mpApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdConfTxOk))).Times(1); //WillRepeatedly(Invoke(this, &dia_UTMultipleReadDataByIDHandler::storeSessionEvent));
//   uint8_t sessionResponse2[2] = { 0x50, 0x01 };
//   mpEngine->onSessionChangeResponse(sessionResponse2,2,0);
//   EXPECT_EQ(DIA_SUCCESS,mpEngine->mock_processMessage()); // evProcessed
//}

} // namespace engine

} // namespace dia
#endif
