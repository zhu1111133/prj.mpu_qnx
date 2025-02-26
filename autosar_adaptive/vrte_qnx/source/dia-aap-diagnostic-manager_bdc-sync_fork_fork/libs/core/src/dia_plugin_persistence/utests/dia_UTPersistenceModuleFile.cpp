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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_IPersistentObject.h>
#include <dia_utilities.h>
#include <dia_PersistenceModuleFile.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <memory>
#include <string>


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

   virtual std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator /* f_it */ )
   {
      f_source = m_source;

      return m_source.begin();
   }

   virtual void save( std::vector<uint8_t>& )
   {
   }

   std::vector<uint8_t> m_source;
};

//-----------------------------------------------------------------------------

class UTPersistenceModuleFile
   : public ::testing::Test,
     public PersistenceModuleFile
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<PersistenceModuleFile> m_testObj_sp;
};

//-----------------------------------------------------------------------------

void UTPersistenceModuleFile::SetUp()
{
   m_testObj_sp = std::make_shared<PersistenceModuleFile>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

//-----------------------------------------------------------------------------

void UTPersistenceModuleFile::TearDown()
{
   m_testObj_sp = nullptr;
}

//-----------------------------------------------------------------------------

/// Description:
///    Create log file and read log file back.
///
/// Expected result:
///    No return values
TEST_F( UTPersistenceModuleFile, persistAndRestore )
{
   // general config
   std::string const filename { "UTPersistTestFile.log" };

   // writing
   std::vector<uint8_t> writeToFile;

   std::string          inVersion { "0815" };
   std::vector<uint8_t> inVersionStrVec { ukernel::utils::string2vector( inVersion ) };

   IPersistentObject::serialise( writeToFile, inVersionStrVec );

   size_t const inOpCycles { 2U };

   IPersistentObject::serialise( writeToFile, inOpCycles );

   for( size_t i { 0U }; i < inOpCycles; ++i )
   {
      IPersistentObject::serialise( writeToFile, static_cast<UID>( i ) );
      IPersistentObject::serialise( writeToFile, static_cast<uint8_t>( i ) );
   }

   m_testObj_sp->persist( writeToFile, filename );

   // // // // // // //

   std::vector<uint8_t> readFromFile;

   m_testObj_sp->restore( readFromFile, filename );
   DIA_TR_INF( "UT read %u bytes.", readFromFile.size() );
   std::vector<uint8_t>::iterator iter = readFromFile.begin();

   std::vector<uint8_t> versionByte;

   iter = IPersistentObject::deserialise( versionByte, readFromFile, iter );
   DIA_TR_WRN( "Version byte length   %u", versionByte.size() );

   std::string outVersionStr = ukernel::utils::vector2string( versionByte );

   DIA_TR_INF( "Compare %s with %s", inVersion, outVersionStr );
   EXPECT_EQ( 0, outVersionStr.compare( inVersion ) );

   size_t outOpCycles { 0U };

   iter = IPersistentObject::deserialise( outOpCycles, readFromFile, iter );
   EXPECT_EQ( inOpCycles, outOpCycles );

   for( size_t i { 0U }; i < inOpCycles; ++i)
   {
      UID opUID { 0U };
      iter = IPersistentObject::deserialise( opUID, readFromFile, iter );
      EXPECT_EQ( static_cast<UID>( i ), opUID );

      uint8_t opState { 0U };
      iter = IPersistentObject::deserialise( opState, readFromFile, iter );
      EXPECT_EQ( static_cast<uint8_t>( i ), opState );
   }
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceModuleFile, persist_invalidFilename )
{
   std::string const    filename { "" };
   std::vector<uint8_t> writeToFile {};

   EXPECT_EQ( DIA_E_FILE_OPEN_FAILED, m_testObj_sp->persist( writeToFile, filename ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceModuleFile, restore_invalidFilename )
{
   std::string const    filename { "" };
   std::vector<uint8_t> db {};

   EXPECT_EQ( DIA_E_FILE_DOES_NOT_EXIST, m_testObj_sp->restore( db, filename ) );

   EXPECT_TRUE( db.empty() );
}

//-----------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
