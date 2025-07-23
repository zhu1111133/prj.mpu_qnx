/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_FitnessFunctionUdsRequest.h>
#include <dia_MeteringPoint.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

class FitnessFunctionUdsRequestAdapter
   : public FitnessFunctionUdsRequest,
     virtual public std::enable_shared_from_this<FitnessFunctionUdsRequestAdapter>
{
public:
   FitnessFunctionUdsRequestAdapter()
      : FitnessFunctionUdsRequest()
   {
   }

   ~FitnessFunctionUdsRequestAdapter()
   {
   }

   // adapter method
   vectorOfUidTuple_t sort( std::map<UID, std::pair<UID, std::string>> const& f_Map )
   {
      return FitnessFunction::sort( f_Map );
   }

   std::map<UID, std::pair<UID, std::string>> & mock_Get_m_meteringPointUids()
   {
      return m_meteringPointUids;
   }

   UID getFitnessFunctionUid() const override
   {
      return METERPT_FITNESS_FUNC_STARTUP;
   }

   void mock_logCsv( std::stringstream& f_sStream ) const
   {
      FitnessFunction::logCsv( f_sStream );
   }

   std::map<uint32_t, std::shared_ptr<FitnessData>> const& get_m_measurementData()
   {
      return FitnessFunctionUdsRequest::m_measurementData;
   }

   bool const& isMeasurementStarted()
   {
      return FitnessFunctionUdsRequest::m_isMeasurementStarted;
   }
};

// ------------------------------------------------------------------------------------------------

class UTFitnessFunctionUdsRequest
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with wrong
///    received and sent metering point data
///
/// Expected result:
///    Measurement not started
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgReceivedMeteringPointWrongData )
{
   FitnessFunctionUdsRequestAdapter testObject;

   UID const            testUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          meteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> data { 0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U };

   auto meterPoint = std::make_shared<MeteringPointGeneric>( testUID, meteringPointName, data );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( meterPoint );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData { 0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U };

   auto sentMeterPoint = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData );

   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement failed to stopped with wrong received msg, measurement data is empty
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with correct
///    received metering point data
///
/// Expected result:
///    Measurement started
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgReceivedMeteringPointCorrectData )
{
   FitnessFunctionUdsRequestAdapter testObject;

   UID const            testUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          meteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> data { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto meterPoint = std::make_shared<MeteringPointGeneric>( testUID, meteringPointName, data );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( meterPoint );

   // measurement started with received msg
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with wrong
///    sent metering point data
///
/// Expected result:
///    Measurement started but not stopped successfully, measurement data is empty
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgSentMeteringPointWrongData )
{
   FitnessFunctionUdsRequestAdapter testObject;

   UID const            recTestUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          recMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> recData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto recMeterPoint = std::make_shared<MeteringPointGeneric>( recTestUID, recMeteringPointName, recData );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( recMeterPoint );

   // measurement started with received msg
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData { 0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U };

   auto sentMeterPoint = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData );

   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement failed to stopped with wrong sent msg, measurement data is empty
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with short
///    sent metering point data
///
/// Expected result:
///    Measurement started but stopped with empty measurement data
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgSentdMeteringPointShortData )
{
   FitnessFunctionUdsRequestAdapter testObject;

   // DoIp receive msg
   UID const            recTestUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          recMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> recData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto recMeterPoint = std::make_shared<MeteringPointGeneric>( recTestUID, recMeteringPointName, recData );

   auto recMeasureTime = std::make_unique<MeasurementTimes>();

   recMeasureTime->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime ) );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( recMeterPoint );

   // measurement started with received msg
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   // DoIp sent out response
   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto sentMeterPoint = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData );

   auto sentMeasureTime = std::make_unique<MeasurementTimes>();

   sentMeasureTime->measure();
   sentMeterPoint->addMeasurement( sentMeterPoint->getUID(), std::move( sentMeasureTime ) );

   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement stopped with empty measurement data (because Data size is less than 14)
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   std::stringstream stream;

   testObject.logCsv( stream );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with correct
///    received and sent metering point data
///
/// Expected result:
///    Measurement started and then stopped with valid measurementData
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgSentdMeteringPointCorrectData_dataRecordExisted )
{
   FitnessFunctionUdsRequestAdapter testObject;

   // DoIp receive msg
   UID const            recTestUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          recMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> recData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto recMeterPoint = std::make_shared<MeteringPointGeneric>( recTestUID, recMeteringPointName, recData );

   auto recMeasureTime_1 = std::make_unique<MeasurementTimes>();

   recMeasureTime_1->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_1 ) );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( recMeterPoint );

   // measurement started with received msg
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   // DoIp sent out response
   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x52U, 13U };

   auto sentMeterPoint = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData );

   auto sentMeasureTime_1 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_1->measure();
   sentMeterPoint->addMeasurement( sentMeterPoint->getUID(), std::move( sentMeasureTime_1 ) );

   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement stopped after sent msg, measurement data is valid with 1 record
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 1U, testObject.get_m_measurementData().size() );

   // 2nd call with same parameters
   auto recMeasureTime_2 = std::make_unique<MeasurementTimes>();

   recMeasureTime_2->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_2 ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   auto sentMeasureTime_2 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_2->measure();
   sentMeterPoint->addMeasurement( sentMeterPoint->getUID(), std::move( sentMeasureTime_2 ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement stopped after sent msg, measurement data is valid with same 1 record
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 1U, testObject.get_m_measurementData().size() );

   std::stringstream stream;

   testObject.logCsv( stream );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with correct
///    received and sent msg for multiple SIDs for coverage purpose
///
/// Expected result:
///    Measurement started and then stopped with valid measurementData
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgSentdMeteringPointCorrectData_multipleSids )
{
   FitnessFunctionUdsRequestAdapter testObject;

   // DoIp receive msg
   UID const            recTestUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          recMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> recData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto recMeterPoint = std::make_shared<MeteringPointGeneric>( recTestUID, recMeteringPointName, recData );

   // SID 0x10
   auto recMeasureTime_0x10 = std::make_unique<MeasurementTimes>();

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   recMeasureTime_0x10->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x10 ) );

   testObject.onFitnessParameterUpdate( recMeterPoint );

   // DoIp sent out response
   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData_0x10 { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x50U, 13U };

   auto sentMeterPoint_0x10 = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x10 );

   auto sentMeasureTime_0x10 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x10->measure();
   sentMeterPoint_0x10->addMeasurement( sentMeterPoint_0x10->getUID(), std::move( sentMeasureTime_0x10 ) );

   testObject.onFitnessParameterUpdate( sentMeterPoint_0x10 );

   // SID 0x11
   auto recMeasureTime_0x11 = std::make_unique<MeasurementTimes>();

   recMeasureTime_0x11->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x11 ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0x11 { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x51U, 13U };
   auto                 sentMeterPoint_0x11 = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x11 );

   auto sentMeasureTime_0x11 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x11->measure();
   sentMeterPoint_0x11->addMeasurement( sentMeterPoint_0x11->getUID(), std::move( sentMeasureTime_0x11 ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0x11 );

   // SID 0xBA
   auto recMeasureTime_0xBA = std::make_unique<MeasurementTimes>();

   recMeasureTime_0xBA->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0xBA ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0xBA { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0xFAU, 13U };
   auto                 sentMeterPoint_0xBA = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0xBA );

   auto sentMeasureTime_0xBA = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0xBA->measure();
   sentMeterPoint_0xBA->addMeasurement( sentMeterPoint_0xBA->getUID(), std::move( sentMeasureTime_0xBA ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0xBA );

   // SID 0xBB
   auto recMeasureTime_0xBB = std::make_unique<MeasurementTimes>();

   recMeasureTime_0xBB->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0xBB ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0xBB { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0xFBU, 13U };
   auto                 sentMeterPoint_0xBB = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0xBB );

   auto sentMeasureTime_0xBB = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0xBB->measure();
   sentMeterPoint_0xBB->addMeasurement( sentMeterPoint_0xBB->getUID(), std::move( sentMeasureTime_0xBB ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0xBB );

   // SID 0xBE
   auto recMeasureTime_0xBE = std::make_unique<MeasurementTimes>();

   recMeasureTime_0xBE->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0xBE ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0xBE { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0xFEU, 13U };
   auto                 sentMeterPoint_0xBE = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0xBE );

   auto sentMeasureTime_0xBE = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0xBE->measure();
   sentMeterPoint_0xBE->addMeasurement( sentMeterPoint_0xBE->getUID(), std::move( sentMeasureTime_0xBE ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0xBE );

   // SID 0x22
   auto recMeasureTime_0x22 = std::make_unique<MeasurementTimes>();

   recMeasureTime_0x22->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x22 ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0x22 { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x62U, 13U };
   auto                 sentMeterPoint_0x22 = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x22 );

   auto sentMeasureTime_0x22 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x22->measure();
   sentMeterPoint_0x22->addMeasurement( sentMeterPoint_0x22->getUID(), std::move( sentMeasureTime_0x22 ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0x22 );

   // SID 0x2E
   auto recMeasureTime_0x2E = std::make_unique<MeasurementTimes>();

   recMeasureTime_0x2E->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x2E ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0x2E { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x6EU, 13U };
   auto                 sentMeterPoint_0x2E = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x2E );

   auto sentMeasureTime_0x2E = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x2E->measure();
   sentMeterPoint_0x2E->addMeasurement( sentMeterPoint_0x2E->getUID(), std::move( sentMeasureTime_0x2E ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0x2E );

   // SID 0x2F
   auto recMeasureTime_0x2F = std::make_unique<MeasurementTimes>();

   recMeasureTime_0x2F->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x2F ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0x2F { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x6FU, 13U };
   auto                 sentMeterPoint_0x2F = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x2F );

   auto sentMeasureTime_0x2F = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x2F->measure();
   sentMeterPoint_0x2F->addMeasurement( sentMeterPoint_0x2F->getUID(), std::move( sentMeasureTime_0x2F ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0x2F );

   // SID 0x31
   auto recMeasureTime_0x31 = std::make_unique<MeasurementTimes>();

   recMeasureTime_0x31->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureTime_0x31 ) );
   testObject.onFitnessParameterUpdate( recMeterPoint );

   std::vector<uint8_t> sentData_0x31 { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x71U, 13U };
   auto                 sentMeterPoint_0x31 = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData_0x31 );

   auto sentMeasureTime_0x31 = std::make_unique<MeasurementTimes>();

   sentMeasureTime_0x31->measure();
   sentMeterPoint_0x31->addMeasurement( sentMeterPoint_0x31->getUID(), std::move( sentMeasureTime_0x31 ) );
   testObject.onFitnessParameterUpdate( sentMeterPoint_0x31 );

   // measurement stopped after sent msg, measurement data is valid with more than 1 records
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_LT( 1U, testObject.get_m_measurementData().size() );

   std::stringstream stream;

   testObject.logCsv( stream );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() with no time measurement in
///    received and sent metering point data
///
/// Expected result:
///    Measurement started and then stopped with empty measurementData
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgSentdMeteringPoint_noMeasureTime )
{
   FitnessFunctionUdsRequestAdapter testObject;

   // DoIp receive msg
   UID const            recTestUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          recMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> recData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U };

   auto recMeterPoint = std::make_shared<MeteringPointGeneric>( recTestUID, recMeteringPointName, recData );

   auto recMeasureCcr = std::make_unique<MeasurementCcr>();

   recMeasureCcr->measure();
   recMeterPoint->addMeasurement( recMeterPoint->getUID(), std::move( recMeasureCcr ) );

   // measurement not started
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   testObject.onFitnessParameterUpdate( recMeterPoint );

   // measurement started with received msg
   EXPECT_TRUE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   // DoIp sent out response
   UID const            sentTestUID { METERPT_HANDLE_DOIP_MSG_SENT };
   std::string          sentMeteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> sentData { 0U, 0U, 0x80U, 0x01U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 0x12U, 13U };

   auto sentMeterPoint = std::make_shared<MeteringPointGeneric>( sentTestUID, sentMeteringPointName, sentData );

   auto sentMeasureCcr = std::make_unique<MeasurementCcr>();

   sentMeasureCcr->measure();
   sentMeterPoint->addMeasurement( sentMeterPoint->getUID(), std::move( sentMeasureCcr ) );

   testObject.onFitnessParameterUpdate( sentMeterPoint );

   // measurement stopped after sent msg with empty measurement data because no time measurement
   EXPECT_FALSE( testObject.isMeasurementStarted() );
   EXPECT_EQ( 0U, testObject.get_m_measurementData().size() );

   std::stringstream stream;

   testObject.logCsv( stream );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() for coverage purpose
///
/// Expected result:
///    Nothing
TEST_F( UTFitnessFunctionUdsRequest, onFitnessParameterUpdate_nullptr )
{
   FitnessFunctionUdsRequest testObject;
   auto                      meterPoint = nullptr;

   testObject.onFitnessParameterUpdate( meterPoint );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() for coverage purpose
///
/// Expected result:
///    Nothing
TEST_F( UTFitnessFunctionUdsRequest, doIpMsgReceivedMeteringPointEmptyData )
{
   FitnessFunctionUdsRequest testObject;

   UID const            testUID { METERPT_HANDLE_DOIP_MSG_RECEIVED };
   std::string          meteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> data {};

   auto meterPoint = std::make_shared<MeteringPointGeneric>( testUID, meteringPointName, data );

   testObject.onFitnessParameterUpdate( meterPoint );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of onFitnessParameterUpdate() for coverage purpose
///
/// Expected result:
///    Nothing
TEST_F( UTFitnessFunctionUdsRequest, onFitnessParameterUpdate_invalidMeteringPoint )
{
   FitnessFunctionUdsRequest testObject;

   UID const            testUID { METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE };
   std::string          meteringPointName { "UTFitnessFunction" };
   std::vector<uint8_t> data { 0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U };

   auto meterPoint = std::make_shared<MeteringPointGeneric>( testUID, meteringPointName, data );

   testObject.onFitnessParameterUpdate( meterPoint );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of updateHistogram() for coverage purpose
///
/// Expected result:
///    Data array is not updated
TEST_F( UTFitnessFunctionUdsRequest, updateHistogram_invalidParameters )
{
   FitnessFunctionUdsRequest::FitnessData testObject;
   uint32_t                               dataArray[1U] { 0U };

   std::vector<double> vecThresholds { 0. };

   testObject.updateHistogram( 0., vecThresholds, dataArray, 1U );

   EXPECT_EQ( 0U, dataArray[0U] );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of updateHistogram() for coverage purpose
///
/// Expected result:
///    Data array is updated
TEST_F( UTFitnessFunctionUdsRequest, updateHistogram_aboveUpperEnd )
{
   FitnessFunctionUdsRequest::FitnessData testObject;
   uint32_t                               dataArray[FitnessFunctionUdsRequest::FitnessData::NUM_OF_HISTOGRAM_COLUMNS] { 0U };

   std::vector<double> vecThresholds { 0., 1., 2., 3., 4., 5., 6. };

   testObject.updateHistogram( 7., vecThresholds, dataArray, FitnessFunctionUdsRequest::FitnessData::NUM_OF_HISTOGRAM_COLUMNS );

   EXPECT_EQ( 1U, dataArray[FitnessFunctionUdsRequest::FitnessData::NUM_OF_HISTOGRAM_COLUMNS - 1] );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
