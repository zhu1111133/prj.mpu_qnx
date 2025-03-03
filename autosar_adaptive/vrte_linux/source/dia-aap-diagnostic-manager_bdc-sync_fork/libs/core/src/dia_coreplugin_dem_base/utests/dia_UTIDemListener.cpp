/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_IDemListener.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_dem_types.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace dem {

class TestObjectDemListener
   : public IDemListenerImpl
{
};

class TestObjectDem
   : public IDem
{
public:
   MOCK_METHOD0( finalize, tDiaResult() );
   MOCK_METHOD1( reportTestResult, tDiaResult( std::shared_ptr<dem::TestReport> ) );
   MOCK_METHOD2( clearDTC, tDiaResult( std::vector<uint16_t> const&, uint32_t const ) );
   MOCK_METHOD2( getStatusByDTC, tDiaResult( uint16_t const, uint32_t const ) );
   MOCK_METHOD2( getStatusByITC, tDiaResult( uint16_t const, uint32_t const ) );
   MOCK_METHOD2( getDTCbyStatusMask, tDiaResult( uint16_t const, uint8_t const ) );
   MOCK_METHOD2( getNumberOfDTCByStatusMask, tDiaResult( uint16_t const, uint8_t const ) );
   MOCK_METHOD1( getSupportedDTC, tDiaResult( uint16_t const ) );
   MOCK_METHOD2( controlDTCSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
   MOCK_METHOD1( getFDCByDTC, tDiaResult( uint32_t ) );
   MOCK_METHOD1( getFDCByITC, tDiaResult( uint32_t ) );
   MOCK_METHOD3( getSnapShotDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const ) );
   MOCK_METHOD1( getSnapShotIdentification, tDiaResult( uint16_t const ) );
   MOCK_METHOD3( getExtendedDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const ) );
   MOCK_METHOD1( postMessage, tDiaResult( std::shared_ptr<ukernel::Event> ) );
};

class UTIDemListener
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestObjectDemListener> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemListener::SetUp()
{
   m_TestObj = std::make_shared<TestObjectDemListener>();
   ASSERT_NE( nullptr, m_TestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemListener::TearDown()
{
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIDemListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_TestObj->vOnError( DIA_SUCCESS );
   m_TestObj->vOnEventReportProcessed( DIA_SUCCESS );
   m_TestObj->vOnClose();
   m_TestObj->vOnClearResult();
   m_TestObj->vOnClearError( DIA_SUCCESS );
   m_TestObj->vOnControlDTCSettingResult( 0U );

   std::list<dem::ReadResult> tmpReadResultList;

   m_TestObj->vOnReadDTCbyStatusMaskResult( 1U, 0U, tmpReadResultList );

   int8_t l_FaultDetectionCounter { 1U };

   m_TestObj->vOnGetFDCByDTCResult( 0U, l_FaultDetectionCounter );
   m_TestObj->vOnGetFDCByITCResult( 0U, l_FaultDetectionCounter );

   uint8_t const l_Status { 1U };

   m_TestObj->vOnGetStatusByDTCResult( 1U, 0U, l_Status );
   m_TestObj->vOnGetStatusByITCResult( 0U, l_Status );

   m_TestObj->vOnGetNumberOfDTCByStatusMaskResult( 0U, 1U );

   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const l_SnapShotDataVector;

   m_TestObj->vOnGetSnapShotDataByDTCNumberResult( 1U, 0U, 1U, l_SnapShotDataVector );

   std::list<IErrorLogSnapshotIdResult> const l_SnapShotId;

   m_TestObj->vOnGetSnapShotIdentificationResult( l_SnapShotId );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No crash
TEST_F( UTIDemListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue_IDem )
{
   IErrorLogSnapshotIdResult obj1( 3U, 2U );
   IErrorLogSnapshotIdResult obj2( 0U, 0U );

   ASSERT_EQ( 3U, obj1.dtc );
   ASSERT_EQ( 2U, obj1.recNo );
   ASSERT_EQ( 0U, obj2.dtc );
   ASSERT_EQ( 0U, obj2.recNo );

   // testing = operator
   obj2 = obj1;

   // obj2 values are updated with obj1
   ASSERT_EQ( 3U, obj2.dtc );
   ASSERT_EQ( 2U, obj2.recNo );
}

} // namespace dem

} // namespace dia
