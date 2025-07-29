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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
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
   tDiaResult getStatusByDTC( uint16_t const /*f_MemID*/, uint32_t const /*f_DTC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getStatusByITC( uint16_t const /*f_MemID*/, uint32_t const /*f_ITC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getDTCbyStatusMask( uint16_t /*memID*/, uint8_t /*statusMask*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getNumberOfDTCByStatusMask( uint16_t const /*f_MemID*/, uint8_t const /*f_StatusMask*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getSupportedDTC( uint16_t /*memID*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getFDCByDTC( uint32_t /*f_DTC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getFDCByITC( uint32_t /*f_ITC*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getSnapShotDataByDTCNumber( uint16_t const /*f_MemID*/, uint32_t const /*f_DTCMaskRecord*/, uint8_t const /*f_DTCSnapshotRecordNumber*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getSnapShotIdentification( uint16_t const /*f_MemID*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult getExtendedDataByDTCNumber( uint16_t const /*f_MemID*/, uint32_t const /*f_DTCMaskRecord*/, uint8_t const /*f_DTCExtDataRecordNumber*/ ) override
   {
      return DIA_SUCCESS;
   }

   //! override
   tDiaResult postMessage( std::shared_ptr<ukernel::Event> /*f_spMsg*/ ) override
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD2( controlDTCSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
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

   std::shared_ptr<dem_srvhdl::ServiceHandlerGenericControlFaultMemory> m_spTestObj { nullptr };
   ukernel::MicroCore*                                                  m_pMicroCore { nullptr };
   ukernel::MockFactory*                                                m_Factory { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTServiceHandlerGenericControlFaultMemory::SetUp( void )
{
   m_spTestObj = std::make_shared<dem_srvhdl::ServiceHandlerGenericControlFaultMemory>( "TestServiceHandlerGenericControlFaultMemory", 0x85U, 0x01U );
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
///    Test for vProcessRequest functionality when subId is DTC_CONTROL_ON and withou error
///
/// Expected result:
///    the message keep the same as the request
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DTCControlOn_OK )
{
   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x010203U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   EXPECT_CALL( demInterfaceMock, controlDTCSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x85U, 0x01U, 0x01U, 0x02U, 0x03U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest functionality when subId is DTC_CONTROL_OFF and controlDTCSetting return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericControlFaultMemory, vProcessRequest_DTCControlOFF_ControlDTCSetting_Fail )
{
   MockIDemControlFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x010203U };

   setMsg( std::vector<uint8_t>{ 0x85U, 0x02U, 0x01U, 0x02U, 0x03U } );
   EXPECT_CALL( demInterfaceMock, controlDTCSetting( An<uint8_t>(), An<std::vector<uint32_t>>() ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x85U, 0x22U } );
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

} // namespace srvhdl_base

} // namespace dia
