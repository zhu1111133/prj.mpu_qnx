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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#if 0

#include <gtest/gtest.h>
#include <gmock/gmock.h>  // Brings in Google Mock.

#include <limits.h>
#include <iostream>

#include <common/framework/engine/dia_EngineRunInConfiguration.h>

//-----------------------------------------------------------------------------

class dia_MyTestEngineRunInConfiguration
   : public dia_EngineRunInConfiguration
{
public:
   //! class constructor
   dia_MyTestEngineRunInConfiguration( const char* name, dia_enProtocol protocol = DIA_EN_PROTOCOL_UDS )
      : dia_EngineRunInConfiguration( name, protocol )
   {
   }

   //! class destructor
   ~dia_MyTestEngineRunInConfiguration() override
   {
   }

   virtual tDiaResult mock_validateCommand( const dia_CommandInfoUDS& cmd ) const
   {
      return dia_EngineRunInConfiguration::validateCommand( cmd );
   }
};

//-----------------------------------------------------------------------------

class dia_UTEngineRunInConfiguration
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   dia_MyTestEngineRunInConfiguration* mTestObj;
};

//-----------------------------------------------------------------------------

void dia_UTEngineRunInConfiguration::SetUp( void )
{
   mTestObj = OSAL_NEW dia_MyTestEngineRunInConfiguration( "MyTestRunInConfiguration" );
}

//-------------------------------------------------------------------------

void dia_UTEngineRunInConfiguration::TearDown( void )
{
   OSAL_DELETE mTestObj;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, constructor )
{
   ASSERT_STREQ( "MyTestRunInConfiguration", mTestObj->getName() );
   ASSERT_EQ( DIA_EN_PROTOCOL_UDS, mTestObj->getProtocol() );
   ASSERT_EQ( 0, mTestObj->getServer() );
   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, loadConfigurationFailed_NoEngineUID )
{
   ASSERT_EQ( 0, mTestObj->getServer() );
   ASSERT_EQ( DIA_FAILED, mTestObj->loadConfiguration() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, loadConfigurationFailed_NoCommandsAvailable )
{
   mTestObj->setServer( 1 );
   ASSERT_EQ( 1, mTestObj->getServer() );
   ASSERT_EQ( DIA_FAILED, mTestObj->loadConfiguration() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, loadConfigurationFailed_ok )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );

   mTestObj->setServer( 1 );
   mTestObj->addCommand( cmd );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->loadConfiguration() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_ok )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_nok_invalidSID )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );

   ASSERT_EQ( DIA_FAILED, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_nok_invalidDID_sizeTooLarge )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 5, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );

   ASSERT_EQ( DIA_FAILED, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_nok_invalidPeriodConfiguration_noPeriodSpecified )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID, 0, true );

   ASSERT_EQ( DIA_FAILED, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_nok_invalidTypeSpecification_unknown )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_UNKNOWN );

   ASSERT_EQ( DIA_FAILED, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, validateCommand_nok_invalidTypeSpecification_outOfRange )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_COUNT );

   ASSERT_EQ( DIA_FAILED, mTestObj->mock_validateCommand( cmd ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, addCommand_ok )
{
   dia_CommandInfoUDS cmd( "MyTestCmd", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );

   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addCommand( cmd ) );
   ASSERT_EQ( 1, (int) mTestObj->getCommands().size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, addCommands_ok )
{
   dia_CommandInfoUDS               cmd1( "MyTestCmd1", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );
   dia_CommandInfoUDS               cmd2( "MyTestCmd2", 0x22, 0x5678, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );
   std::vector<dia_CommandInfoUDS*> cmdRep;

   cmdRep.push_back( &cmd1 );
   cmdRep.push_back( &cmd2 );

   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addCommands( cmdRep ) );
   ASSERT_EQ( 2, (int) mTestObj->getCommands().size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, addCommands_nok_arrayHasInvalidCommands )
{
   dia_CommandInfoUDS               cmd1( "MyTestCmd1", 0x22, 0x1234, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID );
   dia_CommandInfoUDS               cmd2( "MyTestCmd2", 0x00, 0x5678, 2, 0, 0, 0, DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID ); // invalid SID
   std::vector<dia_CommandInfoUDS*> cmdRep;

   cmdRep.push_back( &cmd1 );
   cmdRep.push_back( &cmd2 );

   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
   ASSERT_EQ( DIA_FAILED, mTestObj->addCommands( cmdRep ) );
   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInConfiguration, addCommands_nok_arrayWithoutElements )
{
   std::vector<dia_CommandInfoUDS*> cmdRep;

   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
   ASSERT_EQ( DIA_FAILED, mTestObj->addCommands( cmdRep ) );
   ASSERT_EQ( 0, (int) mTestObj->getCommands().size() );
}

////-----------------------------------------------------------------------------
//
//tDiaResult
//dia_EngineRunInConfiguration::addCommands ( std::vector<dia_CommandInfoUDS*> cmds )
//{
//   uint16_t numOfValidCommands = 0;
//
//   std::vector<dia_CommandInfoUDS*>::iterator cmdIter = cmds.begin();
//   for ( ; cmdIter != cmds.end(); cmdIter++ ) {
//      if ( (*cmdIter) && validateCommand(*(*cmdIter)) != DIA_SUCCESS ) break;
//      numOfValidCommands++;
//   }
//
//   if ( numOfValidCommands != mCommands.size() ) return DIA_FAILED;
//
//   // all commands are valid so we can add them to our repository
//   mCommands.insert(mCommands.end(), cmds.begin(), cmds.end());
//   return DIA_SUCCESS;
//}

////-----------------------------------------------------------------------------
//
//enum dia_enCommandTypeUDS
//{
//   DIA_EN_UDS_CMD_TYPE_UNKNOWN = 0,
//   DIA_EN_UDS_CMD_TYPE_COMPOSITE,
//   DIA_EN_UDS_CMD_TYPE_READ_DATA_BY_ID,
//   DIA_EN_UDS_CMD_TYPE_WRITE_DATA_BY_ID,
//   DIA_EN_UDS_CMD_TYPE_ROUTINE_CTRL_TYPE_1,
//   DIA_EN_UDS_CMD_TYPE_ROUTINE_CTRL_TYPE_2,
//   DIA_EN_UDS_CMD_TYPE_IO_CTRL,
//   DIA_EN_UDS_CMD_TYPE_SESSION_CTRL,
//   DIA_EN_UDS_CMD_TYPE_SECURITY_ACCESS,
//   DIA_EN_UDS_CMD_TYPE_ECU_RESET,
//   DIA_EN_UDS_CMD_TYPE_COUNT
//};
//
////-----------------------------------------------------------------------------
//
//struct dia_CommandInfoUDS
//{
//   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR(dia_CommandInfoUDS);
//
//public:
//   dia_CommandInfoUDS ( const char* name, uint8_t sid, uint16_t did, uint8_t data[20], uint16_t len, dia_enCommandTypeUDS cmdType, uint32_t waitTime=0, bool isPeriodic=false, uint32_t period=0, bool runInBackround=false );
//   virtual ~dia_CommandInfoUDS ();
//
//   //! name of the request
//   const char* mName;
//   //! service ID to be used for executing the request
//   uint8_t  mSID;
//   //! data ID to be used for executing the request
//   uint16_t mDID;
//   //! data to be sent along with the request
//   uint8_t* mpData;
//   //! length of data to be sent
//   uint16_t mDataLen;
//   //! classifier for the type of service. might involve special handling within the processor
//   dia_enCommandTypeUDS mType;
//   //! time to wait before the engine shall continue with processing the next command
//   uint32_t mTimeToWaitAfterExecution;
//   //! flag to indicate if the command has to be processed periodically
//   bool mIsPeriodic;
//   //! period in seconds
//   uint32_t mPeriod;
//   //! flag to indicate if the process shall be triggered periodically in the background
//   bool mRunInBackground;
//};
//
////-----------------------------------------------------------------------------
//
//class dia_EngineRunInConfiguration
//   : public dia_EngineControllerConfiguration
//{
//public:
//   //! class constructor
//   dia_EngineRunInConfiguration ( const char* name, dia_enProtocol protocol=DIA_EN_PROTOCOL_UDS );
//   //! class destructor
//   ~dia_EngineRunInConfiguration () override;
//
//   //! compile all configuration items in a way that the configuration can be used by the engine
//   virtual tDiaResult loadConfiguration ( void );
//
//   //!
//   virtual void setServiceProvider ( UID uid ) { mUID = uid; }
//   //!
//   virtual UID getServiceProvider ( void ) const { return mUID; }
//   //!
//   virtual tDiaResult addCommand ( dia_CommandInfoUDS& cmd );
//   //!
//   virtual tDiaResult addCommands ( std::vector<dia_CommandInfoUDS*> cmds );
//   //!
//   virtual const std::vector<dia_CommandInfoUDS*>& getCommands ( void ) const { return mCommands; }
//
//protected:
//   //! deprecated class constructor (no implementation)
//   dia_EngineRunInConfiguration ( void );
//
//protected:
//   //! unique ID of the service provider engine that shall execute the commands
//   UID mUID;
//   //! vector of run in commands (1st command is stored at index 0, etc.)
//   std::vector<dia_CommandInfoUDS*> mCommands;
//};
//
//#endif /* __INCLUDED_DIA_ENGINE_RUN_IN_CONFIGURATION__ */
#endif
