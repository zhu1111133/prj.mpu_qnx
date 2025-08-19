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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_IDemListener.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemTypes.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace dem {

class TestObjectDemListener
   : public IDemListenerImpl
{
};

class UTIDemListener
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestObjectDemListener> m_testObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemListener::SetUp()
{
   m_testObj_sp = std::make_shared<TestObjectDemListener>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemListener::TearDown()
{
   m_testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIDemListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_testObj_sp->vOnError( DIA_SUCCESS );
   m_testObj_sp->vOnEventReportProcessed( DIA_SUCCESS );
   m_testObj_sp->vOnClose();
   m_testObj_sp->vOnClearResult();
   m_testObj_sp->vOnClearError( DIA_SUCCESS );
   m_testObj_sp->vOnControlDTCSettingResult( 0U );

   std::list<dem::ReadResult> tmpReadResultList;

   m_testObj_sp->vOnReadDTCbyStatusMaskResult( 1U, 0U, tmpReadResultList );
   m_testObj_sp->vOnReadSupportedDTCResult( 0U, tmpReadResultList );
   m_testObj_sp->vOnReadDTCFaultDetectionCounterResult( tmpReadResultList );
   m_testObj_sp->vOnGetExtDataByDTCNumberResult( 0U, 1U, {} );

   int8_t l_FaultDetectionCounter { 1U };

   m_testObj_sp->vOnGetFDCByDTCResult( 0U, l_FaultDetectionCounter );
   m_testObj_sp->vOnGetFDCByITCResult( 0U, l_FaultDetectionCounter );

   uint8_t const l_Status { 1U };

   m_testObj_sp->vOnGetStatusByDTCResult( 1U, 0U, l_Status );
   m_testObj_sp->vOnGetStatusByITCResult( 0U, l_Status );

   m_testObj_sp->vOnGetNumberOfDTCByStatusMaskResult( 0U, 1U );

   std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const l_SnapShotDataVector;

   m_testObj_sp->vOnGetSnapShotDataByDTCNumberResult( 1U, 0U, 1U, l_SnapShotDataVector );

   std::list<IErrorLogSnapshotIdResult> const l_SnapShotId;

   m_testObj_sp->vOnGetSnapShotIdentificationResult( l_SnapShotId );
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
