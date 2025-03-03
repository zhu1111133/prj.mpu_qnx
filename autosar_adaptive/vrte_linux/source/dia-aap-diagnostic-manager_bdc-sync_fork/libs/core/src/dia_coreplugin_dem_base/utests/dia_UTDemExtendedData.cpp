/*!
 * \file       dia_UTDemExtendedData.cpp
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_DemExtendedData.h"
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemExtendedData
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDemExtendedData::SetUp()
{
}

void UTDemExtendedData::TearDown()
{
}

TEST_F( UTDemExtendedData, create )
{
   ExtendedData data;

   ASSERT_EQ( (std::size_t) 0, data.m_Data.size() );
}

TEST_F( UTDemExtendedData, reset )
{
   // generate an instance of ExtendedData with DID 0x1234
   ExtendedData data;

   // add 2 bytes to m_Data
   data.m_Data.push_back( 0x01U );
   data.m_Data.push_back( 0x02U );

   // check correct content
   ASSERT_EQ( (std::size_t) 2, data.m_Data.size() );

   // call reset
   data.reset();

   // expect that the DID is still the same but m_Data is empty now
   ASSERT_EQ( (std::size_t) 0, data.m_Data.size() );
}

TEST_F( UTDemExtendedData, save_load )
{
   // generate an instance of ExtendedData with DID 0x1234
   ExtendedData l_SavedData;

   // add 2 bytes to m_Data
   l_SavedData.m_Data.push_back( 0x01U );
   l_SavedData.m_Data.push_back( 0x02U );

   // save the record
   std::vector<uint8_t> db;

   l_SavedData.save( db );

   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   // generate an empty instance of ExtendedData with DID 0
   ExtendedData l_LoadedData;

   // load the record
   (void) l_LoadedData.load( db, db.begin() );

   // compare save l_SavedData with loaded l_SavedData
   EXPECT_EQ( (std::size_t) 2, l_LoadedData.m_Data.size() );
   EXPECT_EQ( l_LoadedData, l_SavedData );
}

} // namespace dem

} // namespace dia
