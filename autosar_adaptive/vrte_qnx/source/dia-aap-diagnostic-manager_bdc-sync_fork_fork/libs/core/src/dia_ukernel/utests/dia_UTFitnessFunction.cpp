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
#include <dia_FitnessFunction.h>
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

class myFitnessFunction
   : public FitnessFunction,
     virtual public std::enable_shared_from_this<myFitnessFunction>
{
public:
   myFitnessFunction()
      : FitnessFunction(
           "MyTestFitnessFunction",
         {
            METERPT_APP_ENTER,
            METERPT_APP_RUNNING
         }
           )
   {
   }

   ~myFitnessFunction()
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
};

// ------------------------------------------------------------------------------------------------

class UTFitnessFunction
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

TEST_F( UTFitnessFunction, test_getUid )
{
   myFitnessFunction testObject;

   EXPECT_EQ( METERPT_FITNESS_FUNC_STARTUP, testObject.getFitnessFunctionUid() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessFunction, test_getObservedUids )
{
   myFitnessFunction testObject;
   auto              uids { testObject.getObservedUids() };

   ASSERT_EQ( 2U, uids.size() );
   EXPECT_EQ( METERPT_APP_ENTER, uids[0] );
   EXPECT_EQ( METERPT_APP_RUNNING, uids[1] );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessFunction, test_onFitnessParameterUpdate )
{
   myFitnessFunction testObject;
   auto&             meteringPointUIDs = testObject.mock_Get_m_meteringPointUids();

   ASSERT_EQ( 0U, meteringPointUIDs.size() );

   UID const   testUID { 0x12345678U };
   std::string meteringPointName { "UTFitnessFunction" };

   testObject.onFitnessParameterUpdate( testUID, METERPT_APP_ENTER, meteringPointName );

   ASSERT_EQ( 1U, meteringPointUIDs.size() );

   EXPECT_EQ( METERPT_APP_ENTER, meteringPointUIDs[testUID].first );
   EXPECT_STREQ( meteringPointName.c_str(), meteringPointUIDs[testUID].second.c_str() );
}

// ------------------------------------------------------------------------------------------------

// for coverage only
TEST_F( UTFitnessFunction, test_onFitnessParameterUpdate_nullptrParameter )
{
   myFitnessFunction testObject;

   testObject.onFitnessParameterUpdate( nullptr );
}

// ------------------------------------------------------------------------------------------------

// for coverage only
TEST_F( UTFitnessFunction, test_onFitnessParameterUpdate_ForFunctionFitnessParameterListener )
{
   FitnessParameterListener testObject;
   UID                      meteringPointUid { 0U };
   UID                      baseUid { 0U };
   std::string              name { "" };

   testObject.onFitnessParameterUpdate( meteringPointUid, baseUid, name );
   testObject.onFitnessParameterUpdate( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessFunction, test_onFitnessParameterUpdateMeteringPoint )
{
   myFitnessFunction testObject;
   auto&             meteringPointUIDs = testObject.mock_Get_m_meteringPointUids();

   ASSERT_EQ( 0U, meteringPointUIDs.size() );

   UID const   testUID { 0x12345678U };
   std::string meteringPointName { "UTFitnessFunction" };

   auto meterPoint = std::make_shared<MeteringPointGeneric>( testUID, meteringPointName );

   testObject.onFitnessParameterUpdate( meterPoint );

   ASSERT_EQ( 1U, meteringPointUIDs.size() );

   EXPECT_EQ( testUID, meteringPointUIDs[meterPoint->getUID()].first );
   EXPECT_STREQ( meteringPointName.c_str(), meteringPointUIDs[meterPoint->getUID()].second.c_str() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessFunction, test_sort )
{
   myFitnessFunction testObject;

   std::map<UID, std::pair<UID, std::string>> rawMap;

   rawMap[1U].first  = 11U;
   rawMap[1U].second = "z_dummy";

   rawMap[2U].first  = 22U;
   rawMap[2U].second = "m_dummy";

   rawMap[3U].first  = 33U;
   rawMap[3U].second = "a_dummy";

   auto sortedVector { testObject.sort( rawMap ) };

   ASSERT_EQ( 3u, sortedVector.size() );

   EXPECT_EQ( 3U, std::get<0>( sortedVector[0] ) );
   EXPECT_EQ( 33U, std::get<1>( sortedVector[0] ) );
   EXPECT_STREQ( "a_dummy", std::get<2>( sortedVector[0] ).c_str() );

   EXPECT_EQ( 2U, std::get<0>( sortedVector[1] ) );
   EXPECT_EQ( 22U, std::get<1>( sortedVector[1] ) );
   EXPECT_STREQ( "m_dummy", std::get<2>( sortedVector[1] ).c_str() );

   EXPECT_EQ( 1U, std::get<0>( sortedVector[2] ) );
   EXPECT_EQ( 11U, std::get<1>( sortedVector[2] ) );
   EXPECT_STREQ( "z_dummy", std::get<2>( sortedVector[2] ).c_str() );
}

// ------------------------------------------------------------------------------------------------

/*
 * Only for coverage, call default implementation of logCsv() from base class.
 */
TEST_F( UTFitnessFunction, test_logCsv )
{
   std::stringstream sstream;
   myFitnessFunction testObject;

   testObject.logCsv( sstream );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
