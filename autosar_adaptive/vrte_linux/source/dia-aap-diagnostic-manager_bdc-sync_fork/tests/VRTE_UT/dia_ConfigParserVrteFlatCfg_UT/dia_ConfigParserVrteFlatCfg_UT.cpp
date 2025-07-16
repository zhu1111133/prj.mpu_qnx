//! @copyright 2022-2023 ETAS GmbH. All rights reserved.

#include "ara/core/abort.h"
#include "flatcfg/flatcfg.h"
#include "aradiagd_flatcfg_generated.h"
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <dia_DemExtendedDataCollectionStrategyVRTE.h>

#include "dia_HashCalculatorMock.cpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private   public
#include <dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h>
#undef private

using ::testing::_;
using ::testing::Return;

namespace dia {

namespace dem {

//mock implementation of getInstanceOfSnapshotDataCollectionStrategyVRTE()
SnapshotDataCollectionStrategyVRTE* getInstanceOfSnapshotDataCollectionStrategyVRTE()
{
   return nullptr;
}

//mock implementation of getInstanceOfExtendedDataCollectionStrategyVRTE()
ExtendedDataCollectionStrategyVRTE* getInstanceOfExtendedDataCollectionStrategyVRTE()
{
   return nullptr;
}

}

namespace vrte {

namespace flatcfg {

class dia_ConfigParserVrteFlatCfg_UT
   : public ::testing::Test
{
public:

   ~dia_ConfigParserVrteFlatCfg_UT() override = default;

   virtual void SetUp()
   {
      m_coreConfigVector.push_back( &m_coreObj );
      m_dcmVector.push_back( &m_dcmObj );
      m_sessionVector.push_back( &m_sessionObj );
      m_propsVector.push_back( &m_commonPropsObj );
      m_engineVector.push_back( &m_coreEngineObj );
      m_validationVector.push_back( &m_validationObj );
      m_demVector.push_back( &m_demObj );
      m_eventMemoryConfigurationDataVector.push_back( &m_eventMemoryConfigurationDataObj );
      m_memoryVector.push_back( &m_memoryObj );
      m_eventRecordVector.push_back( &m_eventRecordObj );
      m_snapshotDataFreezeFrameIdVector.push_back( &m_snapshotDataFreezeFrameIdObj );
      m_snapshotDataConfiguredVector.push_back( &m_snapshotDataConfiguredObj );
      m_extendedDataRecordVector.push_back( &m_extendedDataRecordObj );
      m_recordElementVector.push_back( &m_recordElementObj );
      m_serviceTableVec.push_back( &m_serviceTableObj );
      m_serviceInstVec.push_back( &m_serviceInstObj );
      m_subFunVec.push_back( &m_subFunObj );
      m_bytesLenVec.push_back( &m_byeLenObj );
      m_allowedSessionVec.push_back( &m_allwoedSessionObj );
      m_reqSeqLevVec.push_back( &m_reqSeqLevObj );
      m_eventWindowVector.push_back( &m_eventWindowObj );
      m_eventInstanceVector.push_back( &m_eventInstanceObj );
      m_didVec.push_back( &m_didObj );
   }

   virtual void TearDown()
   {
   }

   ::flatcfg::FlatCfgMock                  m_flatCfgMock;
   const ::flatcfg::FlatCfgErrorDomain     m_flatCfgErrorDomain;
   ARADIAGDFlatBuffer::DAEMONEcuCfgMock    m_mockPtr;
   dia::ukernel::ConfigurationMock         configMock;
   dia::ukernel::ConfigurationItemDataMock configItemMock;
   ARADIAGDFlatBuffer::flatbuffer::String  m_flatbufferDummyString { "DUMMY_STRING" };


   ARADIAGDFlatBuffer::ARADIAGDEcuCfg                 m_daemonObj;
   ARADIAGDFlatBuffer::DiaVrteRbDmFlatCfg             m_coreObj;
   ARADIAGDFlatBuffer::Dcm                            m_dcmObj;
   ARADIAGDFlatBuffer::SessionParam                   m_sessionObj;
   ARADIAGDFlatBuffer::DiagnosticCommonProps          m_commonPropsObj;
   ARADIAGDFlatBuffer::CoreEngine                     m_coreEngineObj;
   ARADIAGDFlatBuffer::ManufacturerSupplierValidation m_validationObj;
   ARADIAGDFlatBuffer::Dem                            m_demObj;
   ARADIAGDFlatBuffer::EventMemoryConfigurationData   m_eventMemoryConfigurationDataObj;
   ARADIAGDFlatBuffer::Memory                         m_memoryObj;
   ARADIAGDFlatBuffer::EventRecord                    m_eventRecordObj;
   ARADIAGDFlatBuffer::SnapshotDataFreezeFrameId      m_snapshotDataFreezeFrameIdObj;
   ARADIAGDFlatBuffer::SnapshotDataConfigured         m_snapshotDataConfiguredObj;
   ARADIAGDFlatBuffer::ExtendedDataRecord             m_extendedDataRecordObj;
   ARADIAGDFlatBuffer::RecordElement                  m_recordElementObj;
   ARADIAGDFlatBuffer::ServiceTableItem               m_serviceTableObj;
   ARADIAGDFlatBuffer::ServiceInstance                m_serviceInstObj;
   ARADIAGDFlatBuffer::SubfunctionInstance            m_subFunObj;
   ARADIAGDFlatBuffer::RequestBytesLengthMap          m_byeLenObj;
   ARADIAGDFlatBuffer::AllowedSession                 m_allwoedSessionObj;
   ARADIAGDFlatBuffer::RequestSecurityLevel           m_reqSeqLevObj;
   ARADIAGDFlatBuffer::ResponseOnEventWindow          m_eventWindowObj;
   ARADIAGDFlatBuffer::ResponseOnEventInstance        m_eventInstanceObj;
   ARADIAGDFlatBuffer::DID                            m_didObj;

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrteRbDmFlatCfg*>             m_coreConfigVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Dcm*>                            m_dcmVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SessionParam*>                   m_sessionVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticCommonProps*>          m_propsVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::CoreEngine*>                     m_engineVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ManufacturerSupplierValidation*> m_validationVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Dem*>                            m_demVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::EventMemoryConfigurationData*>   m_eventMemoryConfigurationDataVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Memory*>                         m_memoryVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::EventRecord*>                    m_eventRecordVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataFreezeFrameId*>      m_snapshotDataFreezeFrameIdVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataConfigured*>         m_snapshotDataConfiguredVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ExtendedDataRecord*>             m_extendedDataRecordVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RecordElement*>                  m_recordElementVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ServiceTableItem*>               m_serviceTableVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ServiceInstance*>                m_serviceInstVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SubfunctionInstance*>            m_subFunVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RequestBytesLengthMap*>          m_bytesLenVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::AllowedSession*>                 m_allowedSessionVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RequestSecurityLevel*>           m_reqSeqLevVec;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ResponseOnEventWindow*>          m_eventWindowVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ResponseOnEventInstance*>        m_eventInstanceVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DID*>                            m_didVec;

   std::unique_ptr<ukernel::Configuration>  f_upCfg                 = nullptr;
   std::unique_ptr<ConfigParserVrteFlatCfg> configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );
   ARADIAGDFlatBuffer::flatbuffer::String   name { "name_string" };
   ARADIAGDFlatBuffer::flatbuffer::String   secLev { "SEC_LEV" };
};


/// Test that loading flatcfg and createCoreConfigurationTree are successful
/// Verify that parseConfiguration function returns DIA_SUCCESS
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_load_successful )
{
   EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
   EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).WillOnce( []()
            {
               ara::core::Vector<ara::core::String> swClusterList { "dia_swcl" };

               return ara::core::Result<ara::core::Vector<ara::core::String>>( swClusterList );
            } );
   EXPECT_CALL( m_flatCfgMock, load( _ ) ).WillOnce( []()
            {
               auto diaDaemonFlatCfg = std::make_shared<uint8_t>( 1 );

               return ara::core::Result<std::shared_ptr<void>>::FromValue( diaDaemonFlatCfg );
            } );
   ARADIAGDFlatBuffer::flatbuffer::String name { "session" };
   ARADIAGDFlatBuffer::flatbuffer::String secLev { "SEC_LEV" };

   EXPECT_CALL( configItemMock, setAttributeByID( "FlatBufferPointer" ) ).Times( 1 );
   EXPECT_CALL( configMock, addConfigItem( _ ) ).Times( 3 ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( m_mockPtr, GetARADIAGDEcuCfg( _ ) ).WillOnce( Return( &m_daemonObj ) );
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).Times( 1 ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).Times( 1 ).WillOnce( Return( &m_dcmVector ) );
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).Times( 1 ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );

   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );

   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );


   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "clearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "BytesLengthMap" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).Times( 1 ).WillRepeatedly( Return( 0x22 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillRepeatedly( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_byeLenObj, subFunctionId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_byeLenObj, minMessagePayloadLength() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_byeLenObj, maxMessagePayloadLength() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillRepeatedly( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillRepeatedly( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillRepeatedly( Return( &secLev ) );

   //dem expect calls
   EXPECT_CALL( m_coreObj, dem() ).Times( 1 ).WillOnce( Return( &m_demVector ) );
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 2 ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 2 ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 2 ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_memoryObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, statusAvailabilityMask() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "UdsMemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   EXPECT_CALL( m_memoryObj, eventRecords() ).Times( 1 ).WillOnce( Return( &m_eventRecordVector ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 2 ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 2 ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( m_eventRecordObj, itc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, dtc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, tripCounterAlgorithm() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, tripCounterThreshold() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, agingAllowed() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, agingRequiresTestedCycle() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, statusBitHandlingTestFailedSinceLastClear() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, agingThreshold() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, agingCycle() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventRecordObj, severity() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, significance() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataTypeOfRecordNumeration() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataMaxNumberOfRecords() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataFreezeFrameIds() ).Times( 1 ).WillOnce( Return( &m_snapshotDataFreezeFrameIdVector ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "ITC" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "DTC" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "TripCounterAlgorithm" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "TripCounterThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingAllowed" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingRequiresTestedCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusBitHandlingTestFailedSinceLastClear" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Severity" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Significance" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "OperationCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataTypeOfRecordNumeration" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataMaxNumberOfRecords" ) ).Times( 1 );
   EXPECT_CALL( m_snapshotDataFreezeFrameIdObj, snapShotRecordDid() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataFreezeFrameIDs" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataCollectionStrategy" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "ExtendedDataCollectionStrategy" ) ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 2 ).WillRepeatedly( Return( &m_extendedDataRecordVector ) );
   EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 2 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 2 ).WillRepeatedly( Return( &name ) );
   EXPECT_CALL( m_extendedDataRecordObj, update() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_extendedDataRecordObj, trigger() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 2 ).WillRepeatedly( Return( &m_recordElementVector ) );
   EXPECT_CALL( m_recordElementObj, recordName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_recordElementObj, baseTypeName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_recordElementObj, bitOffset() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_recordElementObj, maxNumberOfElements() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_recordElementObj, baseTypeSize() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_recordElementObj, arraySizeSemantics() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "RecordElement" ) ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 2 ).WillRepeatedly( Return( &m_snapshotDataConfiguredVector ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, snapshotName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, recordNumber() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, update() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, trigger() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "RecordNumber" ) ).Times( 2 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Update" ) ).Times( 2 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Trigger" ) ).Times( 2 );

   std::unique_ptr<ukernel::Configuration> f_upCfg                 = nullptr;
   auto                                    configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );


   ASSERT_EQ( DIA_SUCCESS, configParserVrteFlatCfg->parseConfiguration( f_upCfg ) );
   ASSERT_NE( nullptr, f_upCfg );
}

/// Test that proper error handling is done if no SW cluster is found for "aradiagd" FC.
/// Verify that ara::core::Abort() is called
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_swcl_not_found )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
               EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).WillOnce( [this]()
               {
                  return ara::core::Result<ara::core::Vector<ara::core::String>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), m_flatCfgErrorDomain ) );
               } );

               configParserVrteFlatCfg->parseConfiguration( f_upCfg );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test that proper error handling is done if SW cluster list is empty for "aradiagd" FC.
/// Verify that ara::core::Abort() is called
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_swcl_list_empty )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
               EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).WillOnce( [this]()
               {
                  ara::core::Vector<ara::core::String> swClusterList {};

                  return ara::core::Result<ara::core::Vector<ara::core::String>>( swClusterList );
               } );

               configParserVrteFlatCfg->parseConfiguration( f_upCfg );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test that proper error handling is done if loading of flatcfg returns a Result with error
/// Verify that ara::core::Abort() is called
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_load_returned_error )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
               EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).WillOnce( []()
               {
                  ara::core::Vector<ara::core::String> swClusterList { "dia_swcl" };

                  return ara::core::Result<ara::core::Vector<ara::core::String>>( swClusterList );
               } );
               EXPECT_CALL( m_flatCfgMock, load( _ ) ).WillOnce( [this]()
               {
                  return ara::core::Result<std::shared_ptr<void>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), m_flatCfgErrorDomain ) );
               } );

               configParserVrteFlatCfg->parseConfiguration( f_upCfg );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test that proper error handling is done if loading of flatcfg returns a valid Result with nullptr value
/// Verify that ara::core::Abort() is called
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_load_returned_nullptr )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
               EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).WillOnce( []()
               {
                  ara::core::Vector<ara::core::String> swClusterList { "dia_swcl" };

                  return ara::core::Result<ara::core::Vector<ara::core::String>>( swClusterList );
               } );
               EXPECT_CALL( m_flatCfgMock, load( _ ) ).WillOnce( []()
               {
                  return ara::core::Result<std::shared_ptr<void>>( nullptr );
               } );

               configParserVrteFlatCfg->parseConfiguration( f_upCfg );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test parseConfiguration for abort condition
/// Verify that parseConfiguration function returns DIA_FAILED
TEST_F( dia_ConfigParserVrteFlatCfg_UT, parseConfiguration_createCoreConfigurationTree_FAILED )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_flatCfgMock, FlatCfg_ARADIAGD( _ ) ).Times( 1 );
               EXPECT_CALL( m_flatCfgMock, getSwClusterList() ).Times( 1 ).WillOnce( []()
               {
                  ara::core::Vector<ara::core::String> swClusterList { "dia_swcl" };

                  return ara::core::Result<ara::core::Vector<ara::core::String>>( swClusterList );
               } );
               EXPECT_CALL( m_flatCfgMock, load( _ ) ).Times( 1 ).WillOnce( []()
               {
                  auto diaDaemonFlatCfg = std::make_shared<uint8_t>( 1 );

                  return ara::core::Result<std::shared_ptr<void>>::FromValue( diaDaemonFlatCfg );
               } );

               EXPECT_CALL( configMock, addConfigItem( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
               EXPECT_CALL( m_mockPtr, GetARADIAGDEcuCfg( _ ) ).WillOnce( Return( &m_daemonObj ) );
               EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( nullptr ) );
               EXPECT_CALL( configItemMock, setAttributeByID( "FlatBufferPointer" ) ).Times( 1 );

               configParserVrteFlatCfg->parseConfiguration( f_upCfg );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test createCoreConfigurationTree when dia_vrte_rbdm_flatcfg returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dia_vrte_rbdm_flatcfg_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, configParserVrteFlatCfg->createCoreConfigurationTree( *f_upCfg, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when dcm returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dcm_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, configParserVrteFlatCfg->createCoreConfigurationTree( *f_upCfg, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when createCoreDcmConfig returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_createCoreDcmConfig_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).WillOnce( Return( &m_dcmVector ) );
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillOnce( Return( &m_didVec ) );

   ASSERT_EQ( DIA_FAILED, configParserVrteFlatCfg->createCoreConfigurationTree( *f_upCfg, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when dem returns nullptr
/// Verify that DIA_SUCCESS is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dem_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).WillOnce( Return( &m_dcmVector ) );
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );

   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &secLev ) );

   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );

   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "clearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );
   EXPECT_CALL( configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( m_coreObj, dem() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_SUCCESS, configParserVrteFlatCfg->createCoreConfigurationTree( *f_upCfg, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when createCoreDcmConfig returns valid pointer but createCoreDemConfig returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_createCoreDemConfig_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).WillOnce( Return( &m_dcmVector ) );
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );

   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &secLev ) );

   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );

   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "clearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );

   EXPECT_CALL( configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( m_coreObj, dem() ).WillOnce( Return( &m_demVector ) );
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, configParserVrteFlatCfg->createCoreConfigurationTree( *f_upCfg, m_daemonObj ) );
}

/// Test createCoreDcmConfig when sessionParams returns nullptr
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_sessionParams_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillOnce( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when coreEngine returns nullptr
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_coreEngine_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillOnce( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when serviceTables returns nullptr
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_serviceTables_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillOnce( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );
   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when serviceTables().size is zero
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_serviceTables_size_zero )
{
   m_serviceTableVec.clear();
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );
   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when createCoreEngineParams returns nullptr
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_createCoreEngineParams_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when serviceTable().size is greater than one and createCoreDcmServiceTable return nullptr
/// Verify that method createCoreDcmConfig returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_serviceTables_size_greater_than_one_and_createCoreDcmServiceTable_nullptr )
{
   m_serviceTableVec.push_back( &m_serviceTableObj );
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when allDIDs returns nullptr
/// Verify that method createCoreDcmConfig returns valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_allDIDs_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );

   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &secLev ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "clearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when  responseOnEventInstances return nullptr
/// Verify that method createCoreDcmConfig returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_responseOnEventInstances_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( &m_propsVector ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );

   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &secLev ) );

   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );
   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "clearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmConfig when  diagnosticCommonProps return nullptr
/// Verify that method createCoreDcmConfig returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmConfig_diagnosticCommonProps_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
   EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "allowedSessions" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "reqSecLvls" ) ).Times( 1 );

   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &secLev ) );
   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &name ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );
   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmServiceTable when subFunctionIds return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmServiceTable_subFunctionIds_nullptr )
{
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x22 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( nullptr ) );
   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmServiceTable( m_serviceTableObj ) );
}

/// Test createCoreDcmServiceTable when allowedSessions and reqSecLvls return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmServiceTable_allowedSessions_and_reqSecLvls_nullptr )
{
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );

   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmServiceTable( m_serviceTableObj ) );
}

/// Test createCoreDcmSessionParams when sessionName return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmSessionParams_sessionName_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmSessionParams( m_dcmObj ) );
}

/// Test createCoreDcmAllDids when name is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmAllDids_name_nullptr )
{
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillOnce( Return( &m_didVec ) );
   EXPECT_CALL( m_didObj, name() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmAllDids( m_dcmObj ) );
}

/// Test createCoreDcmResponseOnEvent when roeInstanceName is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmResponseOnEvent_roeInstanceName_nullptr )
{
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmResponseOnEvent( m_dcmObj ) );
}

/// Test createCoreDcmResponseOnEvent when eventWindows is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmResponseOnEvent_eventWindows_nullptr )
{
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDcmResponseOnEvent( m_dcmObj ) );
}

/// Test createCoreDemConfig functionality when eventMemoryConfigurationData returns nullptr
/// Verify that nullptr is returned as eventMemoryConfigurationData is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventMemoryConfigurationData_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when memories returns nullptr
/// Verify that nullptr is returned as memories are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_memories_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when generalDemInformationFilename returns nullptr
/// Verify that nullptr is returned as generalDemInformationFilename is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_generalDemInformationFilename_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_EQ( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when fileName returns nullptr
/// Verify that config item is created even if fileName is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_memories_fileName_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when MemoryId returns nullptr
/// Verify that config item is created even if MemoryId is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_memories_MemoryId_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when memoryKind returns nullptr
/// Verify that config item is created even if memoryKind is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_memories_Kind_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when eventRecords returns nullptr
/// Verify that config item is created even if eventRecords are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventRecords_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, statusAvailabilityMask() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, eventRecords() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "UdsMemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemMemories functionality when dtcName returns nullptr
/// Verify that config item is created even if dtcName is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemMemories_eventRecords_dcmName_nullptr )
{
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, statusAvailabilityMask() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, eventRecords() ).Times( 1 ).WillOnce( Return( &m_eventRecordVector ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "UdsMemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
}

/// Test createCoreDemMemories functionality when operationCycle returns nullptr
/// Verify that config item is created even if operationCycle is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemMemories_eventRecords_operationcycle_nullptr )
{
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, statusAvailabilityMask() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_memoryObj, eventRecords() ).Times( 1 ).WillOnce( Return( &m_eventRecordVector ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "UdsMemoryID" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when snapshotDataFreezeFrameIds, extendedDataRecords and snapshotDataConfigured returns nullptr
/// Verify that config item is created even if snapshotDataFreezeFrameIds, extendedDataRecords and snapshotDataConfigured are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventRecords_snapshotDataFreezeFrameIds_extendedDataRecords_snapshotDataConfigured_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, itc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, dtc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, tripCounterAlgorithm() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, tripCounterThreshold() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, agingAllowed() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, agingRequiresTestedCycle() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, statusBitHandlingTestFailedSinceLastClear() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, agingThreshold() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, agingCycle() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, severity() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, significance() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataTypeOfRecordNumeration() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataMaxNumberOfRecords() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "ITC" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "DTC" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "TripCounterAlgorithm" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "TripCounterThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingAllowed" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingRequiresTestedCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "StatusBitHandlingTestFailedSinceLastClear" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingThreshold" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "AgingCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Severity" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Significance" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "OperationCycle" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataTypeOfRecordNumeration" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataMaxNumberOfRecords" ) ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, snapshotDataFreezeFrameIds() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataFreezeFrameIDs" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "SnapshotDataCollectionStrategy" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "ExtendedDataCollectionStrategy" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemEventRecords( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemExtendedDataRecords functionality when extendedDataName are nullptr
/// Verify that config item is created even if extendedDataName not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemExtendedDataRecords_eventRecords_extendedDataName_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 1 ).WillOnce( Return( &m_extendedDataRecordVector ) );
   EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemExtendedDataRecords( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemSnapshotData functionality when snapshotName are nullptr
/// Verify that config item is created even if snapshotName not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemSnapshotData_eventRecords_snapshotName_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 1 ).WillOnce( Return( &m_snapshotDataConfiguredVector ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, snapshotName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemSnapshotData( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemExtendedRecord functionality when recordElements are nullptr
/// Verify that config item is created even if recordElements are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemExtendedRecord_recordElements_nullptr )
{
   EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_extendedDataRecordObj, update() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_extendedDataRecordObj, trigger() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configItemMock, setAttributeByID( "RecordNumber" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Update" ) ).Times( 1 );
   EXPECT_CALL( configItemMock, setAttributeByID( "Trigger" ) ).Times( 1 );

   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   ASSERT_NE( nullptr, configParserVrteFlatCfg->createCoreDemExtendedRecord( *m_extendedDataRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemRecordElements functionality when extendedDataRecord recordName is nullptr
/// Verify that config item is created even if extendedDataRecord recordName is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemRecordElements_recordElements_recordName_nullptr )
{
   std::vector<dem::DiagnosticParameter> recordElements;

   EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 1 ).WillOnce( Return( &m_recordElementVector ) );
   EXPECT_CALL( m_recordElementObj, recordName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_recordElementObj, baseTypeName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   configParserVrteFlatCfg->createCoreDemRecordElements( *m_extendedDataRecordVector.Get( 0 ), recordElements );
   EXPECT_EQ( 0, recordElements.size() );
}

/// Test createCoreDemRecordElements functionality when extendedDataRecord baseTypeName is nullptr
/// Verify that config item is created even if extendedDataRecord baseTypeName is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemRecordElements_recordElements_baseTypeName_nullptr )
{
   std::vector<dem::DiagnosticParameter> recordElements;

   EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 1 ).WillOnce( Return( &m_recordElementVector ) );
   EXPECT_CALL( m_recordElementObj, recordName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_recordElementObj, baseTypeName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   auto configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   configParserVrteFlatCfg->createCoreDemRecordElements( *m_extendedDataRecordVector.Get( 0 ), recordElements );
   EXPECT_EQ( 0, recordElements.size() );
}

} // namespace flatcfg

} // namespace vrte

} // namespace dia
