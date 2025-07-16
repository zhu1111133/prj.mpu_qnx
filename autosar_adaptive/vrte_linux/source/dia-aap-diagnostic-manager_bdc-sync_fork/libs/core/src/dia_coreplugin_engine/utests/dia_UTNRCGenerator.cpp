/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"

#include <dia_NRCGenerator.h>
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>

using namespace ::testing;

namespace dia {

namespace engine {

// ----------------------------------------------------------------------------------------------------------------- //

class UTNRCGenerator
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTNRCGenerator::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTNRCGenerator::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTNRCGenerator, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   std::vector<tArgsType> testVector;
   ukernel::Factory*      pFactory   = ukernel::getInstanceOfFactory();
   ukernel::MicroCore*    pMicroCore = ukernel::createInstanceOfMicroCore( *pFactory );

   ASSERT_NE( nullptr, pMicroCore );

   ServiceHandler* myTestServiceHandler = getInstanceOfNRCGenerator( DIA_SUCCESS );

   EXPECT_NE( nullptr, myTestServiceHandler );
   releaseInstanceOfNRCGenerator( DIA_SUCCESS );

   releaseInstanceOfNRCGenerator( DIA_FAILED );

   myTestServiceHandler = getInstanceOfNRCGenerator( DIA_SUCCESS );
   releaseInstancesOfNRCGenerator();

   pMicroCore = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
