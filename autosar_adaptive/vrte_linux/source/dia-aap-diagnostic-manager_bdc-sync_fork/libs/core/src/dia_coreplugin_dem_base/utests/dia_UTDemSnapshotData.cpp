/*!
 * \file       dia_UTDemSnapshotData.cpp
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_DemSnapshotData.h"
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemSnapshotData
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDemSnapshotData::SetUp()
{
}

void UTDemSnapshotData::TearDown()
{
}

TEST_F( UTDemSnapshotData, create )
{
   SnapshotData data( 0x1234U );

   ASSERT_EQ( 0x1234U, data.m_DID );
   ASSERT_EQ( (std::size_t) 0, data.m_Data.size() );
}

TEST_F( UTDemSnapshotData, reset )
{
   // generate an instance of SnapshotData with DID 0x1234
   SnapshotData data( 0x1234 );

   // add 2 bytes to m_Data
   data.m_Data.push_back( 0x01U );
   data.m_Data.push_back( 0x02U );

   // check correct content
   ASSERT_EQ( 0x1234U, data.m_DID );
   ASSERT_EQ( (std::size_t) 2, data.m_Data.size() );

   // call reset
   data.reset();

   // expect that the DID is still the same but m_Data is empty now
   ASSERT_EQ( 0x1234U, data.m_DID );
   ASSERT_EQ( (std::size_t) 0, data.m_Data.size() );
}

TEST_F( UTDemSnapshotData, save_load )
{
   // generate an instance of SnapshotData with DID 0x1234
   SnapshotData l_SavedData( 0x1234U );

   // add 2 bytes to m_Data
   l_SavedData.m_Data.push_back( 0x01U );
   l_SavedData.m_Data.push_back( 0x02U );

   // save the record
   std::vector<uint8_t> db;

   l_SavedData.save( db );

   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   // generate an empty instance of SnapshotData with DID 0
   SnapshotData l_LoadedData( 0U );

   // load the record
   (void) l_LoadedData.load( db, db.begin() );

   // compare save l_SavedData with loaded l_SavedData
   EXPECT_EQ( (std::size_t) 2, l_LoadedData.m_Data.size() );
   EXPECT_EQ( 0x1234U, l_LoadedData.m_DID );
   EXPECT_EQ( l_LoadedData, l_SavedData );
}

} // namespace dem

} // namespace dia
