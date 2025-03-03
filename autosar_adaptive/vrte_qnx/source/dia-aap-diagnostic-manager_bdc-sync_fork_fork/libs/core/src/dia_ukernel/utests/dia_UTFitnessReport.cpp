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
#include <dia_FitnessReport.h>
#include <dia_MeteringPoint.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTFitnessReport
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }

protected:
};

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessReport, test_logCsv_BadCase )
{
   std::stringstream                               sstream {};
   std::map<UID, std::shared_ptr<FitnessFunction>> emptyFitnessFunctionRepository;
   FitnessReport                                   fitnessReport;

   fitnessReport.logCsv( emptyFitnessFunctionRepository, sstream );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessReport, test_logCsv_FitnessFunctionRepository_contains_nullptr )
{
   std::stringstream                               sstream { "Test" };
   std::map<UID, std::shared_ptr<FitnessFunction>> fitnessFunctionRepository;
   FitnessReport                                   fitnessReport;

   fitnessFunctionRepository[0U] = nullptr;
   fitnessReport.logCsv( fitnessFunctionRepository, sstream );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessReport, test_save_badCase )
{
   std::stringstream sstream { "Test" };
   FitnessReport     fitnessReport;

   fitnessReport.save( sstream, "invalidPath" );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of FitnessParameterListener
TEST_F( UTFitnessReport, test_onFitnessParameterUpdate )
{
   // create an instance of FitnessParameterListener
   auto fitnessParameterListener_sp = std::make_shared<FitnessParameterListener>();

   // call onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name )
   fitnessParameterListener_sp->onFitnessParameterUpdate( 1U, 2U, "test" );

   // call onFitnessParameterUpdate( std::shared_ptr<MeteringPoint> f_meteringPoint_sp )
   auto meteringPoint_sp = std::make_shared<MeteringPoint>( 1U );

   fitnessParameterListener_sp->onFitnessParameterUpdate( meteringPoint_sp );
}

} // namespace ukernel

} // namespace dia
