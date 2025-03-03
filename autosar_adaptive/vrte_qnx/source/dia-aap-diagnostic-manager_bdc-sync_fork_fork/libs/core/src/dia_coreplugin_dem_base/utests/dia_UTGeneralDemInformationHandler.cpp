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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_MockPersistenceManager.h"
#include <dia_MockDemOperationCycleManager.h>
#include <dia_GeneralDemInformationHandler.h>

namespace dia {

namespace dem {

class UTDGeneralDemInformationHandler
   : public ::testing::Test
{
public:
   UTDGeneralDemInformationHandler()
   {
   }

   ~UTDGeneralDemInformationHandler()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDGeneralDemInformationHandler::SetUp()
{
}

void UTDGeneralDemInformationHandler::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, load_emptyVector )
{
   GeneralDemInformationHandler   handler;
   std::vector<uint8_t>           sourceVec {};
   std::vector<uint8_t>::iterator iter { sourceVec.begin() };

   EXPECT_EQ( sourceVec.end(), handler.load( sourceVec, iter ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, load_vectorWith200Zeroes )
{
   GeneralDemInformationHandler   handler;
   std::vector<uint8_t>           sourceVec( 200U, 0U );
   std::vector<uint8_t>::iterator iter { sourceVec.begin() };

   iter = handler.load( sourceVec, iter );
   EXPECT_EQ( sourceVec.begin() + 28U, iter );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, load_vectorWith2000ElementsAndHighNumberOfOperationCycles )
{
   GeneralDemInformationHandler   handler;
   std::vector<uint8_t>           sourceVec( 2000U, 1U );
   std::vector<uint8_t>::iterator iter { sourceVec.begin() };

   for(size_t index { 0U }; index < 27U; ++index)
   {
      sourceVec[index] = 0U;
   }

   for(size_t index { 1000U }; index < sourceVec.size(); ++index)
   {
      sourceVec[index] = 0U;
   }

   iter = handler.load( sourceVec, iter );
   EXPECT_EQ( sourceVec.begin() + 2000U, iter );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, load_vectorWith200ElementsAnd10OperationCycles )
{
   GeneralDemInformationHandler   handler;
   std::vector<uint8_t>           sourceVec( 200U, 1U );
   std::vector<uint8_t>::iterator iter { sourceVec.begin() };

   for(size_t index { 0U }; index < 37U; ++index)
   {
      sourceVec[index] = 0U;
   }
   sourceVec[20] = 10U;

   iter = handler.load( sourceVec, iter );
   EXPECT_EQ( sourceVec.begin() + 78U, iter );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, setDemInfoFileName )
{
   GeneralDemInformationHandler handler;
   std::string                  testName { "testName" };

   handler.setDemInfoFileName( "testName" );
   EXPECT_STREQ( testName.c_str(), handler.getDemInfoFileName().c_str() );

   std::string testName2 { "testName2" };

   handler.setDemInfoFileName( "testName2" );
   EXPECT_STREQ( testName2.c_str(), handler.getDemInfoFileName().c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDGeneralDemInformationHandler, clearDemInfoFile_persistenceManagerIsNullptr )
{
   // enable and create PersistenceManager mocking
   bool useMockSingletonOrig { persistence::MockPersistenceManager::useMockSingleton };
   bool preventSingletonCreationOrig { persistence::MockPersistenceManager::preventSingletonCreation };

   persistence::MockPersistenceManager::useMockSingleton         = true;
   persistence::MockPersistenceManager::preventSingletonCreation = true;
   GeneralDemInformationHandler handler;

   EXPECT_EQ( DIA_FAILED, handler.clearDemInfoFile() );
   persistence::MockPersistenceManager::useMockSingleton         = useMockSingletonOrig;
   persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreationOrig;
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of save function. Nothing can be tested since it is a void function
TEST_F( UTDGeneralDemInformationHandler, save_demOperationCycleManagerIsNullptr )
{
   // enable and create PersistenceManager mocking
   bool useMockSingletonOrig { MockDemOperationCycleManager::useMockSingleton };
   bool preventSingletonCreationOrig { MockDemOperationCycleManager::preventSingletonCreation };

   MockDemOperationCycleManager::useMockSingleton         = true;
   MockDemOperationCycleManager::preventSingletonCreation = true;
   GeneralDemInformationHandler handler;
   std::vector<uint8_t>         dbVec;

   handler.save( dbVec );
   MockDemOperationCycleManager::useMockSingleton         = useMockSingletonOrig;
   MockDemOperationCycleManager::preventSingletonCreation = preventSingletonCreationOrig;
}

} // namespace dem

} // namespace dia
