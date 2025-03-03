//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/core/abort.h"
#include "flatcfg/flatcfg.h"
#include "aradiagd_flatcfg_generated.h"
#include <SnapshotDataCollectionStrategyVrte.h>
#include <ExtendedDataCollectionStrategyVrte.h>
#include <dia_MicroCore.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private   public
#include <dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h>
#undef private

using ::testing::_;
using ::testing::Return;

namespace dia {

namespace ukernel {

MicroCore* MicroCore::s_instance_p { nullptr };
bool       MicroCore::s_preventSingletonCreation { false };
Factory*   Factory::s_instance_p { nullptr };
MicroCore* getInstanceOfMicroCore()
{
   if( MicroCore::s_preventSingletonCreation )
   {
      return nullptr;
   }

   return MicroCore::getInstance();
}

} // namespace ukernel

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
      m_conversationConfigVector.push_back( &m_conversationObj );
      m_doIpVector.push_back( &m_doIpObj );
      m_udsVector.push_back( &m_udsObj );
      m_ucoreVector.push_back( &m_ucoreObj );
      m_doIpServerVector.push_back( &m_doIpServerObj );
      m_doIpServerThreadVector.push_back( &m_doIpServerThreadObj );
      m_routeNumberToRouteTargetVector.push_back( &m_routeNumberToRouteTargetObj );
      m_routeNumberToRouteTargetVector.push_back( nullptr );
      m_testerSaToTesterCfgVector.push_back( &m_testerSaToTesterCfgObj );
      m_testerSaToTesterCfgVector.push_back( nullptr );
   }

   virtual void TearDown()
   {
   }

   void test_createDcmConfigTree()
   {
      // dcm expect calls
      EXPECT_CALL( m_coreObj, dcm() ).Times( 1 ).WillOnce( Return( &m_dcmVector ) );
      EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
      EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
      EXPECT_CALL( m_dcmObj, diagnosticCommonProps() ).Times( 1 ).WillOnce( Return( &m_propsVector ) );
      EXPECT_CALL( m_dcmObj, coreEngine() ).WillRepeatedly( Return( &m_engineVector ) );
      EXPECT_CALL( m_dcmObj, serviceTables() ).WillOnce( Return( &m_serviceTableVec ) );
      EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillRepeatedly( Return( &m_eventInstanceVector ) );
      EXPECT_CALL( m_dcmObj, allDIDs() ).WillRepeatedly( Return( &m_didVec ) );

      EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );

      EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
      EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
      EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
      EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

      EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &m_name ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "id" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );

      EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

      EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
      EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
      EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "ClearDtcLimitation" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxNumberOfResponsePending" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "ResponseOnSecondDeclinedRequest" ) ).Times( 1 );

      EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
      EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
      EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );
      EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

      EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
      EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

      EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "BytesLengthMap" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AllowedSessions" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RequiredSecurityLevels" ) ).Times( 1 );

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
      EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillRepeatedly( Return( &m_secLev ) );
   }

   void test_createDemConfigTree()
   {
      // dem expect calls
      EXPECT_CALL( m_coreObj, dem() ).Times( 1 ).WillOnce( Return( &m_demVector ) );
      EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
      EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
      EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( &m_name ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
      EXPECT_CALL( m_memoryObj, fileName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_memoryObj, memoryId() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_memoryObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_memoryObj, statusAvailabilityMask() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryId" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "UdsMemoryId" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

      EXPECT_CALL( m_memoryObj, eventRecords() ).Times( 1 ).WillOnce( Return( &m_eventRecordVector ) );
      EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 3 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 3 ).WillRepeatedly( Return( &m_name ) );

      EXPECT_CALL( m_eventRecordObj, itc() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_eventRecordObj, dtc() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_eventRecordObj, tripCounterAlgorithm() ).Times( 1 );
      EXPECT_CALL( m_eventRecordObj, tripCounterThreshold() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_eventRecordObj, agingAllowed() ).Times( 1 ).WillOnce( Return( true ) );
      EXPECT_CALL( m_eventRecordObj, agingRequiresTestedCycle() ).Times( 1 ).WillOnce( Return( true ) );
      EXPECT_CALL( m_eventRecordObj, statusBitHandlingTestFailedSinceLastClear() ).Times( 1 );
      EXPECT_CALL( m_eventRecordObj, agingThreshold() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_eventRecordObj, agingCycle() ).Times( 1 ).WillOnce( Return( &m_name ) );
      EXPECT_CALL( m_eventRecordObj, severity() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_eventRecordObj, significance() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_eventRecordObj, snapshotDataTypeOfRecordNumeration() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_eventRecordObj, snapshotDataMaxNumberOfRecords() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_eventRecordObj, snapshotDataFreezeFrameIds() ).Times( 1 ).WillOnce( Return( &m_snapshotDataFreezeFrameIdVector ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "ITC" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "DTC" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterAlgorithm" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterThreshold" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "OccurrenceCounterProcessing" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingAllowed" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingRequiresTestedCycle" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusBitHandlingTestFailedSinceLastClear" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingThreshold" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingCycle" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Severity" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Significance" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "OperationCycle" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "ImmediateNvDataStorageOnFirstOccurrence" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataTypeOfRecordNumeration" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataMaxNumberOfRecords" ) ).Times( 1 );
      EXPECT_CALL( m_snapshotDataFreezeFrameIdObj, snapShotRecordDid() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataFreezeFrameIDs" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataCollectionStrategy" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "ExtendedDataCollectionStrategy" ) ).Times( 1 );
      EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 2 ).WillRepeatedly( Return( &m_extendedDataRecordVector ) );
      EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 2 ).WillRepeatedly( Return( 5 ) );
      EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_extendedDataRecordObj, update() ).Times( 1 ).WillOnce( Return( true ) );
      EXPECT_CALL( m_extendedDataRecordObj, trigger() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 2 ).WillRepeatedly( Return( &m_recordElementVector ) );
      EXPECT_CALL( m_recordElementObj, recordName() ).Times( 1 ).WillOnce( Return( &m_name ) );
      EXPECT_CALL( m_recordElementObj, baseTypeName() ).Times( 1 ).WillOnce( Return( &m_name ) );
      EXPECT_CALL( m_recordElementObj, bitOffset() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_recordElementObj, maxNumberOfElements() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_recordElementObj, baseTypeSize() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_recordElementObj, arraySizeSemantics() ).Times( 1 ).WillOnce( Return( 5 ) );
      EXPECT_CALL( m_recordElementObj, dataElementType() ).Times( 1 ).WillOnce( Return( ARADIAGDFlatBuffer::DataElementType::DataElementType_External ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RecordElement" ) ).Times( 1 );
      EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 2 ).WillRepeatedly( Return( &m_snapshotDataConfiguredVector ) );
      EXPECT_CALL( m_snapshotDataConfiguredObj, snapshotName() ).Times( 1 ).WillOnce( Return( &m_name ) );
      EXPECT_CALL( m_snapshotDataConfiguredObj, recordNumber() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_snapshotDataConfiguredObj, update() ).Times( 1 ).WillOnce( Return( true ) );
      EXPECT_CALL( m_snapshotDataConfiguredObj, trigger() ).Times( 1 ).WillOnce( Return( 4 ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RecordNumber" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Update" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Trigger" ) ).Times( 2 );
   }

   void test_createDoipConfigTree()
   {
      // doip expect calls
      EXPECT_CALL( m_coreObj, doip() ).Times( 1 ).WillOnce( Return( &m_doIpVector ) );
      EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_doIpObj, eid() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_doIpObj, gid() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
      EXPECT_CALL( m_doIpObj, vin() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
      EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
      EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( std::string( "DynamicVinFactoryMethodName" ) ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

      EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &m_doIpServerVector ) );
      EXPECT_CALL( m_doIpServerObj, aliveCheckResponseTimeout() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, generalInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, initialInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, initialVehicleAnnouncementTime() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, tcpBufferSize() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, tcpMaxMessageSize() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementInterval() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementRepetition() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "UdpBufferSize" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "AliveCheckResponseTimeout" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralInactivityTime" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialInactivityTime" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialVehicleAnnouncementTime" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxUdpRequestPerMessage" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpBufferSize" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpMaxMessageSize" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementInterval" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementRepetition" ) ).Times( 1 );

      EXPECT_CALL( m_doIpServerObj, doIpServerThread() ).Times( 1 ).WillOnce( Return( &m_doIpServerThreadVector ) );
      EXPECT_CALL( m_doIpServerThreadObj, stackSize() ).WillRepeatedly( Return( 100000U ) );
      EXPECT_CALL( m_doIpServerThreadObj, priority() ).WillRepeatedly( Return( 1U ) );
      EXPECT_CALL( m_doIpServerThreadObj, scheduler() ).WillRepeatedly( Return( 2U ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "StackSize" ) ).Times( 1 );

      EXPECT_CALL( m_doIpServerObj, routeNumberToRouteTarget() ).Times( 1 ).WillOnce( Return( &m_routeNumberToRouteTargetVector ) );
      EXPECT_CALL( m_routeNumberToRouteTargetObj, targetSa() ).Times( 3 ).WillRepeatedly( Return( 0U ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TargetSa" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TargetRouting" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumber" ) ).Times( 1 );

      EXPECT_CALL( m_doIpServerObj, testerSaToTesterCfg() ).Times( 1 ).WillOnce( Return( &m_testerSaToTesterCfgVector ) );
      EXPECT_CALL( m_testerSaToTesterCfgObj, testerSa() ).Times( 2 ).WillRepeatedly( Return( 0U ) );
      EXPECT_CALL( m_testerSaToTesterCfgObj, numEchoBytesDiagAckNack() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_testerSaToTesterCfgObj, priority() ).Times( 1 ).WillOnce( Return( 0U ) );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "TesterSa" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "NumEchoBytesDiagAckNack" ) ).Times( 1 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumber" ) ).Times( 2 );
      EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTesterConnections" ) ).Times( 1 );
   }

   void test_createDcmDemDoipConfigTree()
   {
      EXPECT_CALL( m_daemonObj, dia_vrteplugin_rbdiag_udsservices() ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservicesVector ) );
      EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).Times( 1 ).WillOnce( Return( &m_coreConfigVector ) );

      test_createDcmConfigTree();
      test_createDemConfigTree();
      test_createDoipConfigTree();

      EXPECT_CALL( m_coreObj, ucore() ).Times( 1 ).WillOnce( Return( &m_ucoreVector ) );
      EXPECT_CALL( m_coreObj, uds() ).Times( 1 ).WillOnce( Return( &m_udsVector ) );
   }

   ::flatcfg::FlatCfgMock                  m_flatCfgMock;
   const ::flatcfg::FlatCfgErrorDomain     m_flatCfgErrorDomain;
   ARADIAGDFlatBuffer::DAEMONEcuCfgMock    m_mockPtr;
   dia::ukernel::ConfigurationMock         m_configMock;
   dia::ukernel::ConfigurationItemDataMock m_configItemMock;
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
   ARADIAGDFlatBuffer::Conversation                   m_conversationObj;
   ARADIAGDFlatBuffer::DoIP                           m_doIpObj;
   ARADIAGDFlatBuffer::Uds                            m_udsObj;
   ARADIAGDFlatBuffer::uCore                          m_ucoreObj;
   ARADIAGDFlatBuffer::DoIpServer                     m_doIpServerObj;
   ARADIAGDFlatBuffer::Thread                         m_doIpServerThreadObj;
   ARADIAGDFlatBuffer::RouteNumberToRouteTarget       m_routeNumberToRouteTargetObj;
   ARADIAGDFlatBuffer::TesterSaToTesterCfg            m_testerSaToTesterCfgObj;

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          m_diaVrtepluginRbdiagUdsservices;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> m_diaVrtepluginRbdiagUdsservicesVector { &m_diaVrtepluginRbdiagUdsservices };

   ARADIAGDFlatBuffer::DiaVrtepluginDem                                          m_diaVrtepluginDem;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginDem*> m_diaVrtepluginDemVector { &m_diaVrtepluginDem };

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
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Conversation*>                   m_conversationConfigVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIP*>                           m_doIpVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Uds*>                            m_udsVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::uCore*>                          m_ucoreVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIpServer*>                     m_doIpServerVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*>                         m_doIpServerThreadVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RouteNumberToRouteTarget*>       m_routeNumberToRouteTargetVector;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::TesterSaToTesterCfg*>            m_testerSaToTesterCfgVector;

   std::unique_ptr<ukernel::Configuration>  m_cfg_up { nullptr };
   std::unique_ptr<ConfigParserVrteFlatCfg> m_configParserVrteFlatCfg_up { std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" ) };
   ARADIAGDFlatBuffer::flatbuffer::String   m_name { "name_string" };
   ARADIAGDFlatBuffer::flatbuffer::String   m_secLev { "SEC_LEV" };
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

   EXPECT_CALL( m_configItemMock, setAttributeByID( "FlatBufferPointer" ) ).Times( 1 );
   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 8 ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( m_mockPtr, GetARADIAGDEcuCfg( _ ) ).WillOnce( Return( &m_daemonObj ) );

   // successfull creation of createDataCollectionStrategies
   EXPECT_CALL( m_daemonObj, dia_vrteplugin_dem() ).WillOnce( Return( &m_diaVrtepluginDemVector ) );

   // setup and test a successfully creation of dcm & dem configuration tree
   test_createDcmDemDoipConfigTree();

   // construct DoIp configuration tree
   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservices, conversation() ).Times( 1 ).WillOnce( Return( &m_conversationConfigVector ) );
   EXPECT_CALL( m_conversationObj, maxConversations() ).Times( 1 ).WillOnce( Return( 2U ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxConversations" ) ).Times( 1 );

   std::unique_ptr<ukernel::Configuration> f_upCfg                 = nullptr;
   auto                                    configParserVrteFlatCfg = std::make_unique<ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "TransportProtocol" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FactoryMethod" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InstanceIdentifier" ) ).Times( 1 );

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

               m_configParserVrteFlatCfg_up->parseConfiguration( m_cfg_up );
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

               m_configParserVrteFlatCfg_up->parseConfiguration( m_cfg_up );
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

               m_configParserVrteFlatCfg_up->parseConfiguration( m_cfg_up );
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

               m_configParserVrteFlatCfg_up->parseConfiguration( m_cfg_up );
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

               EXPECT_CALL( m_configMock, addConfigItem( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
               EXPECT_CALL( m_mockPtr, GetARADIAGDEcuCfg( _ ) ).WillOnce( Return( &m_daemonObj ) );
               EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( nullptr ) );
               EXPECT_CALL( m_configItemMock, setAttributeByID( "FlatBufferPointer" ) ).Times( 1 );

               m_configParserVrteFlatCfg_up->parseConfiguration( m_cfg_up );
            },
      "Failed to initialize flatbuffers configuration" );
}

/// Test createCoreConfigurationTree when dia_vrte_rbdm_flatcfg returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dia_vrte_rbdm_flatcfg_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when no rbdm config is got
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_no_rbDm_config_got )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrteRbDmFlatCfg*> rbdmConfigVec;

   rbdmConfigVec.push_back( nullptr );

   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &rbdmConfigVec ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when dcm returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dcm_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when no dcm config is got
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_no_dcm_config_got )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Dcm*> dcmConfigVec;

   dcmConfigVec.push_back( nullptr );

   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   EXPECT_CALL( m_coreObj, dcm() ).Times( 1 ).WillOnce( Return( &dcmConfigVec ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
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

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when dem returns nullptr
/// Verify that DIA_SUCCESS is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_dem_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();

   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( m_coreObj, dem() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_SUCCESS, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when no dem config is got
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_no_dem_config_got )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();

   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );


   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Dem*> demConfigVec;

   demConfigVec.push_back( nullptr );

   EXPECT_CALL( m_coreObj, dem() ).Times( 1 ).WillOnce( Return( &demConfigVec ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when createCoreDcmConfig returns valid pointer but createCoreDemConfig returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_createCoreDemConfig_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();

   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( m_coreObj, dem() ).WillOnce( Return( &m_demVector ) );
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when doip returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_doip_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();

   // doip expect calls
   EXPECT_CALL( m_coreObj, doip() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when no doip is configured
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_doip_empty )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();

   // doip expect calls
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIP*> doIpVector;

   doIpVector.push_back( nullptr );
   EXPECT_CALL( m_coreObj, doip() ).Times( 1 ).WillOnce( Return( &doIpVector ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when uds returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_uds_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();
   test_createDoipConfigTree();

   // uds expect calls
   EXPECT_CALL( m_coreObj, uds() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when uds has a nullptr element
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_uds_nullptr_element )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();
   test_createDoipConfigTree();

   // uds expect calls
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Uds*> udsVector;

   udsVector.push_back( nullptr );
   EXPECT_CALL( m_coreObj, uds() ).Times( 1 ).WillOnce( Return( &udsVector ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}


/// Test createCoreConfigurationTree when ucore returns nullptr
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_ucore_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();
   test_createDoipConfigTree();

   EXPECT_CALL( m_coreObj, uds() ).Times( 1 ).WillOnce( Return( &m_udsVector ) );

   // ucore expect calls
   EXPECT_CALL( m_coreObj, ucore() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConfigurationTree when ucore has a nullptr element
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_ucore_nullptr_element )
{
   EXPECT_CALL( m_daemonObj, dia_vrte_rbdm_flatcfg() ).WillOnce( Return( &m_coreConfigVector ) );
   test_createDcmConfigTree();
   test_createDemConfigTree();
   test_createDoipConfigTree();

   EXPECT_CALL( m_coreObj, uds() ).Times( 1 ).WillOnce( Return( &m_udsVector ) );
   // ucore expect calls
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::uCore*> uCoreVector;

   uCoreVector.push_back( nullptr );
   EXPECT_CALL( m_coreObj, ucore() ).Times( 1 ).WillOnce( Return( &uCoreVector ) );

   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConversationConfig when  udsservices is nullptr
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConversationConfig_udsservices_nullptr )
{
   EXPECT_CALL( m_daemonObj, dia_vrteplugin_rbdiag_udsservices ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreConversationConfig( m_daemonObj ) );
}

/// Test createCoreConversationConfig when no udsservices config is got
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConversationConfig_no_udsservices_config_got )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( nullptr );

   EXPECT_CALL( m_daemonObj, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreConversationConfig( m_daemonObj ) );
}

/// Test createCoreConfigurationTree when conversation returns nullptr
/// Verify that DIA_SUCCESS is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConfigurationTree_conversation_nullptr )
{
   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 6 ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // setup and test a successfully creation of dcm & dem configuration tree
   test_createDcmDemDoipConfigTree();

   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservices, conversation() ).Times( 1 ).WillOnce( Return( nullptr ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "TransportProtocol" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FactoryMethod" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InstanceIdentifier" ) ).Times( 1 );

   ASSERT_EQ( DIA_SUCCESS, m_configParserVrteFlatCfg_up->createCoreConfigurationTree( *m_cfg_up, m_daemonObj ) );
}

/// Test createCoreConversationConfig when no conversation configuration is found
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreConversationConfig_no_conversation_config_got )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Conversation*> diaConversationVec;

   diaConversationVec.push_back( nullptr );

   EXPECT_CALL( m_daemonObj, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservicesVector ) );
   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservices, conversation() ).Times( 1 ).WillOnce( Return( &diaConversationVec ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreConversationConfig( m_daemonObj ) );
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

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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
   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
}


/// Test createCoreEngineParams when flatBuffer.coreEngine() returns nullptr
/// Verify that method createCoreEngineParams returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreEngineParams_coreEngine_nullptr )
{
   EXPECT_CALL( m_dcmObj, coreEngine() ).Times( 1 ).WillOnce( Return( nullptr ) );
   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreEngineParams( m_dcmObj ) );
}

/// Test createCoreEngineParams when if no coreEngine is configured
/// Verify that method createCoreEngineParams returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreEngineParams_coreEngine_empty )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::CoreEngine*> engineVector;

   engineVector.push_back( nullptr );

   EXPECT_CALL( m_dcmObj, coreEngine() ).Times( 2 ).WillRepeatedly( Return( &engineVector ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreEngineParams( m_dcmObj ) );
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

   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AllowedSessions" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RequiredSecurityLevels" ) ).Times( 1 );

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
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &m_secLev ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ClearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ResponseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AllowedSessions" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RequiredSecurityLevels" ) ).Times( 1 );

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
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &m_secLev ) );

   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &m_name ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );
   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ClearDtcLimitation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxNumberOfResponsePending" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ResponseOnSecondDeclinedRequest" ) ).Times( 1 );

   EXPECT_CALL( m_commonPropsObj, clearDtcLimitation() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_commonPropsObj, maxNumberOfResponsePending() ).WillOnce( Return( 20 ) );
   EXPECT_CALL( m_commonPropsObj, responseOnSecondDeclinedRequest() ).WillOnce( Return( true ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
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

   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( &m_name ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "SessionId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMax" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2ServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "P2StarServerMaxThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_sessionObj, sessionId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMax() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2ServerMaxThreshold() ).WillOnce( Return( 0.05 ) );
   EXPECT_CALL( m_sessionObj, p2StarServerMaxThreshold() ).WillOnce( Return( 0.05 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ManufacturerValidation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SupplierValidation" ) ).Times( 1 );

   EXPECT_CALL( m_coreEngineObj, manufacturerSupplierValidation() ).WillOnce( Return( &m_validationVector ) );
   EXPECT_CALL( m_validationObj, manufacturerValidation() ).WillOnce( Return( true ) );
   EXPECT_CALL( m_validationObj, supplierValidation() ).WillOnce( Return( true ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AllowedSessions" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RequiredSecurityLevels" ) ).Times( 1 );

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
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).WillOnce( Return( &m_secLev ) );
   EXPECT_CALL( m_didObj, name() ).WillRepeatedly( Return( &m_name ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "id" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "minimumLength" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maximumLength" ) ).Times( 1 );
   EXPECT_CALL( m_didObj, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMinimumLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_didObj, dataMaximumLength() ).WillOnce( Return( 1 ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );

   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( &m_eventWindowVector ) );
   EXPECT_CALL( m_eventWindowObj, eventWindowTime() ).WillOnce( Return( ARADIAGDFlatBuffer::ResponseOnEventWindowTime::ResponseOnEventWindowTime_Invalid ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmConfig( m_dcmObj ) );
}

/// Test createCoreDcmServiceTable when subFunctionIds return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmServiceTable_subFunctionIds_nullptr )
{
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x22 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( nullptr ) );
   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmServiceTable( m_serviceTableObj ) );
}

/// Test createCoreDcmServiceTable when allowedSessions and reqSecLvls return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmServiceTable_allowedSessions_and_reqSecLvls_nullptr )
{
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );

   EXPECT_CALL( m_serviceInstObj, serviceId() ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmServiceTable( m_serviceTableObj ) );
}

/// Test createCoreDcmServiceTable when reqSecLvls valid but there's no valid securityAccessPermissionLevel set
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmServiceTable_valid_reqSecLvls_securityAccessPermissionLevel_nullptr )
{
   EXPECT_CALL( m_serviceTableObj, instances() ).WillRepeatedly( Return( &m_serviceInstVec ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "ServiceId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxDidToRead" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SubFuncId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RunLevel" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "LengthOfDID" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AllowedSessions" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RequiredSecurityLevels" ) ).Times( 0 );

   EXPECT_CALL( m_serviceInstObj, serviceId() ).Times( 1 ).WillOnce( Return( 0x11 ) );
   EXPECT_CALL( m_serviceInstObj, maxDidToRead() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_serviceInstObj, subFunctionIds() ).Times( 1 ).WillOnce( Return( &m_subFunVec ) );
   EXPECT_CALL( m_subFunObj, subFuncId() ).WillRepeatedly( Return( 1U ) );
   EXPECT_CALL( m_subFunObj, bytesLengthMap() ).WillRepeatedly( Return( &m_bytesLenVec ) );
   EXPECT_CALL( m_subFunObj, runLevel() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_subFunObj, lengthOfDid() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_subFunObj, allowedSessions() ).Times( 1 ).WillOnce( Return( &m_allowedSessionVec ) );
   EXPECT_CALL( m_allwoedSessionObj, accessPermLevelSession() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_subFunObj, reqSecLvls() ).Times( 1 ).WillOnce( Return( &m_reqSeqLevVec ) );
   EXPECT_CALL( m_reqSeqLevObj, securityAccessPermissionLevel() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmServiceTable( m_serviceTableObj ) );
}

/// Test createCoreDcmSessionParams when sessionName return nullptr
/// Verify that method createCoreDcmServiceTable returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmSessionParams_sessionName_nullptr )
{
   EXPECT_CALL( m_dcmObj, sessionParams() ).WillRepeatedly( Return( &m_sessionVector ) );
   EXPECT_CALL( m_sessionObj, sessionName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmSessionParams( m_dcmObj ) );
}

/// Test createCoreDcmAllDids when name is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmAllDids_name_nullptr )
{
   EXPECT_CALL( m_dcmObj, allDIDs() ).WillOnce( Return( &m_didVec ) );
   EXPECT_CALL( m_didObj, name() ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmAllDids( m_dcmObj ) );
}

/// Test createCoreDcmResponseOnEvent when roeInstanceName is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmResponseOnEvent_roeInstanceName_nullptr )
{
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmResponseOnEvent( m_dcmObj ) );
}

/// Test createCoreDcmResponseOnEvent when eventWindows is nullptr
/// Verify that method createCoreDcmResponseOnEvent returns a valid pointer
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDcmResponseOnEvent_eventWindows_nullptr )
{
   EXPECT_CALL( m_dcmObj, responseOnEventInstances() ).WillOnce( Return( &m_eventInstanceVector ) );
   EXPECT_CALL( m_eventInstanceObj, roeInstanceName() ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_eventInstanceObj, subFunction() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, eventWindows() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "subFunction" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "eventWindows" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumberOfStoredDtcStatusChangedEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumChangeOfDataIdentifierEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxNumComparisonOfValueEvents" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "maxSupportedDidLength" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "responseOnEventSchedulerRate" ) ).Times( 1 );
   EXPECT_CALL( m_eventInstanceObj, maxNumberOfStoredDtcStatusChangedEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumChangeOfDataIdentifierEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxNumComparisonOfValueEvents() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, maxSupportedDidLength() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( m_eventInstanceObj, responseOnEventSchedulerRate() ).WillOnce( Return( 0.05 ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDcmResponseOnEvent( m_dcmObj ) );
}

/// Test createCoreDemConfig functionality when eventMemoryConfigurationData returns nullptr
/// Verify that nullptr is returned as eventMemoryConfigurationData is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventMemoryConfigurationData_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when memories returns nullptr
/// Verify that nullptr is returned as memories are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_memories_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when generalDemInformationFilename returns nullptr
/// Verify that nullptr is returned as generalDemInformationFilename is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_generalDemInformationFilename_nullptr )
{
   EXPECT_CALL( m_demObj, eventMemoryConfigurationData() ).Times( 1 ).WillOnce( Return( &m_eventMemoryConfigurationDataVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, memories() ).Times( 1 ).WillOnce( Return( &m_memoryVector ) );
   EXPECT_CALL( m_eventMemoryConfigurationDataObj, generalDemInformationFilename() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralDemInformationFilename" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "UdsMemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemConfig( *m_demVector.Get( 0 ) ) );
}

/// Test createCoreDemMemories functionality when memoryId returns nullptr
/// Verify that createCoreDemMemories returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemMemories_memoryId_nullptr )
{
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
}

/// Test createCoreDemMemories functionality when memoryKind returns nullptr
/// Verify that createCoreDemMemories return nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemMemories_memoryKind_nullptr )
{
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
}

/// Test createCoreDemMemories functionality when filename returns nullptr
/// Verify that createCoreDemMemories returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemMemories__filename_nullptr )
{
   EXPECT_CALL( m_memoryObj, memoryId() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, memoryKind() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_memoryObj, fileName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "UdsMemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MemoryKind" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "UdsMemoryId" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusAvailabilityMask" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FileName" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemMemories( *m_memoryVector.Get( 0 ) ) );
}

/// Test createCoreDemConfig functionality when snapshotDataFreezeFrameIds, extendedDataRecords, snapshotDataConfigured and agingCycle returns nullptr
/// Verify that config item is created even if snapshotDataFreezeFrameIds, extendedDataRecords, snapshotDataConfigured  and agingCycle are not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventRecords_snapshotDataFreezeFrameIds_extendedDataRecords_snapshotDataConfigured_agingCycle_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, itc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, dtc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, tripCounterAlgorithm() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, tripCounterThreshold() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, agingAllowed() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, agingRequiresTestedCycle() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_eventRecordObj, statusBitHandlingTestFailedSinceLastClear() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, agingThreshold() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, agingCycle() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, severity() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, significance() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataTypeOfRecordNumeration() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataMaxNumberOfRecords() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ITC" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DTC" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterAlgorithm" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OccurrenceCounterProcessing" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingAllowed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingRequiresTestedCycle" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusBitHandlingTestFailedSinceLastClear" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingCycle" ) ).Times( 0 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Severity" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Significance" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OperationCycle" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ImmediateNvDataStorageOnFirstOccurrence" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataTypeOfRecordNumeration" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataMaxNumberOfRecords" ) ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, snapshotDataFreezeFrameIds() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataFreezeFrameIDs" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataCollectionStrategy" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ExtendedDataCollectionStrategy" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemEventRecords( *m_eventRecordVector.Get( 0 ) ) );
}

TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemConfig_eventRecords_snapshotDataFreezeFrameIds_extendedDataRecords_snapshotDataConfigured_agingCycle_nullptr_AgingAllowed_false )
{
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 2 ).WillRepeatedly( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, itc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, dtc() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, tripCounterAlgorithm() ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, tripCounterThreshold() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, agingAllowed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_eventRecordObj, severity() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, significance() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataTypeOfRecordNumeration() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataMaxNumberOfRecords() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ITC" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DTC" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterAlgorithm" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TripCounterThreshold" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OccurrenceCounterProcessing" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingAllowed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingRequiresTestedCycle" ) ).Times( 0 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StatusBitHandlingTestFailedSinceLastClear" ) ).Times( 0 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingThreshold" ) ).Times( 0 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AgingCycle" ) ).Times( 0 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Severity" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Significance" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OperationCycle" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ImmediateNvDataStorageOnFirstOccurrence" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataTypeOfRecordNumeration" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataMaxNumberOfRecords" ) ).Times( 1 );
   EXPECT_CALL( m_eventRecordObj, snapshotDataFreezeFrameIds() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataFreezeFrameIDs" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "SnapshotDataCollectionStrategy" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "ExtendedDataCollectionStrategy" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemEventRecords( *m_eventRecordVector.Get( 0 ) ) );
}

// Test createCoreDemEventRecords functionality when dtcName returns nullptr
/// Verify that createCoreDemEventRecords returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemEventRecords_dtcName_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemEventRecords( *m_eventRecordVector.Get( 0 ) ) );
}

// Test createCoreDemEventRecords functionality when operationCycle returns nullptr
/// Verify that createCoreDemEventRecords returns nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemEventRecords_operationCycle_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, dtcName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );
   EXPECT_CALL( m_eventRecordObj, operationCycle() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemEventRecords( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemExtendedDataRecords functionality when extendedDataName are nullptr
/// Verify that config item is created even if extendedDataName not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemExtendedDataRecords_eventRecords_extendedDataName_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, extendedDataRecords() ).Times( 1 ).WillOnce( Return( &m_extendedDataRecordVector ) );
   EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemExtendedDataRecords( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemSnapshotData functionality when snapshotName are nullptr
/// Verify that config item is created even if snapshotName not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemSnapshotData_eventRecords_snapshotName_nullptr )
{
   EXPECT_CALL( m_eventRecordObj, snapshotDataConfigured() ).Times( 1 ).WillOnce( Return( &m_snapshotDataConfiguredVector ) );
   EXPECT_CALL( m_snapshotDataConfiguredObj, snapshotName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemSnapshotData( *m_eventRecordVector.Get( 0 ) ) );
}

/// Test createCoreDoIpConfig functionality when VINfromDID is true
/// Verify that config item is created
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_VINfromDID_true )
{
   dia::ukernel::MicroCore::s_preventSingletonCreation = false;
   dia::ukernel::MicroCore::s_instance_p               = dia::ukernel::MicroCore::getInstance();
   auto factory_p { ukernel::Factory::getInstance() };

   EXPECT_CALL( *( dia::ukernel::MicroCore::s_instance_p ), getFactory() ).WillOnce( Return( factory_p ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DynamicVinFactoryMethodName" ) ).Times( 1 );
   EXPECT_CALL( m_doIpObj, VINfromDID() ).Times( 1 ).WillOnce( Return( true ) );

   EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
   EXPECT_CALL( m_doIpObj, eid() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, gid() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_doIpObj, vin() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &m_doIpServerVector ) );
   EXPECT_CALL( m_doIpServerObj, aliveCheckResponseTimeout() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, generalInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, initialInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, initialVehicleAnnouncementTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, tcpBufferSize() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, tcpMaxMessageSize() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementInterval() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementRepetition() ).Times( 1 ).WillOnce( Return( 0U ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "UdpBufferSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AliveCheckResponseTimeout" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralInactivityTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialInactivityTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialVehicleAnnouncementTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxUdpRequestPerMessage" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpBufferSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpMaxMessageSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementInterval" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementRepetition" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> m_doIpServerThreadVec;

   m_doIpServerThreadVec.push_back( nullptr );
   EXPECT_CALL( m_doIpServerObj, doIpServerThread() ).Times( 1 ).WillOnce( Return( &m_doIpServerThreadVec ) );

   EXPECT_CALL( m_doIpServerObj, routeNumberToRouteTarget() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpServerObj, testerSaToTesterCfg() ).Times( 1 ).WillOnce( Return( nullptr ) );

   m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
   factory_p->deleteInstance();
   factory_p = nullptr;
   delete dia::ukernel::MicroCore::s_instance_p;
   dia::ukernel::MicroCore::s_instance_p = nullptr;
}

TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_NoEthernetName_abort )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 1 ).WillOnce( Return( nullptr ) );
               m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
            },
      "No Ethernet name is given" );
}


TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_NoDoipServer_abort )
{
   EXPECT_DEATH(
            {
               EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( nullptr ) );
               EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
               EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
               m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
            },
      "DoIP.Server is not configured" );
}

/// Test createCoreDoIpConfig functionality when VINfromDID is false
/// Verify that config item is created
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_VINfromDID_false )
{
   dia::ukernel::MicroCore::s_preventSingletonCreation = false;
   dia::ukernel::MicroCore::s_instance_p               = dia::ukernel::MicroCore::getInstance();
   auto factory_p { ukernel::Factory::getInstance() };

   EXPECT_CALL( *( dia::ukernel::MicroCore::s_instance_p ), getFactory() ).WillOnce( Return( factory_p ) );
   EXPECT_CALL( m_doIpObj, VINfromDID() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DynamicVinFactoryMethodName" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
   EXPECT_CALL( m_doIpObj, eid() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, gid() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_doIpObj, vin() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &m_doIpServerVector ) );
   EXPECT_CALL( m_doIpServerObj, aliveCheckResponseTimeout() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, generalInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, initialInactivityTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, initialVehicleAnnouncementTime() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, tcpBufferSize() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, tcpMaxMessageSize() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementInterval() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpServerObj, vehicleAnnouncementRepetition() ).Times( 1 ).WillOnce( Return( 0U ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "UdpBufferSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "AliveCheckResponseTimeout" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GeneralInactivityTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialInactivityTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InitialVehicleAnnouncementTime" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxUdpRequestPerMessage" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpBufferSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "TcpMaxMessageSize" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementInterval" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "VehicleAnnouncementRepetition" ) ).Times( 1 );

   EXPECT_CALL( m_doIpServerObj, doIpServerThread() ).Times( 1 ).WillOnce( Return( nullptr ) );

   EXPECT_CALL( m_doIpServerObj, routeNumberToRouteTarget() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpServerObj, testerSaToTesterCfg() ).Times( 1 ).WillOnce( Return( nullptr ) );

   m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
   factory_p->deleteInstance();
   factory_p = nullptr;
   delete dia::ukernel::MicroCore::s_instance_p;
   dia::ukernel::MicroCore::s_instance_p = nullptr;
}

/// Test createCoreDoIpConfig functionality when VINfromDID is true but calling to addFactoryMethodGeneric is failed
/// Verify that config item is created
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_addFactoryMethodGeneric_failed )
{
   dia::ukernel::MicroCore::s_preventSingletonCreation = false;
   dia::ukernel::MicroCore::s_instance_p               = dia::ukernel::MicroCore::getInstance();
   auto factory_p { ukernel::Factory::getInstance() };

   // pre-register a method with a duplicated name
   std::string dynamicVinFactoryMethodName { "ReadDynamicVin" };

   EXPECT_EQ( DIA_SUCCESS, factory_p->addFactoryMethodGeneric( dynamicVinFactoryMethodName, nullptr ) );

   EXPECT_CALL( *( dia::ukernel::MicroCore::s_instance_p ), getFactory() ).WillOnce( Return( factory_p ) );
   EXPECT_CALL( m_doIpObj, VINfromDID() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DynamicVinFactoryMethodName" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
   EXPECT_CALL( m_doIpObj, eid() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, gid() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_doIpObj, vin() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIpServer*> doIpServerVec;

   doIpServerVec.push_back( nullptr );
   EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &doIpServerVec ) );

   m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
   factory_p->deleteInstance();
   factory_p = nullptr;
   delete dia::ukernel::MicroCore::s_instance_p;
   dia::ukernel::MicroCore::s_instance_p = nullptr;
}

/// Test createCoreDoIpConfig functionality when getFactory returns nullptr
/// Verify that config item is created
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_VINfromDID_getFactory_nullptr )
{
   dia::ukernel::MicroCore::s_preventSingletonCreation = false;
   dia::ukernel::MicroCore::s_instance_p               = dia::ukernel::MicroCore::getInstance();
   EXPECT_CALL( *( dia::ukernel::MicroCore::s_instance_p ), getFactory() ).WillOnce( Return( nullptr ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "DynamicVinFactoryMethodName" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillRepeatedly( Return( &m_name ) );
   EXPECT_CALL( m_doIpObj, eid() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, gid() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_doIpObj, vin() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIpServer*> doIpServerVec;

   doIpServerVec.push_back( nullptr );
   EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &doIpServerVec ) );

   m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
   delete dia::ukernel::MicroCore::s_instance_p;
   dia::ukernel::MicroCore::s_instance_p = nullptr;
}

/// Test createCoreDoIpConfig functionality when microcore is nullptr
/// Verify that config item is created
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDoIpConfig_microcore_nullptr )
{
   dia::ukernel::MicroCore::s_preventSingletonCreation = true;
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DynamicVinFactoryMethodName" ) ).Times( 1 );

   EXPECT_CALL( m_doIpObj, ethernetName() ).Times( 2 ).WillOnce( Return( &m_name ) );
   EXPECT_CALL( m_doIpObj, eid() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, gid() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, doIpProtocolVersion() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, serverAddress() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( m_doIpObj, port() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( m_doIpObj, vin() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_doIpObj, oemSpecificRoutingActivationResponseBytesUsed() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( m_doIpObj, gidVinStatusByteUsed() ).Times( 1 ).WillOnce( Return( false ) );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "EthernetName" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "BusNumberEthernet" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RouteNumberLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Eid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Gid" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpProtocolVersion" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "DoIpSaLocal" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Port" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Vin" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "GidVinStatusByteUsed" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DoIpServer*> doIpServerVec;

   doIpServerVec.push_back( nullptr );
   EXPECT_CALL( m_doIpObj, doIpServer() ).Times( 1 ).WillOnce( Return( &doIpServerVec ) );
   m_configParserVrteFlatCfg_up->createCoreDoIpConfig( *m_cfg_up, *m_doIpVector.Get( 0U ) );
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
   EXPECT_CALL( m_configItemMock, setAttributeByID( "RecordNumber" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Update" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Trigger" ) ).Times( 1 );

   ASSERT_NE( nullptr, m_configParserVrteFlatCfg_up->createCoreDemExtendedRecord( *m_extendedDataRecordVector.Get( 0 ) ) );
}


/// Test createCoreDemExtendedRecord functionality when extendedDataName is nullptr
/// Verify that no coreDemExtendedRecord is created when extendedDataName is nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemExtendedRecord_extendedDataName_nullptr )
{
   EXPECT_CALL( m_extendedDataRecordObj, recordNumber() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( m_extendedDataRecordObj, extendedDataName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreDemExtendedRecord( *m_extendedDataRecordVector.Get( 0 ) ) );
}

/// Test createCoreDemRecordElements functionality when extendedDataRecord recordName is nullptr
/// Verify that config item is created even if extendedDataRecord recordName is not available
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreDemRecordElements_recordElements_recordName_nullptr )
{
   std::vector<dem::DiagnosticParameter> recordElements;

   EXPECT_CALL( m_extendedDataRecordObj, recordElements() ).Times( 1 ).WillOnce( Return( &m_recordElementVector ) );
   EXPECT_CALL( m_recordElementObj, recordName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_recordElementObj, baseTypeName() ).Times( 1 ).WillOnce( Return( &m_flatbufferDummyString ) );

   m_configParserVrteFlatCfg_up->createCoreDemRecordElements( *m_extendedDataRecordVector.Get( 0 ), recordElements );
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

   m_configParserVrteFlatCfg_up->createCoreDemRecordElements( *m_extendedDataRecordVector.Get( 0 ), recordElements );
   EXPECT_EQ( 0, recordElements.size() );
}

/// Test createDataCollectionStrategies when dia_vrteplugin_dem returns empty container
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createDataCollectionStrategies_dia_vrte_dem_plugin_empty )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginDem*> diaVrtepluginDemVector;

   EXPECT_CALL( m_daemonObj, dia_vrteplugin_dem() ).WillOnce( Return( &diaVrtepluginDemVector ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createDataCollectionStrategies( m_daemonObj ) );
}

/// Test createDataCollectionStrategies when no dia_vrteplugin_dem configuration got
/// Verify that DIA_FAILED is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createDataCollectionStrategies_no_dia_vrte_demplugin_got )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginDem*> diaVrtepluginDemVector;

   diaVrtepluginDemVector.push_back( nullptr );

   EXPECT_CALL( m_daemonObj, dia_vrteplugin_dem() ).WillOnce( Return( &diaVrtepluginDemVector ) );
   ASSERT_EQ( DIA_FAILED, m_configParserVrteFlatCfg_up->createDataCollectionStrategies( m_daemonObj ) );
}

/// Test createThread where first flatbuffer element is nullptr
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createThread_flatBufferFirstElementIsNullptr_return_nullptr )
{
   ARADIAGDFlatBuffer::Thread* flatBuffer_p { nullptr };

   EXPECT_EQ( nullptr, m_configParserVrteFlatCfg_up->createThread( flatBuffer_p ) );
}

/// Test createThread where first flatbuffer element is valid, but the stackSize is invalid
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createThread_InvalidStackSize )
{
   ARADIAGDFlatBuffer::Thread* flatBuffer_p { new ARADIAGDFlatBuffer::Thread() };

   EXPECT_CALL( *flatBuffer_p, stackSize() ).Times( 1 ).WillOnce( Return( 0U ) );
   EXPECT_CALL( *flatBuffer_p, priority() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *flatBuffer_p, scheduler() ).WillRepeatedly( Return( 2 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createThread( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}

/// Test createThread where first flatbuffer element is valid with valid stackSize
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createThread_ValidStackSize )
{
   ARADIAGDFlatBuffer::Thread* flatBuffer_p { new ARADIAGDFlatBuffer::Thread() };

   EXPECT_CALL( *flatBuffer_p, stackSize() ).WillRepeatedly( Return( 100000U ) );
   EXPECT_CALL( *flatBuffer_p, priority() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *flatBuffer_p, scheduler() ).WillRepeatedly( Return( 2 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StackSize" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createThread( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}


/// Test createCoreUdsEngineConfig where first flatbuffer element is nullptr
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsEngineConfig_flatBufferFirstElementIsNullptr_return_nullptr )
{
   ARADIAGDFlatBuffer::UdsEngine* flatBuffer_p { nullptr };

   EXPECT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreUdsEngineConfig( flatBuffer_p ) );
}

/// Test createCoreUdsEngineConfig where first flatbuffer element is valid, but engineThread is nullptr
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsEngineConfig_engineThread_nullptr )
{
   ARADIAGDFlatBuffer::UdsEngine* flatBuffer_p { new ARADIAGDFlatBuffer::UdsEngine() };

   EXPECT_CALL( *flatBuffer_p, engineThread() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *flatBuffer_p, maxTimeValidationAndConfirmation() ).WillRepeatedly( Return( 30000U ) );
   EXPECT_CALL( *flatBuffer_p, maxTimeWaitConfAndQuit() ).WillRepeatedly( Return( 4000U ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeValidationAndConfirmation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeWaitConfAndQuit" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsEngineConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}

/// Test createCoreUdsEngineConfig where first flatbuffer element is valid with missing engineThread
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsEngineConfig_MissingEngineThread )
{
   ARADIAGDFlatBuffer::UdsEngine* flatBuffer_p { new ARADIAGDFlatBuffer::UdsEngine() };

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> diaThreadVector {};

   diaThreadVector.push_back( nullptr );

   EXPECT_CALL( *flatBuffer_p, maxTimeValidationAndConfirmation() ).WillRepeatedly( Return( 30000U ) );
   EXPECT_CALL( *flatBuffer_p, maxTimeWaitConfAndQuit() ).WillRepeatedly( Return( 4000U ) );
   EXPECT_CALL( *flatBuffer_p, engineThread() ).Times( 1 ).WillOnce( Return( &diaThreadVector ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeValidationAndConfirmation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeWaitConfAndQuit" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsEngineConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}

/// Test createCoreUdsEngineConfig where first flatbuffer element is valid with valid engineThread
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsEngineConfig_ValidEngineThread )
{
   ARADIAGDFlatBuffer::UdsEngine* flatBuffer_p { new ARADIAGDFlatBuffer::UdsEngine() };

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> diaThreadVector {};

   ARADIAGDFlatBuffer::Thread* thread_p { new ARADIAGDFlatBuffer::Thread() };

   diaThreadVector.push_back( thread_p );

   EXPECT_CALL( *flatBuffer_p, maxTimeValidationAndConfirmation() ).WillRepeatedly( Return( 3000U ) );
   EXPECT_CALL( *flatBuffer_p, maxTimeWaitConfAndQuit() ).WillRepeatedly( Return( 20000U ) );
   EXPECT_CALL( *thread_p, stackSize() ).WillRepeatedly( Return( 100000U ) );
   EXPECT_CALL( *thread_p, stackSize() ).WillRepeatedly( Return( 100000U ) );
   EXPECT_CALL( *thread_p, priority() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *thread_p, scheduler() ).WillRepeatedly( Return( 2 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StackSize" ) ).Times( 1 );

   EXPECT_CALL( *flatBuffer_p, engineThread() ).Times( 1 ).WillOnce( Return( &diaThreadVector ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeValidationAndConfirmation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeWaitConfAndQuit" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsEngineConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
   delete thread_p;
}

/// Test createCoreUdsServiceHandlerConfig where first flatbuffer element is nullptr
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsServiceHandlerConfig_flatBufferFirstElementIsNullptr_return_nullptr )
{
   ARADIAGDFlatBuffer::UdsServiceHandler* flatBuffer_p { nullptr };

   EXPECT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreUdsServiceHandlerConfig( flatBuffer_p ) );
}

/// Test createCoreUdsServiceHandlerConfig where first flatbuffer element is valid
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsServiceHandlerConfig_engineThread_nullptr )
{
   ARADIAGDFlatBuffer::UdsServiceHandler* flatBuffer_p { new ARADIAGDFlatBuffer::UdsServiceHandler() };

   EXPECT_CALL( *flatBuffer_p, maxProcessingTime() ).WillRepeatedly( Return( 30000U ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxProcessingTime" ) ).Times( 1 );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsServiceHandlerConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}


/// Test createCoreUdsConversationManagerConfig where first flatbuffer element is nullptr
/// Verify that nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConversationManagerConfig_flatBufferFirstElementIsNullptr_return_nullptr )
{
   ARADIAGDFlatBuffer::UdsConversationManager* flatBuffer_p { nullptr };

   EXPECT_EQ( nullptr, m_configParserVrteFlatCfg_up->createCoreUdsConversationManagerConfig( flatBuffer_p ) );
}

/// Test createCoreUdsConversationManagerConfig where first flatbuffer element is valid, but engineThread is nullptr
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConversationManagerConfig_engineThread_nullptr )
{
   ARADIAGDFlatBuffer::UdsConversationManager* flatBuffer_p { new ARADIAGDFlatBuffer::UdsConversationManager() };

   EXPECT_CALL( *flatBuffer_p, udsThread() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsConversationManagerConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}

/// Test createCoreUdsConversationManagerConfig where first flatbuffer element is valid with valid thread
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConversationManagerConfig_ValidThread )
{
   ARADIAGDFlatBuffer::UdsConversationManager* flatBuffer_p { new ARADIAGDFlatBuffer::UdsConversationManager() };

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> threadVec {};
   ARADIAGDFlatBuffer::Thread*                                         thread_p { new ARADIAGDFlatBuffer::Thread() };

   threadVec.push_back( thread_p );

   EXPECT_CALL( *thread_p, stackSize() ).WillRepeatedly( Return( 100000U ) );
   EXPECT_CALL( *thread_p, priority() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *thread_p, scheduler() ).WillRepeatedly( Return( 2 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StackSize" ) ).Times( 1 );

   EXPECT_CALL( *flatBuffer_p, udsThread() ).Times( 1 ).WillOnce( Return( &threadVec ) );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsConversationManagerConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete thread_p;
   delete flatBuffer_p;
}

/// Test createCoreUdsConversationManagerConfig where first flatbuffer element is valid with missing thread
/// Verify that no nullptr is returned
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConversationManagerConfig_MissingThread )
{
   ARADIAGDFlatBuffer::UdsConversationManager* flatBuffer_p { new ARADIAGDFlatBuffer::UdsConversationManager() };

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> threadVec {};

   threadVec.push_back( nullptr );

   EXPECT_CALL( *flatBuffer_p, udsThread() ).Times( 1 ).WillOnce( Return( &threadVec ) );

   auto result { m_configParserVrteFlatCfg_up->createCoreUdsConversationManagerConfig( flatBuffer_p ) };

   ASSERT_NE( nullptr, result );

   delete flatBuffer_p;
}

/// Test createCoreUCoreConfig where engineThread is nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUCoreConfig_engineThread_nullptr )
{
   ARADIAGDFlatBuffer::uCore flatBuffer;

   EXPECT_CALL( flatBuffer, uCoreThread() ).Times( 1 ).WillOnce( Return( nullptr ) );

   m_configParserVrteFlatCfg_up->createCoreUCoreConfig( *m_cfg_up, flatBuffer );
}

/// Test createCoreUCoreConfig with missing Thread
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUCoreConfig_MissingThread )
{
   ARADIAGDFlatBuffer::uCore flatBuffer;

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> diaThreadVector {};

   diaThreadVector.push_back( nullptr );

   EXPECT_CALL( flatBuffer, uCoreThread() ).Times( 1 ).WillOnce( Return( &diaThreadVector ) );

   m_configParserVrteFlatCfg_up->createCoreUCoreConfig( *m_cfg_up, flatBuffer );
}

/// Test createCoreUCoreConfig with valid Thread
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUCoreConfig_ValidThread )
{
   ARADIAGDFlatBuffer::uCore flatBuffer;

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Thread*> diaThreadVector {};

   ARADIAGDFlatBuffer::Thread* thread_p { new ARADIAGDFlatBuffer::Thread() };

   diaThreadVector.push_back( thread_p );

   EXPECT_CALL( *thread_p, stackSize() ).WillRepeatedly( Return( 100000U ) );
   EXPECT_CALL( *thread_p, priority() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *thread_p, scheduler() ).WillRepeatedly( Return( 2 ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Scheduler" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "Priority" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "StackSize" ) ).Times( 1 );

   EXPECT_CALL( flatBuffer, uCoreThread() ).Times( 1 ).WillOnce( Return( &diaThreadVector ) );

   m_configParserVrteFlatCfg_up->createCoreUCoreConfig( *m_cfg_up, flatBuffer );

   delete thread_p;
}

/// Test createCoreUdsConfig where udsEngine, udsServiceHandler and udsConversationManager are nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConfig_udsEngine_SrvHdnl_andConvManager_nullptr )
{
   ARADIAGDFlatBuffer::Uds flatBuffer;

   EXPECT_CALL( flatBuffer, udsEngine() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( flatBuffer, udsServiceHandler() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( flatBuffer, udsConversationManager() ).Times( 1 ).WillOnce( Return( nullptr ) );

   m_configParserVrteFlatCfg_up->createCoreUdsConfig( *m_cfg_up, flatBuffer );
}


/// Test createCoreUdsConfig where all elements are present, but nullptr
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConfig_elements_present_but_nullptr )
{
   ARADIAGDFlatBuffer::Uds flatBuffer;

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsEngine*> engineVec;

   engineVec.push_back( nullptr );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsServiceHandler*> serviceHandlerVec;

   serviceHandlerVec.push_back( nullptr );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsConversationManager*> conversationManagerVec;

   conversationManagerVec.push_back( nullptr );

   EXPECT_CALL( flatBuffer, udsEngine() ).Times( 1 ).WillOnce( Return( &engineVec ) );
   EXPECT_CALL( flatBuffer, udsServiceHandler() ).Times( 1 ).WillOnce( Return( &serviceHandlerVec ) );
   EXPECT_CALL( flatBuffer, udsConversationManager() ).Times( 1 ).WillOnce( Return( &conversationManagerVec ) );

   m_configParserVrteFlatCfg_up->createCoreUdsConfig( *m_cfg_up, flatBuffer );
}

/// Test createCoreUdsConfig where all elements are valid
TEST_F( dia_ConfigParserVrteFlatCfg_UT, createCoreUdsConfig_elements_valid )
{
   ARADIAGDFlatBuffer::Uds flatBuffer;

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsEngine*> engineVec;

   ARADIAGDFlatBuffer::UdsEngine* engine_p { new ARADIAGDFlatBuffer::UdsEngine() };

   engineVec.push_back( engine_p );

   EXPECT_CALL( *engine_p, maxTimeValidationAndConfirmation() ).WillRepeatedly( Return( 30000U ) );
   EXPECT_CALL( *engine_p, maxTimeWaitConfAndQuit() ).WillRepeatedly( Return( 4000U ) );
   EXPECT_CALL( *engine_p, engineThread() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeValidationAndConfirmation" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxTimeWaitConfAndQuit" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsServiceHandler*> serviceHandlerVec;
   ARADIAGDFlatBuffer::UdsServiceHandler*                                         serviceHandler_p { new ARADIAGDFlatBuffer::UdsServiceHandler() };

   serviceHandlerVec.push_back( serviceHandler_p );

   EXPECT_CALL( *serviceHandler_p, maxProcessingTime() ).WillRepeatedly( Return( 30000U ) );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "MaxProcessingTime" ) ).Times( 1 );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::UdsConversationManager*> conversationManagerVec;
   ARADIAGDFlatBuffer::UdsConversationManager*                                         conversationManager_p { new ARADIAGDFlatBuffer::UdsConversationManager() };

   conversationManagerVec.push_back( conversationManager_p );

   EXPECT_CALL( *conversationManager_p, udsThread() ).WillRepeatedly( Return( nullptr ) );

   EXPECT_CALL( flatBuffer, udsEngine() ).Times( 1 ).WillOnce( Return( &engineVec ) );
   EXPECT_CALL( flatBuffer, udsServiceHandler() ).Times( 1 ).WillOnce( Return( &serviceHandlerVec ) );
   EXPECT_CALL( flatBuffer, udsConversationManager() ).Times( 1 ).WillOnce( Return( &conversationManagerVec ) );

   m_configParserVrteFlatCfg_up->createCoreUdsConfig( *m_cfg_up, flatBuffer );

   delete engine_p;
   delete serviceHandler_p;
   delete conversationManager_p;
}

} // namespace flatcfg

} // namespace vrte

} // namespace dia
