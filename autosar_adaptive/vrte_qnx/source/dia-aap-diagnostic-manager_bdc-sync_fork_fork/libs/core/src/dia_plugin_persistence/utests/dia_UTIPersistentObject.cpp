/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_utilities.h>
#include <dia_IPersistentObject.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <memory>
#include <vector>


using namespace ::testing;

namespace dia {

namespace persistence {

class UTIPersistentObjectTestObject
   : public IPersistentObject
{
public:
   UTIPersistentObjectTestObject()
   {
   }

   ~UTIPersistentObjectTestObject()
   {
   }

   virtual std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_Source, std::vector<uint8_t>::iterator /*f_it*/ )
   {
      return f_Source.begin();
   }

   virtual void save( std::vector<uint8_t>& )
   {
   }
};

// ----------------------------------------------------------------------------

class UTIPersistentObject
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<UTIPersistentObjectTestObject> m_spTestObj { nullptr };
};

// ----------------------------------------------------------------------------

void UTIPersistentObject::SetUp()
{
   m_spTestObj = std::make_shared<UTIPersistentObjectTestObject>();
   ASSERT_NE( nullptr, m_spTestObj );
}

// ----------------------------------------------------------------------------

void UTIPersistentObject::TearDown()
{
   m_spTestObj = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Serialise data and convert them back via deserialise (we don't write to file)
///
/// Expected result:
///    No return values
TEST_F( UTIPersistentObject, SerialiseAndDeserialise )
{
   std::vector<uint8_t> writeToFile;

   std::string          inVersion { "0815" };
   std::vector<uint8_t> inVersionStrVec { ukernel::utils::string2vector( inVersion ) };

   IPersistentObject::serialise( writeToFile, inVersionStrVec );

   size_t const inOpCycles { 2U };

   IPersistentObject::serialise( writeToFile, inOpCycles );

   for( size_t i = 0U; i < inOpCycles; ++i )
   {
      IPersistentObject::serialise( writeToFile, static_cast<UID>( i ) );
      IPersistentObject::serialise( writeToFile, static_cast<uint8_t>( i ) );
   }

   // // // // // // //

   std::vector<uint8_t>::iterator f_It = writeToFile.begin();

   std::vector<uint8_t> versionByte;

   f_It = IPersistentObject::deserialise( versionByte, writeToFile, f_It );
   DIA_TR_WRN( "Version byte length   %u", versionByte.size() );

   std::string outVersionStr = ukernel::utils::vector2string( versionByte );

   DIA_TR_INF( "Compare %s with %s", inVersion, outVersionStr );
   EXPECT_EQ( 0, outVersionStr.compare( inVersion ) );

   size_t outOpCycles { 0U };

   f_It = IPersistentObject::deserialise( outOpCycles, writeToFile, f_It );
   EXPECT_EQ( inOpCycles, outOpCycles );

   for( size_t i { 0U }; i < inOpCycles; ++i)
   {
      UID opUID { 0U };
      f_It = IPersistentObject::deserialise( opUID, writeToFile, f_It );
      EXPECT_EQ( i, opUID );

      uint8_t opState { 0U };
      f_It = IPersistentObject::deserialise( opState, writeToFile, f_It );
      EXPECT_EQ( static_cast<uint8_t>( i ), opState );
   }
}

// ----------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
