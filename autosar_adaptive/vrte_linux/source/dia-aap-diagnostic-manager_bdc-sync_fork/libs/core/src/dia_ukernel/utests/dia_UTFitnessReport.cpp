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
 */

#include <unistd.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_FitnessReport.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTFitnessReport
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   };
   void TearDown() override
   {
   };

protected:
};

//-----------------------------------------------------------------------------

TEST_F( UTFitnessReport, test_logCsv_BadCase )
{
   std::stringstream                               sstream {};
   std::map<UID, std::shared_ptr<FitnessFunction>> emptyFitnessFunctionRepository;
   FitnessReport                                   fitnessReport;

   fitnessReport.logCsv( emptyFitnessFunctionRepository, sstream );
}

//-----------------------------------------------------------------------------

TEST_F( UTFitnessReport, test_save_badCase )
{
   std::stringstream sstream { "Test" };
   FitnessReport     fitnessReport;

   fitnessReport.save( sstream, "invalidPath" );
}

} // namespace ukernel

} // namespace dia
