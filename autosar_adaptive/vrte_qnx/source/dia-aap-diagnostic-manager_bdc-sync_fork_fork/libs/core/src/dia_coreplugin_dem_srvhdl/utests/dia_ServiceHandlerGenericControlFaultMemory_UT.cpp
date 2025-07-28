/**
 * \file
 *
 * \brief     UT for dia_SrvHandlerGenericReadFaultMemory.cpp
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <dia_defsUds.h>
#include "dia_ServiceHandlerGenericControlFaultMemory.h"
#include <generics/dia_UTSetupEngine.h>
#include <dia_InterfaceManager.h>
#include <dia_MockMicroCore.h>
#include "dia_IDem.h"
#include <dia_MockEngineManager.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockSessionInfo.h>

namespace dia {

namespace dem_srvhdl {

class MockIDemControlFaultMemory
   : public IDem
{
public:
   //! finalize the DEM
   tDiaResult finalize() override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> /*f_Report*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult clearDTC( std::vector<uint16_t> const& /*f_MemID*/, uint32_t /*f_GroupOfDTC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetStatusByDtc( uint16_t const /*f_MemID*/, uint32_t const /*f_DTC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetStatusByItc( uint16_t const /*f_MemID*/, uint32_t const /*f_ITC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postReadDtcByStatusMask( uint16_t /*memID*/, uint8_t /*statusMask*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postReadNoOfDtcByStatusMask( uint16_t const /*f_MemID*/, uint8_t const /*f_StatusMask*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postReadSupportedDtc( uint16_t /*memID*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postReadDTCFaultDetectionCounter( uint16_t const /*f_memId*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetFdcByDtc( uint32_t /*f_DTC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetFdcByItc( uint32_t /*f_ITC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetSnapShotDataByDtcNumber( uint16_t const /*f_MemID*/, uint32_t const /*f_DTCMaskRecord*/, uint8_t const /*f_DTCSnapshotRecordNumber*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetSnapShotIdentification( uint16_t const /*f_MemID*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postGetExtendedDataByDtcNumber( uint16_t const /*f_MemID*/, uint32_t const /*f_DTCMaskRecord*/, uint8_t const /*f_DTCExtDataRecordNumber*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postEvent( std::shared_ptr<ukernel::Event> /*f_event_sp*/ ) override
   {
      return DIA_SUCCESS;
   }

   tDiaResult postEvent( std::vector<std::shared_ptr<ukernel::Event>> /*f_eventRepo*/ ) override
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD2( postControlDtcSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
};

class ServiceHandlerGenericControlFaultMemoryAdapter
   : public ServiceHandlerGenericControlFaultMemory
{
public:
   ServiceHandlerGenericControlFaultMemoryAdapter( const char* f_name, uint8_t f_sid, uint8_t f_subFunc )
      : ServiceHandlerGenericControlFaultMemory( f_name, f_sid, f_subFunc )
   {
   }

   void setSessionInfo( std::shared_ptr<engine::SessionInfo> f_value_sp )
   {
      m_sessionInfo_sp = f_value_sp;
   }

   void set_m_controlDtcVal( uint8_t const f_value )
   {
      m_controlDtcVal = f_value;
   }
};

class dia_UTServiceHandlerGenericControlFaultMemory
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   virtual void SetUp();
   virtual void TearDown();

public:
   tDiaResult fakeResponseEvent( std::shared_ptr<ukernel::Event> f_event_sp )
   {
      if( nullptr != f_event_sp )
      {
         f_event_sp->execute();
      }

      return DIA_SUCCESS;
   }

   std::shared_ptr<ServiceHandlerGenericControlFaultMemoryAdapter> m_spTestObj { nullptr };
   ukernel::MicroCore*                                             m_pMicroCore { nullptr };
   ukernel::MockFactory*                                           m_Factory { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTServiceHandlerGenericControlFaultMemory::SetUp( void )
{
   m_spTestObj = std::make_shared<ServiceHandlerGenericControlFaultMemoryAdapter>( "TestServiceHandlerGenericControlFaultMemory", 0x85U, 0x01U );

   SetupEngine( m_spTestObj );
   m_Factory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();

   m_pMicroCore = ukernel::createInstanceOfMicroCore( *m_Factory );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericControlFaultMemory::fakeResponseEvent ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTServiceHandlerGenericControlFaultMemory::TearDown( void )
{
   engine::releaseInstanceOfEngineManager();

   ukernel::MockMicroCore::deleteInstance();
   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();

   m_spTestObj.reset();
   m_pMicroCore = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when the request length is invalid
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_InvalidLength )
{
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x13U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when the request content is empty
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DataLength2 )
{
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x22U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when the no present values
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_No_Present_Values )
{
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x31U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when optionParameter is out of range
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_OptionParameter_OutOfRange )
{
   std::vector<tArgsType> vecArgs { 0x010204U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x31U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when subId is DTC_CONTROL_ON and without error
///
/// Expected result:
///    the message keep the same as the request
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DTCControlOn_OK )
{
   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x010203U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   EXPECT_CALL( demInterfaceMock, postControlDtcSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when subId is DTC_CONTROL_OFF and postControlDtcSetting return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DTCControlOFF_ControlDTCSetting_Fail )
{
   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x010203U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x02U, 0x01U, 0x02U, 0x03U } );
   EXPECT_CALL( demInterfaceMock, postControlDtcSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when subId is invalid and postControlDtcSetting return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DTCControlInvalid_ControlDTCSetting_Fail )
{
   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x010203U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x08U } );
   EXPECT_CALL( demInterfaceMock, postControlDtcSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x12U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vOnControlDTCSettingResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnControlDTCSettingResult )
{
   uint8_t DTCStettingType = 0x01U;

   setMsg( std::vector<uint8_t>{ 0x85U, 0x02U, 0x01U, 0x02U, 0x03U } );
   m_spTestObj->vOnControlDTCSettingResult( DTCStettingType );
   checkUdsResult( std::vector<uint8_t>{ 0xC5U, 0x01U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vOnTimeout functionality
///
/// Expected result:
///    increased coverage, no crash
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnTimeout )
{
   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U } );
   m_spTestObj->vOnTimeout();

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { engine::defsUds::DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, defaultNrc } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vOnSessionChanged functionality
///
/// Expected result:
///    increased coverage, no crash
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_NoOperationsBefore )
{
   m_spTestObj->vOnSessionChanged( 1U, 2U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vOnSessionChanged functionality
///
/// Expected result:
///    increased coverage, no crash
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_EngineExisting )
{
   // TODO: m_svcSupported needs to be set to true somehow. Maybe introduce mock function for SessionInfo
   engine::MockEngineServerConfiguration mockEngineServerConfiguration;

   engine::EngineServer* engineServer_p { new engine::dia_MockEngineServer( "MyMockEngineServer", mockEngineServerConfiguration ) };

   m_spTestObj->setEngine( *engineServer_p );

   m_spTestObj->vOnSessionChanged( 1U, 2U );

   delete engineServer_p;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vSendErrorCodeAsNRCViaUDSWorker functionality where EngineManager is nullptr
///
/// Expected result:
///    increased coverage, no crash
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vSendErrorCodeAsNRCViaUDSWorker_EngineManagernullptr )
{
   bool preventSingletonCreation { engine::MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { engine::MockEngineManager::s_settings.m_useMockSingleton };

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   engine::MockEngineManager* mockEngineManager2_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_EQ( nullptr, mockEngineManager2_p );

   m_spTestObj->vSendErrorCodeAsNRCViaUDSWorker( 0x12 );
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = preventSingletonCreation;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vSendPositiveResponseViaUDSWorker functionality where EngineManager is nullptr
///
/// Expected result:
///    increased coverage, no crash
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vSendPositiveResponseViaUDSWorker_EngineManagernullptr )
{
   bool preventSingletonCreation { engine::MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { engine::MockEngineManager::s_settings.m_useMockSingleton };

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   engine::MockEngineManager* mockEngineManager2_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_EQ( nullptr, mockEngineManager2_p );

   std::vector<uint8_t> buffer { 0x0U, 0x1U };

   m_spTestObj->vSendPositiveResponseViaUDSWorker( buffer );
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = preventSingletonCreation;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_queryInterfaceFailed )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_OFF );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_queryInterfaceSuccess )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_OFF );

   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_controlDtcSettingFailed )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_OFF );

   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   EXPECT_CALL( demInterfaceMock, postControlDtcSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_AlreadyEnabledDefaultSession )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_ON );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_AlreadyEnabledProgrammingSession )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_ON );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_NotEnabledProgrammingSession )
{
   auto mockSessionInfo_sp = std::make_shared<engine::MockSessionInfo>( engine::defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING );

   m_spTestObj->setSessionInfo( mockSessionInfo_sp );
   m_spTestObj->set_m_controlDtcVal( DTC_CONTROL_OFF );

   EXPECT_CALL( *mockSessionInfo_sp, set( _, _, _ ) );
   EXPECT_CALL( *mockSessionInfo_sp, getInfoValid() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockSessionInfo_sp, getCurSessionId() ).WillRepeatedly( Return( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
   EXPECT_CALL( *mockSessionInfo_sp, getSvcSupportedInCurSession() ).WillRepeatedly( Return( false ) );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vOnSessionChanged_SessionInfoIsNullptr )
{
   m_spTestObj->setSessionInfo( nullptr );
   m_spTestObj->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

} // namespace srvhdl_base

} // namespace dia
