//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ara/core/promise.h>
#define private   public
#include <SnapshotDataCollectionStrategyVrte.h>
#undef private
#include <dia_DemEventRecord.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataIdentifierProxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataElementProxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>

using ::testing::ReturnRef;
using ::testing::Return;
using ::testing::NiceMock;

using ServiceResponse                = bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using UdsServiceNegativeResponseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager;

class SnapshotDataCollectionStrategyVrte_UT
   : public ::testing::Test
{
public:
   SnapshotDataCollectionStrategyVrte_UT()
   {
      ON_CALL( araComUdsServiceHandlerWrapperManagerMock, getInstanceMock() ).WillByDefault( ReturnRef( araComUdsServiceHandlerWrapperManagerMock ) );
   }

   NiceMock<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager> araComUdsServiceHandlerWrapperManagerMock;
};

// Test that the singleton instance has not been created before calling the method getInstance
TEST_F( SnapshotDataCollectionStrategyVrte_UT, testGetInstance )
{
   ASSERT_DEATH( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), "SnapshotDataCollectionStrategyVrte object not initialized" );
}

// Test method SnapshotDataCollectionStrategyVrte::createInstance by mocking the DiaVrtepluginRbdiagUdsservices class and checking if the instance is created
TEST_F( SnapshotDataCollectionStrategyVrte_UT, testCreateInstance )
{
   auto diaVrtepluginDem_sp = std::make_shared<ARADIAGDFlatBuffer::DiaVrtepluginDem>();

   dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_sp );
   //test that the singleton instance has been created
   ASSERT_NE( nullptr, dia::dem::SnapshotDataCollectionStrategyVrte::getInstance() );
}

// Test method SnapshotDataCollectionStrategyVrte::getInstance by checking if the instance is created before calling the method getInstance
TEST_F( SnapshotDataCollectionStrategyVrte_UT, testGetInstanceAfterCreateInstance )
{
   //test that the singleton instance has been created
   ASSERT_NE( nullptr, dia::dem::SnapshotDataCollectionStrategyVrte::getInstance() );
}

//Test that the method collectSnapshotData returns DIA_FAILED
TEST_F( SnapshotDataCollectionStrategyVrte_UT, testcollectSnapshotDataCalled )
{
   dia::dem::EventRecord                                    f_EventRecord;
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_pRecords;
   auto                                                     result = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->collectSnapshotData( f_EventRecord, f_pRecords );

   ASSERT_EQ( dia::DIA_FAILED, result );
}

// Test that the singleton instance has not been created again when calling the method createInstance twice
TEST_F( SnapshotDataCollectionStrategyVrte_UT, testCreateInstanceCalledTwice )
{
   auto diaVrtepluginDem_sp = std::make_shared<ARADIAGDFlatBuffer::DiaVrtepluginDem>();
   auto instancePointer1    = dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_sp );

   //check that the singleton instance has not been created again
   ASSERT_EQ( instancePointer1, dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp );
}

// Test when there is at least one pointer to data identifier in the flatbuffer
TEST_F( SnapshotDataCollectionStrategyVrte_UT, readDataByIdentifiers_NotNull )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                         service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*> dataElems; // a vector of pointers to ReadDataByIdentifier
   ARADIAGDFlatBuffer::SnapshotDataDid                                          dataElem;

   EXPECT_CALL( service, snapshotDataDids ).WillOnce( Return( &dataElems ) );// readDataByIdentifiers returns a pointer to our vector with 0 elements
   dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   //check that map dataIdentifierProxyMap is empty because there is no pointer to data identifier in the flatbuffer
   ASSERT_EQ( 0, dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->m_dataIdentifierProxyMap.size() );
}

// Test when there is at least one pointer to data identifier in the flatbuffer but that pointer is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataIdentifier_nullptr )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                         service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*> dataElems; // a vector of pointers to ReadDataByIdentifier
   ARADIAGDFlatBuffer::SnapshotDataDid                                          dataElem;

   dataElems.push_back( nullptr ); // add a nullptr to the vector
   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataDids ).WillOnce( Return( &dataElems ) );// readDataByIdentifiers returns a pointer to our vector with 1 element
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   },
      "SnapshotDataCollectionStrategyVrte Invalid configuration: dataIdentifier or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when rbdiagProcessIdentifier for a data identifier is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, rbdiagProcessIdentifier_nullptr )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                         service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*> dataElems; // a vector of pointers to ReadDataByIdentifier
   ARADIAGDFlatBuffer::SnapshotDataDid                                          dataIdentifier;

   dataElems.push_back( &dataIdentifier ); // add a pointer to dataElem to the vector
   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataDids ).WillOnce( Return( &dataElems ) );// readDataByIdentifiers returns a pointer to our vector with 1 element
      EXPECT_CALL( dataIdentifier, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   },
      "SnapshotDataCollectionStrategyVrte Invalid configuration: dataIdentifier or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when rbdiagInstanceSpecifier for a data identifier is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, rbdiagInstanceSpecifier_nullptr )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                         service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*> dataElems; // a vector of pointers to ReadDataByIdentifier
   ARADIAGDFlatBuffer::SnapshotDataDid                                          dataIdentifier;

   ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );

   dataElems.push_back( &dataIdentifier ); // add a pointer to dataElem to the vector
   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataDids ).WillOnce( Return( &dataElems ) );// readDataByIdentifiers returns a pointer to our vector with 1 element
      EXPECT_CALL( dataIdentifier, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processId ) );
      EXPECT_CALL( dataIdentifier, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   },
      "SnapshotDataCollectionStrategyVrte Invalid configuration: dataIdentifier or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test that when snapshotDataElements returns nullptr the map dataIdentifierProxyMap is empty
TEST_F( SnapshotDataCollectionStrategyVrte_UT, snapshotDataElements_Nullptr )
{
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem service;

   EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( nullptr ) ); // snapshotDataElements returns a pointer to our vector with 0 elements
   dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );    // this will create a new instance of SnapshotDataCollectionStrategyVrte with its map dataIdentifierProxyMap empty
   // check that the map dataIdentifierProxyMap is empty
   ASSERT_EQ( 0, dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->m_dataIdentifierProxyMap.size() );
}

// Test that when snapshotDataElements is not nullptr but has an element who is nullptr the the ara core abort is called
TEST_F( SnapshotDataCollectionStrategyVrte_UT, snapshotDataElements_NotNullButElementNullptr )
{
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                           service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*> dataElems;   // a vector of pointers to ReadDataByElement
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem;

   dataElems.push_back( nullptr ); // add a nullptr to the vector
   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( &dataElems ) ); // snapshotDataElements returns a pointer to our vector with 1 element who is nullptr
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   },
      "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement is not configured." );
}

// Test when a data element has a non empty vector of pointers to data parameters but one of the data parameters is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataParameters )
{
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                           service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*> dataElems;   // a vector of pointers to ReadDataByElement
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem1;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*>                          dataParameterVector;
   ARADIAGDFlatBuffer::DataParameter                                              dataParameter1;
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem2;

   dataParameterVector.push_back( &dataParameter1 );
   dataParameterVector.push_back( nullptr ); // add a nullptr to the vector

   dataElems.push_back( &dataElem1 );        // add a pointer to dataElem1 to the vector
   dataElems.push_back( &dataElem2 );        // add a pointer to dataElem2 to the vector

   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( &dataElems ) ); // snapshotDataElements returns a pointer to our vector with 2 elements who are not nullptr
      //add expected calls on dataElem1 methods
      EXPECT_CALL( dataElem1, dataIdentifier() ).Times( 1 ).WillOnce( Return( 888 ) );
      EXPECT_CALL( dataElem1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem1, dataParameters() ).Times( 1 ).WillOnce( Return( nullptr ) ); //there can  be data elements without data parameters
      //add expected calls on dataElem2 methods
      EXPECT_CALL( dataElem2, dataIdentifier() ).Times( 1 ).WillOnce( Return( 999 ) );
      EXPECT_CALL( dataElem2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem2, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVector ) );

      //add expect call on dataElem1 rbdiagProcessIdentifier and rbdiagInstanceSpecifier methods
      ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );
      ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   }, "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when a data element has parameters but the rbdiagProcessIdentifier for a data parameter is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataParameters_rbdiagProcessIdentifier_nullptr )
{
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                           service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*> dataElems;   // a vector of pointers to ReadDataByElement
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem1;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*>                          dataParameterVector;
   ARADIAGDFlatBuffer::DataParameter                                              dataParameter1;
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem2;

   dataParameterVector.push_back( &dataParameter1 );

   dataElems.push_back( &dataElem1 );                                           // add a pointer to dataElem1 to the vector
   dataElems.push_back( &dataElem2 );                                           // add a pointer to dataElem2 to the vector

   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( &dataElems ) ); // snapshotDataElements returns a pointer to our vector with 2 elements who are not nullptr
      //add expected calls on dataElem1 methods
      EXPECT_CALL( dataElem1, dataIdentifier() ).Times( 1 ).WillOnce( Return( 888 ) );
      EXPECT_CALL( dataElem1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem1, dataParameters() ).Times( 1 ).WillOnce( Return( nullptr ) ); //there can  be data elements without data parameters
      //add expected calls on dataElem2 methods
      EXPECT_CALL( dataElem2, dataIdentifier() ).Times( 1 ).WillOnce( Return( 999 ) );
      EXPECT_CALL( dataElem2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem2, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVector ) );

      //add expect call on dataElem1 rbdiagProcessIdentifier and rbdiagInstanceSpecifier methods
      ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );
      EXPECT_CALL( dataParameter1, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   }, "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when a data element has parameters but the rbdiagInstanceSpecifier for a data parameter is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataParameters_rbdiagInstanceSpecifier_nullptr )
{
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                           service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*> dataElems;   // a vector of pointers to ReadDataByElement
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem1;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*>                          dataParameterVector;
   ARADIAGDFlatBuffer::DataParameter                                              dataParameter1;
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem2;

   dataParameterVector.push_back( &dataParameter1 );

   dataElems.push_back( &dataElem1 );                                           // add a pointer to dataElem1 to the vector
   dataElems.push_back( &dataElem2 );                                           // add a pointer to dataElem2 to the vector

   EXPECT_DEATH(
   {
      EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( &dataElems ) ); // snapshotDataElements returns a pointer to our vector with 2 elements who are not nullptr

      EXPECT_CALL( dataElem1, dataIdentifier() ).Times( 1 ).WillOnce( Return( 888 ) );
      EXPECT_CALL( dataElem1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem1, dataParameters() ).Times( 1 ).WillOnce( Return( nullptr ) ); //there can  be data elements without data parameters

      EXPECT_CALL( dataElem2, dataIdentifier() ).Times( 1 ).WillOnce( Return( 999 ) );
      EXPECT_CALL( dataElem2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( dataElem2, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVector ) );

      ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );
      ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );
      EXPECT_CALL( dataParameter1, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processId ) );
      EXPECT_CALL( dataParameter1, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   }, "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when a data element has parameters and all of them are valid
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataParameters_valid )
{
// snapshotDataElements() -- Returns pointer to dataElems
// |
// |----> dataElems (Vector<ReadDataByElement*>)
//       |
//       |--[0]--> dataElem1 (ARADIAGDFlatBuffer::ReadDataByElement)
//       |     |
//       |     |----> dataIdentifier() -- Returns 888
//       |     |----> maxResponseLength() -- Returns 57
//       |     |----> dataParameters() -- Returns nullptr
//       |
//       |--[1]--> dataElem2 (ARADIAGDFlatBuffer::ReadDataByElement)
//          |
//          |----> dataIdentifier() -- Returns 999
//          |----> maxResponseLength() -- Returns 56
//          |----> dataParameters() -- Returns pointer to dataParameterVector
//                |
//                |----> dataParameterVector (ara::core::Vector<DataParameter*>)
//                   |
//                   |--[0]--> dataParameter1 (ARADIAGDFlatBuffer::DataParameter)
//                         |
//                         |----> rbdiagProcessIdentifier() -- Returns "PROCESS1"
//                         |----> rbdiagInstanceSpecifier() -- Returns "INSTANCE1"
//                         |----> byteOffset() -- Returns 22
//                         |----> minDataElementLength() -- Returns 4

   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp.reset();
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   dia::vrte::rbdiag::diagnosticservices::DataElementProxyMock                    mockProxy;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                           service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*> dataElems;   // a vector of pointers to ReadDataByElement
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem1;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*>                          dataParameterVector;
   ARADIAGDFlatBuffer::DataParameter                                              dataParameter1;
   ARADIAGDFlatBuffer::ReadDataByElement                                          dataElem2;

   dataParameterVector.push_back( &dataParameter1 );

   dataElems.push_back( &dataElem1 );                                             // add a pointer to dataElem1 to the vector
   dataElems.push_back( &dataElem2 );                                             // add a pointer to dataElem2 to the vector

   EXPECT_CALL( service, snapshotDataElements ).WillOnce( Return( &dataElems ) ); // snapshotDataElements returns a pointer to our vector with 2 non null elements

   EXPECT_CALL( dataElem1, dataIdentifier() ).Times( 1 ).WillOnce( Return( 888 ) );
   EXPECT_CALL( dataElem1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 57 ) );
   EXPECT_CALL( dataElem1, dataParameters() ).Times( 1 ).WillOnce( Return( nullptr ) ); //there can  be data elements without data parameters

   EXPECT_CALL( dataElem2, dataIdentifier() ).Times( 1 ).WillOnce( Return( 999 ) );
   EXPECT_CALL( dataElem2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 56 ) );
   EXPECT_CALL( dataElem2, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVector ) );

   ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( dataParameter1, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processId ) );         // two time call because we call it in the if check for nullptr
   EXPECT_CALL( dataParameter1, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) ); //two time call because we call it in the if check for nullptr

   EXPECT_CALL( dataParameter1, byteOffset() ).Times( 1 ).WillOnce( Return( 22 ) );
   EXPECT_CALL( dataParameter1, minDataElementLength() ).Times( 1 ).WillOnce( Return( 4 ) );


   EXPECT_CALL( mockProxy, constructor( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Invoke( [&processId]( std::vector<dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler> processProxyHandlerLst, uint32_t maxResponseLength )
   {
      ASSERT_EQ( 1, processProxyHandlerLst.size() );
      ASSERT_EQ( "INSTANCE1", processProxyHandlerLst[0].araDiagInstanceSpecifier );
      ASSERT_EQ( processProxyHandlerLst[0].processProxy, nullptr );
      ASSERT_EQ( 22, processProxyHandlerLst[0].byteOffset );
      ASSERT_EQ( 4, processProxyHandlerLst[0].minDataElementLength );
      ASSERT_EQ( 56, maxResponseLength );

      return;
   } ) );

   auto inst = dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );

   //check that the map dataIdentifierProxyMap is not empty and has the did as the key 999
   ASSERT_NE( inst->m_dataIdentifierProxyMap.end(), inst->m_dataIdentifierProxyMap.find( 999 ) );
   //check that the map dataIdentifierProxyMap is not empty and doesnt have the did as the key 888 because the data element has no data parameters
   ASSERT_EQ( inst->m_dataIdentifierProxyMap.end(), inst->m_dataIdentifierProxyMap.find( 888 ) );
}

//Test that the dataIdentifierProxyMap is not empty when have at least one valid pointer to data identifier in the flatbuffer
TEST_F( SnapshotDataCollectionStrategyVrte_UT, dataIdentifierProxyMap_NotEmpty )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::SnapshotDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                         service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*> dataElems; // a vector of pointers to ReadDataByIdentifier
   ARADIAGDFlatBuffer::SnapshotDataDid                                          dataIdentifier;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierMock                    mockProxy;

   ARADIAGDFlatBuffer::flatbuffer::String processId( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   dataElems.push_back( &dataIdentifier );                                                                             // add a pointer to dataElem to the vector
   EXPECT_CALL( service, snapshotDataDids ).WillOnce( Return( &dataElems ) );                                          // readDataByIdentifiers returns a pointer to our vector with 1 element
   EXPECT_CALL( dataIdentifier, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processId ) );         // two time call because we call it in the if check for nullptr
   EXPECT_CALL( dataIdentifier, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) ); //two time call because we call it in the if check for nullptr

   // expect call on all mocked methods of  dataIdentifier
   EXPECT_CALL( dataIdentifier, dataIdentifier() ).Times( 1 ).WillOnce( Return( 555 ) );
   EXPECT_CALL( dataIdentifier, minResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( dataIdentifier, maxResponseLength() ).Times( 1 ).WillOnce( Return( 10 ) );


   // capture the mockServiceHandler and check the parameters passed to the constructor
   EXPECT_CALL( mockProxy, constructor( testing::_, testing::_, testing::_ ) ).Times( 1 ).WillOnce( testing::Invoke( []( const dia::vrte::rbdiag::diagnosticservices::DidConfig& f_didData,
                                                                                                                         std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&& f_process_proxy,
                                                                                                                         ara::core::String&& f_ara_diag_instance_specifier )
   {
      EXPECT_EQ( 555, f_didData.did );
      EXPECT_EQ( 1, f_didData.minRespLength );
      EXPECT_EQ( 10, f_didData.maxRespLength );
      EXPECT_EQ( nullptr, f_process_proxy );
      EXPECT_EQ( "INSTANCE1", f_ara_diag_instance_specifier );
   } ) );

   dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( service );
   //check the key 555 is in the map
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->m_dataIdentifierProxyMap.end(), dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->m_dataIdentifierProxyMap.find( 555 ) );
}

// Test that the method getDids returns a map of DIDs
TEST_F( SnapshotDataCollectionStrategyVrte_UT, getDids_success )
{
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );//check that the singleton instance has been created before

   //create a snapshotDataRecord with record numbers 1 and 2
   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord1 { std::make_shared<dia::dem::SnapshotDataRecord>( 1U ) };
   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord2 { std::make_shared<dia::dem::SnapshotDataRecord>( 2U ) };

   spRecord1->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 111U ) ); //add a snapshotData with DID 111
   spRecord2->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 222U ) ); //add a snapshotData with DID 222

   //add the snapshotDataRecords to a list
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;

   f_snapshotDataRecords.push_back( spRecord1 );
   f_snapshotDataRecords.push_back( spRecord2 );

   auto didList = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->getDids( f_snapshotDataRecords );

   ASSERT_EQ( 2, didList.size() );
   ASSERT_EQ( 1, didList.count( 111 ) );
   ASSERT_EQ( 1, didList.count( 222 ) );
}

// Test that the method getDids returns an empty set of DIDs when the list of snapshotDataRecords is empty
TEST_F( SnapshotDataCollectionStrategyVrte_UT, getDids_f_snapshotDataRecords_empty )
{
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );   //check that the singleton instance has been created before
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;
   auto                                                     didList = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->getDids( f_snapshotDataRecords );

   ASSERT_EQ( 0, didList.size() );
}

// Test that the method getDids doesnt return an empty set of DIDs when the list of snapshotDataRecords contains one nullptr and one valid element
TEST_F( SnapshotDataCollectionStrategyVrte_UT, getDids_f_snapshotDataRecords_contains_nullptr )
{
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );           //check that the singleton instance has been created before

   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord1 { std::make_shared<dia::dem::SnapshotDataRecord>( 1U ) };

   spRecord1->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 111U ) ); //add a snapshotData with DID 111

   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;

   f_snapshotDataRecords.push_back( nullptr );
   f_snapshotDataRecords.push_back( spRecord1 );

   auto didList = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->getDids( f_snapshotDataRecords );

   ASSERT_EQ( 1, didList.size() );
   ASSERT_EQ( 1, didList.count( 111 ) );
}

// Test that the method getDids returns an empty set of DIDs when the list of snapshotDataRecords contains one e valid element but its m_SnapshotDataRepo is nullptr
TEST_F( SnapshotDataCollectionStrategyVrte_UT, getDids_f_snapshotDataRecords_m_SnapshotDataRepo_nullptr )
{
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );           //check that the singleton instance has been created before

   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord1 { std::make_shared<dia::dem::SnapshotDataRecord>( 1U ) };

   spRecord1->m_SnapshotDataRepo.push_back( nullptr );

   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;

   f_snapshotDataRecords.push_back( spRecord1 );
   auto didList = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->getDids( f_snapshotDataRecords );

   ASSERT_EQ( 0, didList.size() );
}

//Test  fillSnapshotDataFromResponse called with a negative response
TEST_F( SnapshotDataCollectionStrategyVrte_UT, fillSnapshotDataFromResponse )
{
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );           //check that the singleton instance has been created before
   auto negresp = bosch::vrte::dia::rb_diag_udsservices::ServiceResponse::MakeReadyServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->fillSnapshotDataFromResponse( 111U, std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>>(), std::move( negresp ) );
}

//Test  that the method fillSnapshotDataFromResponse when called with a positive response and a list of snapshotDataRecords containing a nullptr and other valid elements
TEST_F( SnapshotDataCollectionStrategyVrte_UT, fillSnapshotDataFromResponse_positive_with_valid_snapshotDataRecords )
{
   // +-------------------------------------------------+
   // | List of SnapshotDataRecord:                     |
   // +-------------------------------------------------+
   // | SnapshotDataRecord (spRecord1)                  |
   // | - m_SnapshotDataRepo [ nullptr, SnapshotData ]  |
   // +-------------------------------------------------+
   // | SnapshotDataRecord (spRecord2)                  |
   // | - m_SnapshotDataRepo [ nullptr, SnapshotData ]  |
   // +-------------------------------------------------+
   // | nullptr                                         |
   // +-------------------------------------------------+
   ASSERT_NE( dia::dem::SnapshotDataCollectionStrategyVrte::getInstance(), nullptr );           //check that the singleton instance has been created before
   auto                                          posresp = bosch::vrte::dia::rb_diag_udsservices::ServiceResponse::MakeReadyServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord1 { std::make_shared<dia::dem::SnapshotDataRecord>( 1U ) };
   std::shared_ptr<dia::dem::SnapshotDataRecord> spRecord2 { std::make_shared<dia::dem::SnapshotDataRecord>( 2U ) };

   spRecord1->m_SnapshotDataRepo.push_back( nullptr );
   spRecord1->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 111U ) );
   spRecord2->m_SnapshotDataRepo.push_back( nullptr );
   spRecord2->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 222U ) );
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;

   f_snapshotDataRecords.push_back( spRecord1 );
   f_snapshotDataRecords.push_back( spRecord2 );
   f_snapshotDataRecords.push_back( nullptr );

   dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->fillSnapshotDataFromResponse( 111U, f_snapshotDataRecords, std::move( posresp ) );
}

// Test that the method collectSnapshotData returns DIA_FAILED when the list of snapshotDataRecords is empty
TEST_F( SnapshotDataCollectionStrategyVrte_UT, collectSnapshotData_ReturnsFailureWhenSnapshotDataRecordsEmpty )
{
   dia::dem::EventRecord                                    eventRecord;
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> snapshotDataRecords;
   auto                                                     result = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->collectSnapshotData( eventRecord, snapshotDataRecords );

   EXPECT_EQ( result, dia::DIA_FAILED );
}

// Test that the method collectSnapshotData returns DIA_SUCCESS when int he SnapShotDataRecords there is at least one DID which is also in the map with key dataIdentifierProxyMap
TEST_F( SnapshotDataCollectionStrategyVrte_UT, collectSnapshotData_ProcessesSnapshotDataRecords )
{
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierMock mockProxy;
   std::shared_ptr<dia::dem::SnapshotDataRecord>             spRecord1 { std::make_shared<dia::dem::SnapshotDataRecord>( 1U ) };
   std::shared_ptr<dia::dem::SnapshotDataRecord>             spRecord2 { std::make_shared<dia::dem::SnapshotDataRecord>( 2U ) };

   spRecord1->m_SnapshotDataRepo.push_back( nullptr );
   spRecord1->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 111 ) );
   spRecord2->m_SnapshotDataRepo.push_back( nullptr );
   spRecord2->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 222 ) );
   spRecord2->m_SnapshotDataRepo.push_back( std::make_unique<dia::dem::SnapshotData>( 555 ) );
   std::list<std::shared_ptr<dia::dem::SnapshotDataRecord>> f_snapshotDataRecords;

   f_snapshotDataRecords.push_back( spRecord1 );
   f_snapshotDataRecords.push_back( spRecord2 );
   f_snapshotDataRecords.push_back( nullptr );

   ara::core::Promise<ServiceResponse>                    promise;
   std::vector<uint8_t>                                   responseData { 0xFF, 0x01, 0xFF, 0x02, 0xFF, 0x03, 0xFF, 0x04 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse output( std::move( responseData ) );
   constexpr std::uint8_t                                 kSnapshotDataPadding { 0xFFU };

   // add expected call on mockProxy method readWithPadding(who returns a future) and set the promise so
   // that the future returned by readWithPadding is ready and then.method is chained called
   EXPECT_CALL( mockProxy, readWithPadding( _, kSnapshotDataPadding ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   dia::dem::EventRecord eventRecord;
   auto                  result = dia::dem::SnapshotDataCollectionStrategyVrte::getInstance()->collectSnapshotData( eventRecord, f_snapshotDataRecords );

   EXPECT_EQ( result, dia::DIA_SUCCESS );
}
