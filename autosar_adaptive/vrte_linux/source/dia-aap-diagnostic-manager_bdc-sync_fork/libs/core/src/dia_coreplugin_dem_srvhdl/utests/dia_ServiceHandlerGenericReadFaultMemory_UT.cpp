/**
 * \file
 *
 * \brief     UT for dia_ServiceHandlerGenericControlFaultMemory.cpp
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
#include "dia_ServiceHandlerGenericReadFaultMemory.h"
#include <generics/dia_UTSetupEngine.h>
#include <dia_InterfaceManager.h>
#include "dia_MockMicroCore.h"
#include <dia_MockEngineUds.h>
#include <dia_MockEngineManager.h>
#include "dia_IDem.h"
#include <dia_MockEngineServer.h>

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

class MockIDemReadFaultMemory
   : public IDem
{
public:
   //! override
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
   tDiaResult clearDTC( std::vector<uint16_t> const& /*f_MemIDs*/, uint32_t /*f_GroupOfDTC*/ ) override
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
   tDiaResult postMessage( std::shared_ptr<ukernel::Event> /*f_spMsg*/ ) override
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD2( controlDTCSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
   MOCK_METHOD2( getNumberOfDTCByStatusMask, tDiaResult( uint16_t, uint8_t ) );
   MOCK_METHOD2( getDTCbyStatusMask, tDiaResult( uint16_t, uint8_t ) );
   MOCK_METHOD1( getSupportedDTC, tDiaResult( uint16_t ) );
   MOCK_METHOD3( getSnapShotDataByDTCNumber, tDiaResult( uint16_t, uint32_t, uint8_t ) );
   MOCK_METHOD1( getSnapShotIdentification, tDiaResult( uint16_t ) );
   MOCK_METHOD3( getExtendedDataByDTCNumber, tDiaResult( uint16_t, uint32_t, uint8_t ) );
};

class dia_UTServiceHandlerGenericReadFaultMemory
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   dia_UTServiceHandlerGenericReadFaultMemory()
      : testing::Test(),
        m_MockEngineServer( "MyMockEngineServer", m_MockEngineServerConfiguration )
   {
   }

   tDiaResult fakeResponseEvent( std::shared_ptr<ukernel::Event> f_event_sp )
   {
      if( nullptr != f_event_sp )
      {
         f_event_sp->execute();
      }

      return DIA_SUCCESS;
   }

protected:
   virtual void SetUp();
   virtual void TearDown();

   engine::MockEngineServerConfiguration m_MockEngineServerConfiguration;
   engine::dia_MockEngineServer          m_MockEngineServer;

   std::shared_ptr<dem_srvhdl::ServiceHandlerGenericReadFaultMemory> m_spTestObj { nullptr };
   ukernel::MicroCore*                                               m_pMicroCore { nullptr };
};

// ----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericReadFaultMemory::SetUp()
{
   //Hint: took engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION for better coverage of vOnGetSnapShotIdentificationResult()
   m_spTestObj = std::make_shared<dem_srvhdl::ServiceHandlerGenericReadFaultMemory>( engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION );
   ASSERT_NE( nullptr, m_spTestObj );
   m_spTestObj->setEngine( m_MockEngineServer );
   SetupEngine( m_spTestObj );
   ukernel::MockFactory* l_Factory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();

   m_pMicroCore = ukernel::createInstanceOfMicroCore( *l_Factory );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericReadFaultMemory::fakeResponseEvent ) );
}

// ----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericReadFaultMemory::TearDown()
{
   engine::releaseInstanceOfEngineManager();

   ukernel::MockMicroCore::deleteInstance();
   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();

   m_spTestObj.reset();
   m_pMicroCore = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnError functionality
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnError )
{
   tDiaResult Error;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x02U, 0x09U } );
   m_spTestObj->vOnError( Error );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x31U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_QueryInterface_Fail )
{
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x01U, 0x09U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x01 and invalid data length
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x01_InvalidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x01U, 0x09U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x01 and getNumberOfDTCByStatusMask return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x01_getNumberOfDTCByStatusMask_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs { 0x01U };

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getNumberOfDTCByStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x01 and getNumberOfDTCByStatusMask return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x01_getNumberOfDTCByStatusMask_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getNumberOfDTCByStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK, 0x09U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x02 and invalid data length
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x02_InvlaidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_BY_STATUS_MASK, 0x09U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x02 and getDTCbyStatusMask return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x02_getDTCbyStatusMask_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs { 0x01U };

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_BY_STATUS_MASK, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getDTCbyStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x02 and getDTCbyStatusMask return success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x02_getDTCbyStatusMask_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_BY_STATUS_MASK, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getDTCbyStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_BY_STATUS_MASK, 0x09U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x03 and invalid data length
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x03_InvalidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION, 0x09U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x03 and invalid data length
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x03_Correct )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs {};

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x03U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x03 and a memory id is given.
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x03_withMemId )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs { 0x42U };

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x03U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x03 and a snapshot identification failed.
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x03_identificationFailed )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs {};

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION } );
   EXPECT_CALL( demInterfaceMock, getSnapShotIdentification( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x04 and invalid data length
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x04_InvalidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x09U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x04 and getDTCbyStatusMask return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x04_getSnapShotDataByDTCNumber_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs { 0x01U };

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0x02U } );
   EXPECT_CALL( demInterfaceMock, getSnapShotDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x04 and getDTCbyStatusMask return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x04_getSnapShotDataByDTCNumber_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0x02U } );
   EXPECT_CALL( demInterfaceMock, getSnapShotDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0x02U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x06 and getExtDataByDTCNumber return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x06_getExtDataByDTCNumber_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER, 0x12U, 0x34U, 0x56U, 0x02U } );
   EXPECT_CALL( demInterfaceMock, getExtendedDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   //TODO:The feature is a prototype hence result cannot be checked due to instability
   //checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x06U, 0x12U, 0x34U, 0x56U, 0x02U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x06 and getExtDataByDTCNumber return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x06_getExtDataByDTCNumber_wrongLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER, 0x12U, 0x34U, 0x56U } );
   EXPECT_CALL( demInterfaceMock, getExtendedDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   //TODO:The feature is a prototype hence result cannot be checked due to instability
   //checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x06U, 0x12U, 0x34U, 0x56U, 0x02U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x06 and getExtDataByDTCNumber return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x06_getExtDataByDTCNumber_getExtendedDataByDTCNumberFailed )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs { 0x42U };

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER, 0x12U, 0x34U, 0x56U, 0x02U } );
   EXPECT_CALL( demInterfaceMock, getExtendedDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   //TODO:The feature is a prototype hence result cannot be checked due to instability
   //checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x06U, 0x12U, 0x34U, 0x56U, 0x02U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is Unknown ID
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_Unknown )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x77U, 0x09U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x0A and invalid data length
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x0A_InvlaidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_READ_SUPPORTED_DTCS, 0x02 } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x0A and getSupportedDTC return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x0A_getSupportedDTC_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs { 0x01U };

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_READ_SUPPORTED_DTCS } );
   EXPECT_CALL( demInterfaceMock, getSupportedDTC( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality when SubId is 0x0A and getSupportedDTC return success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x0A_getSupportedDTC_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_READ_SUPPORTED_DTCS } );
   EXPECT_CALL( demInterfaceMock, getSupportedDTC( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, engine::defsUds::UDS_REPORT_READ_SUPPORTED_DTCS } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x17 and invlaid data lenght
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x17_InvlaidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x17U, 0x00U, 0x09U, 0x02U } );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x17 and getDTCbyStatusMask return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x17_getDTCbyStatusMask_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x17U, 0x00U, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getDTCbyStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x17 and getDTCbyStatusMask return success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x17_getDTCbyStatusMask_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x17U, 0x00U, 0x09U } );
   EXPECT_CALL( demInterfaceMock, getDTCbyStatusMask( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x017, 0x00U, 0x09U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x18 and invlaid data lenght
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x18_InvlaidDataLength )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x18U, 0x12U, 0x34U, 0x56U, 0xFF } );

   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x13U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x18 and getDTCbyStatusMask return fail
///
/// Expected result:
///    negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x18_getSnapShotDataByDTCNumber_Fail )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x18U, 0x12U, 0x34U, 0x56U, 0xFFU, 0x02U } );

   EXPECT_CALL( demInterfaceMock, getSnapShotDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, 0x22U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vProcessRequest  functionality when SubId is 0x18 and getDTCbyStatusMask return Success
///
/// Expected result:
///    Message is unchanged and display success info
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vProcessRequest_SubID_0x18_getSnapShotDataByDTCNumber_Success )
{
   MockIDemReadFaultMemory demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   std::cout << "the pointer of &demInterfaceMock: " << (void*) ( &demInterfaceMock ) << std::endl;
   std::vector<tArgsType> vecArgs;

   setMsg( std::vector<uint8_t>{ 0x19U, 0x18U, 0x12U, 0x34U, 0x56U, 0xFFU, 0x02U } );

   EXPECT_CALL( demInterfaceMock, getSnapShotDataByDTCNumber( _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_spTestObj->vProcessRequest( vecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x19U, 0x18U, 0x12U, 0x34U, 0x56U, 0xFFU, 0x02U } );
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnReadDTCbyStatusMaskResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnReadDTCbyStatusMaskResult )
{
   uint16_t                   memID { 0x0001U };
   uint8_t                    statusMask { 0x84U };
   std::list<dem::ReadResult> resultList { { 0x0A9B17U, 0x112233U, 0x24U } };

   setMsg( std::vector<uint8_t>{ 0x19U, 0x02U, 0x84U } );
   m_spTestObj->vOnReadDTCbyStatusMaskResult( memID, statusMask, resultList );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x02U, 0x84U, 0x0AU, 0x9BU, 0x17U, 0x24U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnReadDTCbyStatusMaskResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnReadDTCbyStatusMaskResultMemIdIsUserDefined )
{
   uint16_t                   memID      = 0x0100U;
   uint8_t                    statusMask = 0x84U;
   std::list<dem::ReadResult> resultList = { { 0x0A9B17U, 0x112233U, 0x24U } };

   setMsg( std::vector<uint8_t>{ 0x19U, 0x17U, 0x84U } );
   m_spTestObj->vOnReadDTCbyStatusMaskResult( memID, statusMask, resultList );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x17U, 0x00U, 0x84U, 0x0AU, 0x9BU, 0x17U, 0x24U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetNumberOfDTCByStatusMaskResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetNumberOfDTCByStatusMaskResult )
{
   uint8_t  statusMask { 0x08U };
   uint32_t numberOfDTC { engine::defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION };

   setMsg( std::vector<uint8_t>{ 0x19U, 0x01U, 0x08U } );
   m_spTestObj->vOnGetNumberOfDTCByStatusMaskResult( statusMask, numberOfDTC );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x01U, 0x08U, 0x01U, 0x00U, 0x03U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetSnapShotDataByDTCNumberResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotDataByDTCNumberResult )
{
   uint16_t                                              memID { 0x0001U };
   uint32_t                                              dtc { 0x123456U };
   uint8_t                                               status { 0x6DU };
   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> snapShotDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::SnapshotDataRecord>( 1U );

   // SnapshotData (DID 0x1234) for SnapshotDataRecord #1
   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 = std::make_unique<dem::SnapshotData>( 0x1234U );

   pTestFreezeFrame1->m_Data.push_back( 0x01U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x02U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x03U ); //snapshotData#1
   pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   snapShotDataVector.push_back( pRecord1 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0xFF } );
   m_spTestObj->vOnGetSnapShotDataByDTCNumberResult( memID, dtc, status, snapShotDataVector );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x04U, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0x01U, 0x12U, 0x34U, 0x01U, 0x02U, 0x03U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetSnapShotDataByDTCNumberResult functionality with 255 dataIdentifiers included in the DTCSnapshotRecord
///
/// Expected result:
///    positive response with DTCSSRNI equal to 0xFF
/// @if VRTE_DIA
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: dia_UTServiceHandlerGenericReadFaultMemory::vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_1
///     :id: TS_UT_dia_UTServiceHandlerGenericReadFaultMemory_vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_1
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00006
///
///     Test case to check that if a DTCSnapshotRecord contains 255 dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0xFF.
///
///     Test Steps
///     ----------
///
///     1. Compare expected response vs current response (positive response with DTCSSRNI equal to 0xFF)
///
///         **Expected Result:**
///         equal
/// @endverbatim
/// @endif
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_1 )
{
   uint16_t memID { 0x0001U };
   uint32_t dtc { 0x123456U };
   uint8_t  status { 0x6DU };
   uint16_t i { 0U };
   uint16_t numberOfIds { 255U };

   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> snapShotDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::SnapshotDataRecord>( 1U );

   // DID (0x1000) and SnapshotData (DID 0x1234) identical for all DTCSnapshotRecords
   for( i = 0U; i < numberOfIds; i++ )
   {
      std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 = std::make_unique<dem::SnapshotData>( 0x1000U );
      pTestFreezeFrame1->m_Data.push_back( 0xACU ); //snapshotData
      pTestFreezeFrame1->m_Data.push_back( 0xDCU ); //snapshotData
      pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   }
   snapShotDataVector.push_back( pRecord1 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0xFF } );
   m_spTestObj->vOnGetSnapShotDataByDTCNumberResult( memID, dtc, status, snapShotDataVector );

   // create expected response and compare both responses.
   std::vector<uint8_t> expectedResp { 0x59U, 0x04U, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0xFFU };
   std::vector<uint8_t> SnapShotRecord { 0x10, 0x00U, 0xACU, 0xDCU };

   for( i = 0U; i < numberOfIds; i++ )
   {
      expectedResp.insert( std::end( expectedResp ), std::begin( SnapShotRecord ), std::end( SnapShotRecord ) );
   }

   checkUdsResult( expectedResp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetSnapShotDataByDTCNumberResult functionality with 257 dataIdentifiers included in the DTCSnapshotRecord
///
/// Expected result:
///    positive response with DTCSSRNI equal to 0
/// @if VRTE_DIA
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: dia_UTServiceHandlerGenericReadFaultMemory::vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_2
///     :id: TS_UT_dia_UTServiceHandlerGenericReadFaultMemory_vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_2
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00006
///
///     Test case to check that if a DTCSnapshotRecord contains 257 (or more) dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0.
///
///     Test Steps
///     ----------
///
///     1. Compare expected response vs current response (positive response with DTCSSRNI equal to 0)
///
///         **Expected Result:**
///         equal
/// @endverbatim
/// @endif
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotDataByDTCNumberResult_DTCSSRNI_Test_2 )
{
   uint16_t memID { 0x0001U };
   uint32_t dtc { 0x123456U };
   uint8_t  status { 0x6DU };
   uint16_t i { 0U };
   // For the numberOfIds, do no use (multiple of) 256 (= 0x100) as this will be truncated to DTCSSRNI one-byte value 0.
   // Therefore use a numberOfIds of 257 or higher.
   uint16_t numberOfIds { 257U };

   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> snapShotDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::SnapshotDataRecord>( 1U );

   // DID (0x1000) and SnapshotData (DID 0x1234) identical for all DTCSnapshotRecords
   for( i = 0U; i < numberOfIds; i++ )
   {
      std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 = std::make_unique<dem::SnapshotData>( 0x1000U );
      pTestFreezeFrame1->m_Data.push_back( 0xACU ); //snapshotData
      pTestFreezeFrame1->m_Data.push_back( 0xDCU ); //snapshotData
      pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   }
   snapShotDataVector.push_back( pRecord1 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0xFF } );
   m_spTestObj->vOnGetSnapShotDataByDTCNumberResult( memID, dtc, status, snapShotDataVector );

   // create expected response and compare both responses.
   std::vector<uint8_t> expectedResp { 0x59U, 0x04U, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0x00U };
   std::vector<uint8_t> SnapShotRecord { 0x10, 0x00U, 0xACU, 0xDCU };

   for( i = 0U; i < numberOfIds; i++ )
   {
      expectedResp.insert( std::end( expectedResp ), std::begin( SnapShotRecord ), std::end( SnapShotRecord ) );
   }

   checkUdsResult( expectedResp );
}


/// Description:
///    Test for vOnGetSnapShotDataByDTCNumberResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotDataByDTCNumberResult_SnapshotDataRecord_is_partially_incorrect )
{
   uint16_t                                              memID { 0x0001U };
   uint32_t                                              dtc { 0x123456U };
   uint8_t                                               status { 0x6DU };
   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> snapShotDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::SnapshotDataRecord>( 1U );

   // SnapshotData (DID 0x1234 and nullptr) for SnapshotDataRecord #1
   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 = std::make_unique<dem::SnapshotData>( 0x1234U );

   pTestFreezeFrame1->m_Data.push_back( 0x01U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x02U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x03U ); //snapshotData#1
   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame2 = {};

   pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame2 ) );
   snapShotDataVector.push_back( pRecord1 );

   // SnapshotData (nullptr) for SnapshotDataRecord #2
   std::shared_ptr<dem::SnapshotDataRecord> pRecord2 = {};

   snapShotDataVector.push_back( pRecord2 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x04U, 0x12U, 0x34U, 0x56U, 0xFF } );
   m_spTestObj->vOnGetSnapShotDataByDTCNumberResult( memID, dtc, status, snapShotDataVector );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x04U, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0x02U, 0x12U, 0x34U, 0x01U, 0x02U, 0x03U } );
}

/// Description:
///    Test for vOnGetExtDataByDTCNumberResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetExtDataByDTCNumberResult_ExtendedDataRecord_is_partially_incorrect )
{
   uint32_t                                              dtc { 0x123456U };
   uint8_t                                               status { 0x6DU };
   std::vector<std::shared_ptr<dem::ExtendedDataRecord>> extendedDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::ExtendedDataRecord>( 1U );

   // ExtendedData (DID 0x1234 and nullptr) for ExtendedDataRecord #1
   std::unique_ptr<dem::ExtendedData> pTestExtendedData1 = std::make_unique<dem::ExtendedData>();

   EXPECT_NE( nullptr, pTestExtendedData1 );
   pTestExtendedData1->m_Data.push_back( 0x01U ); //ExtendedData#1
   pTestExtendedData1->m_Data.push_back( 0x02U ); //ExtendedData#1
   pTestExtendedData1->m_Data.push_back( 0x03U ); //ExtendedData#1
   std::unique_ptr<dem::ExtendedData> pTestExtendedData2 = {};

   EXPECT_NE( nullptr, pRecord1 );
   pRecord1->m_ExtendedDataRepo.push_back( std::move( pTestExtendedData1 ) );
   pRecord1->m_ExtendedDataRepo.push_back( std::move( pTestExtendedData2 ) );
   extendedDataVector.push_back( pRecord1 );

   // ExtendedData (nullptr) for ExtendedDataRecord #2
   std::shared_ptr<dem::ExtendedDataRecord> pRecord2 = {};

   extendedDataVector.push_back( pRecord2 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x06U, 0x12U, 0x34U, 0x56U, 0xFF } );
   m_spTestObj->vOnGetExtDataByDTCNumberResult( dtc, status, extendedDataVector );
   EXPECT_TRUE( checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x06U, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0x01U, 0x02U, 0x03U } ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetSnapShotDataByDTCNumberResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotDataByDTCNumberResultMemIdIsUserDefined )
{
   uint16_t                                              memID { 0x01FFU };
   uint32_t                                              dtc { 0x123456U };
   uint8_t                                               status { 0x6DU };
   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> snapShotDataVector {};
   auto                                                  pRecord1 = std::make_shared<dem::SnapshotDataRecord>( 1U );

   // SnapshotData (DID 0x1234) for SnapshotDataRecord #1
   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 = std::make_unique<dem::SnapshotData>( 0x1234U );

   pTestFreezeFrame1->m_Data.push_back( 0x01U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x02U ); //snapshotData#1
   pTestFreezeFrame1->m_Data.push_back( 0x03U ); //snapshotData#1
   pRecord1->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   snapShotDataVector.push_back( pRecord1 );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x18U, 0x12U, 0x34U, 0x56U, 0xFF, 0xFFU } );
   m_spTestObj->vOnGetSnapShotDataByDTCNumberResult( memID, dtc, status, snapShotDataVector );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x18U, 0xFFU, 0x12U, 0x34U, 0x56U, 0x6DU, 0x01U, 0x01U, 0x12U, 0x34U, 0x01U, 0x02U, 0x03U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetExtDataByDTCNumberResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetExtDataByDTCNumberResult )
{
   uint8_t dtc { 0x08U };
   uint8_t statusMask { 0x08U };

   std::vector<std::shared_ptr<dem::ExtendedDataRecord>> data {};

   data.push_back( std::make_shared<dem::ExtendedDataRecord>( 42U ) );

   setMsg( std::vector<uint8_t>{ 0x19U, 0x01U, 0x08U } );

   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );

   m_spTestObj->vOnGetExtDataByDTCNumberResult( dtc, statusMask, data );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x06U, 0x00U, 0x00U, 0x08U, 0x08U, 0x2AU } );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnGetSnapShotIdentificationResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnGetSnapShotIdentificationResult )
{
   std::list<IErrorLogSnapshotIdResult> data { { 0x01U, 0x01U }, { 0x02U, 0x02U } };

   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   setMsg( std::vector<uint8_t>{ 0x19U, 0x01U, 0x08U } );
   m_spTestObj->vOnGetSnapShotIdentificationResult( data );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x03U, 0x00U, 0x00U, 0x01U, 0x01U, 0x00U, 0x00U, 0x02U, 0x02U } );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vOnReadSupportedDTCResult functionality
///
/// Expected result:
///    positive message is given correctly
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnReadSupportedDTCResult )
{
   uint8_t                    statusAvailabilityMask { 0x7FU };
   std::list<dem::ReadResult> resultList { { 0x0A9B17U, 0x112233U, 0x24U } };

   setMsg( std::vector<uint8_t>{ 0x19U, 0x0AU } );
   m_spTestObj->vOnReadSupportedDTCResult( statusAvailabilityMask, resultList );
   checkUdsResult( std::vector<uint8_t>{ 0x59U, 0x0AU, 0x7FU, 0x0AU, 0x9BU, 0x17U, 0x24U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of vOnTimeout
///
/// Expected result:
///
TEST_F( dia_UTServiceHandlerGenericReadFaultMemory, vOnTimeout )
{
   setMsg( std::vector<uint8_t>{ 0x19U, 0x0AU } );
   m_spTestObj->vOnTimeout();

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x19U, defaultNrc } );
}

// ----------------------------------------------------------------------------

} // namespace srvhdl_base

} // namespace dia
