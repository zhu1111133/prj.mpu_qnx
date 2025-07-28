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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_DemTestReport.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemTestReport
   : public ::testing::Test
{
public:


protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

void UTDemTestReport::SetUp( void )
{
}

void UTDemTestReport::TearDown( void )
{
}

TEST_F( UTDemTestReport, queryTestReportObj )
{
   // dummy ITC code
   const ITC   l_itc           = 0x01;
   TestReport* lpDemTestReport = new TestReport( l_itc, TestReportStatus::NONE );

   ASSERT_EQ( l_itc, lpDemTestReport->getITC() );
   ASSERT_EQ( static_cast<DTC>( 0 ), lpDemTestReport->getDTC() );
   ASSERT_EQ( TestReportStatus::NONE, lpDemTestReport->getStatus() );

   delete lpDemTestReport;
   lpDemTestReport = nullptr;
}

TEST_F( UTDemTestReport, setAndQueryTestReportObj )
{
   TestReport* lpDemTestReport = new TestReport();

   // dummy ITC code
   const ITC tmp_itc = 0x01;

   lpDemTestReport->setITC( tmp_itc );
   ASSERT_EQ( tmp_itc, lpDemTestReport->getITC() );

   // dummy DTC code
   const DTC tmp_dtc = 0x01;

   lpDemTestReport->setDTC( tmp_dtc );
   ASSERT_EQ( tmp_dtc, lpDemTestReport->getDTC() );

   lpDemTestReport->setDynamic( true );
   ASSERT_TRUE( lpDemTestReport->isDynamic() );
   lpDemTestReport->setDynamic( false );
   ASSERT_FALSE( lpDemTestReport->isDynamic() );

   lpDemTestReport->setStatus( TestReportStatus::PASSED );
   ASSERT_EQ( TestReportStatus::PASSED, lpDemTestReport->getStatus() );

   ASSERT_EQ( static_cast<uint32_t>( 0 ), lpDemTestReport->getTimestamp() );

   lpDemTestReport->setTimestamp( 101 );
   ASSERT_EQ( static_cast<uint32_t>( 101 ), lpDemTestReport->getTimestamp() );

   delete lpDemTestReport;
   lpDemTestReport = nullptr;
}

} // namespace dem

} // namespace dia
