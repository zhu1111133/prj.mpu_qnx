//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#define private   public
#include <ExtendedDataCollectionStrategyVrte.h>
#undef private
#include <dia_DemExtendedDataRecord.h>
#include <dia_DemEventRecord.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataElementProxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>

using ::testing::Return;
using ::testing::NiceMock;


class ExtendedDataCollectionStrategyVrte_UT
   : public ::testing::Test
{
public:

   ExtendedDataCollectionStrategyVrte_UT()
   {
      ON_CALL( m_araComPluginDemHandlerWrapperManagerMock, getInstanceMock() ).WillByDefault( ReturnRef( m_araComPluginDemHandlerWrapperManagerMock ) );
   }

   void createExtendedDataCollectionStrategyVrteInstanceForTest()
   {
      //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
      dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp = nullptr;
      ARADIAGDFlatBuffer::DiaVrtepluginDem                                                        pluginDem;
      ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> extendedDataRecordsVec;
      ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          extendedDataRecord1;
      ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          extendedDataRecord2;
      ARADIAGDFlatBuffer::flatbuffer::String                                                      procId( "PROCESS1" );
      ARADIAGDFlatBuffer::flatbuffer::String                                                      instSpec( "INSTANCE1" );

      extendedDataRecordsVec.push_back( &extendedDataRecord1 );
      extendedDataRecordsVec.push_back( &extendedDataRecord2 );
      ARADIAGDFlatBuffer::DataParameter                     record1DataElement1, record1DataElement2, record2DataElement1;
      ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> record1DataElementsVec, record2DataElementsVec;

      record1DataElementsVec.push_back( &record1DataElement1 );
      record1DataElementsVec.push_back( &record1DataElement2 );
      record2DataElementsVec.push_back( &record2DataElement1 );
      EXPECT_CALL( pluginDem, readExtDataRecordByDataElements() ).WillOnce( Return( &extendedDataRecordsVec ) );
      EXPECT_CALL( extendedDataRecord1, recordNumber() ).Times( 1 ).WillOnce( Return( 0x01 ) );
      EXPECT_CALL( extendedDataRecord1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( extendedDataRecord1, dataParameters() ).Times( 1 ).WillOnce( Return( &record1DataElementsVec ) );
      EXPECT_CALL( extendedDataRecord2, recordNumber() ).Times( 1 ).WillOnce( Return( 0x02 ) );
      EXPECT_CALL( extendedDataRecord2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( extendedDataRecord2, dataParameters() ).Times( 1 ).WillOnce( Return( &record2DataElementsVec ) );

      EXPECT_CALL( record1DataElement1, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &procId ) );
      EXPECT_CALL( record1DataElement1, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instSpec ) );
      EXPECT_CALL( record1DataElement1, minDataElementLength() ).Times( 1 ).WillOnce( Return( 2 ) );
      EXPECT_CALL( record1DataElement1, byteOffset() ).Times( 1 ).WillOnce( Return( 0 ) );

      EXPECT_CALL( record1DataElement2, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &procId ) );
      EXPECT_CALL( record1DataElement2, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instSpec ) );
      EXPECT_CALL( record1DataElement2, minDataElementLength() ).Times( 1 ).WillOnce( Return( 2 ) );
      EXPECT_CALL( record1DataElement2, byteOffset() ).Times( 1 ).WillOnce( Return( 1 ) );

      EXPECT_CALL( record2DataElement1, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &procId ) );
      EXPECT_CALL( record2DataElement1, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instSpec ) );
      EXPECT_CALL( record2DataElement1, minDataElementLength() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( record2DataElement1, byteOffset() ).Times( 1 ).WillOnce( Return( 0 ) );

      EXPECT_CALL( m_dataElementProxyMock, constructor( ::testing::_, ::testing::_ ) ).Times( 2 ).WillOnce( ::testing::Invoke( []( std::vector<dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler> processProxyHandlerLst, uint32_t maxResponseLength )
      {
         ASSERT_EQ( 2, processProxyHandlerLst.size() );                                //check that the vector has teo elements
         ASSERT_EQ( "INSTANCE1", processProxyHandlerLst[0].araDiagInstanceSpecifier ); //check value of instance specifier against the expected value
         ASSERT_EQ( 0, processProxyHandlerLst[0].byteOffset );                         //check that the byte offset is as per the expected
         ASSERT_EQ( 1, processProxyHandlerLst[1].byteOffset );                         //check that the byte offset is as per the expected
         ASSERT_EQ( 2, processProxyHandlerLst[0].minDataElementLength );               //check that the min data element length is as per the expected
         ASSERT_EQ( 2, processProxyHandlerLst[1].minDataElementLength );               //check that the min data element length is as per the expected
         ASSERT_EQ( 4, maxResponseLength );                                            //check that the max response length is as per the expected

         return;
      } ) ).WillOnce( ::testing::Invoke( []( std::vector<dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler> processProxyHandlerLst, uint32_t maxResponseLength )
      {
         ASSERT_EQ( 1, processProxyHandlerLst.size() );                                //check that the vector has one element
         ASSERT_EQ( "INSTANCE1", processProxyHandlerLst[0].araDiagInstanceSpecifier ); //check that the instance specifier is as per the expected
         ASSERT_EQ( 0, processProxyHandlerLst[0].byteOffset );                         //check that the byte offset is as per the expected
         ASSERT_EQ( 4, processProxyHandlerLst[0].minDataElementLength );               //check that the min data element length is as per the expected
         ASSERT_EQ( 4, maxResponseLength );                                            //check that the max response length is as per the expected

         return;
      } ) );
      auto instance = dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( pluginDem );

      // check that the map has one element
      ASSERT_EQ( 2, instance->m_dataElementProxyMap.size() );
      //check that the map has the key all the keys
      ASSERT_NE( instance->m_dataElementProxyMap.find( 1 ), instance->m_dataElementProxyMap.end() );
      ASSERT_NE( instance->m_dataElementProxyMap.find( 2 ), instance->m_dataElementProxyMap.end() );
   }

   NiceMock<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager> m_araComPluginDemHandlerWrapperManagerMock;
   dia::vrte::rbdiag::diagnosticservices::DataElementProxyMock                            m_dataElementProxyMock;
};

// Test that the singleton instance has not been created before calling the method getInstance
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testGetInstance )
{
   ASSERT_DEATH( dia::dem::ExtendedDataCollectionStrategyVrte::getInstance(), "ExtendedDataCollectionStrategyVrte object not initialized" );
}

// Test method ExtendedDataCollectionStrategyVrte::createInstance by mocking the DiaVrtepluginDem class and checking if the instance is created
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testCreateInstance )
{
   auto diaVrtepluginDem_sp = std::make_shared<ARADIAGDFlatBuffer::DiaVrtepluginDem>();

   EXPECT_CALL( *diaVrtepluginDem_sp, readExtDataRecordByDataElements ).Times( 1 ).WillOnce( Return( nullptr ) );
   dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_sp );
   //test that the singleton instance has been created
   ASSERT_NE( nullptr, dia::dem::ExtendedDataCollectionStrategyVrte::getInstance() );
}

// Test method ExtendedDataCollectionStrategyVrte::getInstance by checking if the instance is created before calling the method
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testGetInstanceAfterCreateInstance )
{
   //test that the singleton instance has been created
   ASSERT_NE( nullptr, dia::dem::ExtendedDataCollectionStrategyVrte::getInstance() );
}

// Test that the singleton instance has not been created again when calling the method createInstance twice
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testCreateInstanceCalledTwice )
{
   auto diaVrtepluginDem_sp = std::make_shared<ARADIAGDFlatBuffer::DiaVrtepluginDem>();
   auto instancePointer1    = dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_sp );

   //check that the singleton instance has not been created again
   ASSERT_EQ( instancePointer1, dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp );
}

// Test when there is at least one extended data record configured
TEST_F( ExtendedDataCollectionStrategyVrte_UT, readExtDataRecordByDataElements_NotNull )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp = nullptr;
   ARADIAGDFlatBuffer::DiaVrtepluginDem                                                        service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> dataElems;
   ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          dataElem;

   dataElems.push_back( &dataElem );

   EXPECT_CALL( service, readExtDataRecordByDataElements ).Times( 1 ).WillOnce( Return( &dataElems ) );
   EXPECT_CALL( dataElem, recordNumber ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( dataElem, maxResponseLength ).Times( 1 ).WillOnce( Return( 15 ) );
   EXPECT_CALL( dataElem, dataParameters ).Times( 1 ).WillOnce( Return( nullptr ) );
   dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( service );
}

// Test for a extended data record with one data element not configured
TEST_F( ExtendedDataCollectionStrategyVrte_UT, dataParameter_Null )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp = nullptr;

   ARADIAGDFlatBuffer::DiaVrtepluginDem                                                        service;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> extDataVec;
   ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          extDataElem;

   extDataVec.push_back( &extDataElem );
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVector;

   dataParameterVector.push_back( nullptr );
   EXPECT_DEATH(
   {
      EXPECT_CALL( service, readExtDataRecordByDataElements() ).WillOnce( Return( &extDataVec ) );
      EXPECT_CALL( extDataElem, recordNumber() ).Times( 1 ).WillOnce( Return( 0x01 ) );
      EXPECT_CALL( extDataElem, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( extDataElem, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVector ) );
      dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( service );
   },
      "ExtendedDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when rbdiagProcessIdentifier for a data element is null
TEST_F( ExtendedDataCollectionStrategyVrte_UT, rbdiagProcessIdentifier_Null )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp = nullptr;

   ARADIAGDFlatBuffer::DiaVrtepluginDem                                                        pluginDem;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> extDataVec;
   ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          extDataRec;

   extDataVec.push_back( &extDataRec );
   ARADIAGDFlatBuffer::DataParameter                     dataParam;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParamsVec;

   dataParamsVec.push_back( &dataParam );
   EXPECT_DEATH(
   {
      EXPECT_CALL( pluginDem, readExtDataRecordByDataElements() ).WillOnce( Return( &extDataVec ) );
      EXPECT_CALL( extDataRec, recordNumber() ).Times( 1 ).WillOnce( Return( 0x01 ) );
      EXPECT_CALL( extDataRec, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( extDataRec, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParamsVec ) );
      EXPECT_CALL( dataParam, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( pluginDem );
   },
      "ExtendedDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

// Test when an rbdiagInstanceSpecifier for a data element is null
TEST_F( ExtendedDataCollectionStrategyVrte_UT, rbdiagInstanceSpecifier_Null )
{
   //force the existing singleton instance to be null due to previous unit test execution who created the singleton instance
   dia::dem::ExtendedDataCollectionStrategyVrte::m_instance_sp = nullptr;

   ARADIAGDFlatBuffer::DiaVrtepluginDem                                                        pluginDem;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> extDataRecords;
   ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          extDataRecord;
   ARADIAGDFlatBuffer::flatbuffer::String                                                      processId( "PROCESS1" );

   extDataRecords.push_back( &extDataRecord );
   ARADIAGDFlatBuffer::DataParameter                     dataParam;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParams;

   dataParams.push_back( &dataParam );
   EXPECT_DEATH(
   {
      EXPECT_CALL( pluginDem, readExtDataRecordByDataElements() ).WillOnce( Return( &extDataRecords ) );
      EXPECT_CALL( extDataRecord, recordNumber() ).Times( 1 ).WillOnce( Return( 0x01 ) );
      EXPECT_CALL( extDataRecord, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
      EXPECT_CALL( extDataRecord, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParams ) );
      EXPECT_CALL( dataParam, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processId ) );
      EXPECT_CALL( dataParam, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
      dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( pluginDem );
   },
      "ExtendedDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
}

//Test that the dataElementProxyMap is not empty when we add an extended data record with one data element configured
TEST_F( ExtendedDataCollectionStrategyVrte_UT, dataElementsProxyMap_NotEmpty )
{
   //Method which creates instance of ExtendedDataCollectionStrategyVrte by validating all the mocks.
   createExtendedDataCollectionStrategyVrteInstanceForTest();
}

//Test functionality of getRecordNumbers in case if extended record list is empty.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, getRecordNumbers_EmptyList )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>> extendedDataRecords;

   createExtendedDataCollectionStrategyVrteInstanceForTest();
   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   EXPECT_EQ( true, extendedDataStrategyInst->getRecordNumbers( extendedDataRecords ).empty() );
}

//Test functionality of getRecordNumbers in case if extended record list is having combination of null pointer as well as valid record element.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, getRecordNumbers_ListWithExtendedRecords )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>> extendedDataRecords;
   auto                                                     extendedRecord = std::make_shared<dia::dem::ExtendedDataRecord>( 1 );

   extendedDataRecords.push_back( nullptr );
   extendedDataRecords.push_back( extendedRecord );
   createExtendedDataCollectionStrategyVrteInstanceForTest();

   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   EXPECT_CALL( *extendedRecord, getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   auto recordSet = extendedDataStrategyInst->getRecordNumbers( extendedDataRecords );

   EXPECT_EQ( false, recordSet.empty() );
   EXPECT_EQ( 1, recordSet.size() );
   EXPECT_EQ( 1, recordSet.count( 1 ) );
}

//Test functionality of fillExtendedDataFromResponse in case if response future is having NRC.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, fillExtendedDataFromResponse_ResponseWithErrorCode )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>>                   extendedDataRecords;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromise;

   createExtendedDataCollectionStrategyVrteInstanceForTest();

   responsePromise.set_value( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } );

   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   extendedDataStrategyInst->fillExtendedDataFromResponse( 1, extendedDataRecords, responsePromise.get_future() );
}

//Test functionality of fillExtendedDataFromResponse in case if positive reponse is received but data record list is having combination of nullpointer, unmatched record number and Extended Data repo is empty.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, fillExtendedDataFromResponse_ResponseWithPositiveValue_ExtendedDataRepoEmpty )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>>                   extendedDataRecords;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromise;

   extendedDataRecords.push_back( nullptr );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 1 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 2 ) );
   createExtendedDataCollectionStrategyVrteInstanceForTest();

   responsePromise.set_value( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse } );

   auto iterator = extendedDataRecords.begin();

   iterator++;
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   iterator++;
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 2 ) );
   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   extendedDataStrategyInst->fillExtendedDataFromResponse( 2, extendedDataRecords, responsePromise.get_future() );
}

//Test functionality of fillExtendedDataFromResponse in case if positive reponse is received but data record list is having combination of nullpointer, unmatched record number and Extended Data repo is nullptr.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, fillExtendedDataFromResponse_ResponseWithPositiveValue_ExtendedDataRepoNullptr )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>>                   extendedDataRecords;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromise;

   extendedDataRecords.push_back( nullptr );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 1 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 2 ) );
   createExtendedDataCollectionStrategyVrteInstanceForTest();

   responsePromise.set_value( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse } );

   auto iterator = extendedDataRecords.begin();

   iterator++;
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   iterator++;
   ( *iterator )->m_ExtendedDataRepo.push_back( nullptr );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 2 ) );
   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   extendedDataStrategyInst->fillExtendedDataFromResponse( 2, extendedDataRecords, responsePromise.get_future() );
}

//Test functionality of fillExtendedDataFromResponse in case if positive reponse is received, record number is matched, m_ExtendedDataRepo for that record number contains valid entry.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, fillExtendedDataFromResponse_ResponseWithPositiveValue_Success )
{
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>>                   extendedDataRecords;
   ara::core::Vector<uint8_t>                                                 responseVec { 0x11, 0x22, 0x33 };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromise;

   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 1 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 2 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 3 ) );
   createExtendedDataCollectionStrategyVrteInstanceForTest();

   responsePromise.set_value( ara::core::Vector<uint8_t>{ 0x11, 0x22, 0x33 } );

   auto iterator = extendedDataRecords.begin();

   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   iterator++;
   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 2 ) );
   iterator++;
   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 3 ) );
   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   extendedDataStrategyInst->fillExtendedDataFromResponse( 3, extendedDataRecords, responsePromise.get_future() );

   for(auto extendedRecord : extendedDataRecords)
   {
      if( extendedRecord == extendedDataRecords.back() )
      {
         EXPECT_EQ( false, extendedRecord->m_ExtendedDataRepo[0]->m_Data.empty() );
         EXPECT_EQ( 3, extendedRecord->m_ExtendedDataRepo[0]->m_Data.size() );
         EXPECT_THAT( responseVec, ::testing::ContainerEq( extendedRecord->m_ExtendedDataRepo[0]->m_Data ) );
      }
      else
      {
         EXPECT_EQ( true, extendedRecord->m_ExtendedDataRepo[0]->m_Data.empty() );
      }
   }
}

//Test that the method collectExtendedData returns DIA_FAILED
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testcollectExtendedData_Success )
{
   dia::dem::EventRecord                                    eventRecord;
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>> extendedDataRecords;

   ASSERT_EQ( dia::DIA_FAILED, dia::dem::ExtendedDataCollectionStrategyVrte::getInstance()->collectExtendedData( eventRecord, extendedDataRecords ) );
}

//Test functionality of collectExtendedData with 2 DataRecords having multiple data elements each.
TEST_F( ExtendedDataCollectionStrategyVrte_UT, testcollectExtendedDataCall )
{
   dia::dem::EventRecord                                                      eventRecord;
   std::list<std::shared_ptr<dia::dem::ExtendedDataRecord>>                   extendedDataRecords;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromiseDataRecord1;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromiseDataRecord2;
   ara::core::Vector<uint8_t>                                                 responseVecDataRecord1 { 0xAA, 0xBB, 0xCC, 0xDD };
   ara::core::Vector<uint8_t>                                                 responseVecDataRecord2 { 0x11, 0x22, 0x33, 0x44 };

   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 1 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 2 ) );
   extendedDataRecords.push_back( std::make_shared<dia::dem::ExtendedDataRecord>( 3 ) );
   createExtendedDataCollectionStrategyVrteInstanceForTest();

   auto iterator = extendedDataRecords.begin();

   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   iterator++;
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 2 ) );
   iterator++;
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 3 ) );

   auto extendedDataStrategyInst = dia::dem::ExtendedDataCollectionStrategyVrte::getInstance();

   EXPECT_CALL( m_dataElementProxyMock, readWithPadding( _, static_cast<std::uint8_t>( 0xFF ) ) ).Times( 2 ).WillOnce( Return( ::testing::ByMove( responsePromiseDataRecord1.get_future() ) ) ).WillOnce( Return( ::testing::ByMove( responsePromiseDataRecord2.get_future() ) ) );
   auto result = extendedDataStrategyInst->collectExtendedData( eventRecord, extendedDataRecords );

   EXPECT_EQ( dia::DIA_SUCCESS, result );

   iterator = extendedDataRecords.begin();
   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   responsePromiseDataRecord1.set_value( ara::core::Vector<uint8_t>{ 0xAA, 0xBB, 0xCC, 0xDD } );

   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1 ) );
   iterator++;
   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   EXPECT_CALL( *( *iterator ), getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 2 ) );
   iterator++;
   ( *iterator )->m_ExtendedDataRepo.push_back( std::make_unique<dia::dem::ExtendedDataMock>() );
   responsePromiseDataRecord2.set_value( ara::core::Vector<uint8_t>{ 0x11, 0x22, 0x33, 0x44 } );
   std::uint8_t index = 0;

   for(auto extendedRecord : extendedDataRecords)
   {
      if( 0 == index )
      {
         EXPECT_EQ( false, extendedRecord->m_ExtendedDataRepo[0]->m_Data.empty() );
         EXPECT_EQ( 4, extendedRecord->m_ExtendedDataRepo[0]->m_Data.size() );
         EXPECT_THAT( responseVecDataRecord1, ::testing::ContainerEq( extendedRecord->m_ExtendedDataRepo[0]->m_Data ) );
      }
      else if( 1 == index )
      {
         EXPECT_EQ( false, extendedRecord->m_ExtendedDataRepo[0]->m_Data.empty() );
         EXPECT_EQ( 4, extendedRecord->m_ExtendedDataRepo[0]->m_Data.size() );
         EXPECT_THAT( responseVecDataRecord2, ::testing::ContainerEq( extendedRecord->m_ExtendedDataRepo[0]->m_Data ) );
      }
      else
      {
         EXPECT_EQ( true, extendedRecord->m_ExtendedDataRepo[0]->m_Data.empty() );
      }
      index++;
   }
}
