/*!
 * \file       dia_UTDemExtendedDataRecord.cpp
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
#include "dia_DemExtendedDataRecord.h"
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemExtendedDataRecord
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

void UTDemExtendedDataRecord::SetUp()
{
}

void UTDemExtendedDataRecord::TearDown()
{
}

TEST_F( UTDemExtendedDataRecord, create_emptyRecord )
{
   ExtendedDataRecord record( 0x01 );

   ASSERT_EQ( 0x01, record.m_ExtendedRecordNumber );
   ASSERT_EQ( (std::size_t) 0, record.m_ExtendedDataRepo.size() );
}

/// Description:
///    Test for covering the reset error case if dataItem is nullptr
///
/// Expected result:
///    no crash, warning that dataItem is nullptr
TEST_F( UTDemExtendedDataRecord, reset_badCase )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord record( 0x01 );
   // fill the instance with a unique_ptr of type ExtendedData which is a nullptr
   std::unique_ptr<ExtendedData> m_pTestExtendedData1 = nullptr;

   record.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );

   record.reset();
}

TEST_F( UTDemExtendedDataRecord, reset )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord record( 0x01 );

   // fill the instance with 2 instances of ExtendedData (DID 0x1234 and 0x5678)
   std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();

   m_pTestExtendedData1->m_Data.push_back( 0x01U );
   m_pTestExtendedData1->m_Data.push_back( 0x02U );
   std::unique_ptr<ExtendedData> m_pTestExtendedData2 = std::make_unique<ExtendedData>();

   m_pTestExtendedData2->m_Data.push_back( 0x03U );
   m_pTestExtendedData2->m_Data.push_back( 0x04U );
   record.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
   record.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData2 ) );

   // check correct content of instance of ExtendedDataRecord
   ASSERT_EQ( 0x01U, record.m_ExtendedRecordNumber );
   ASSERT_EQ( (std::size_t) 2, record.m_ExtendedDataRepo.size() );
   ASSERT_EQ( (std::size_t) 2, record.m_ExtendedDataRepo[0]->m_Data.size() );

   ASSERT_EQ( 0x01U, record.m_ExtendedDataRepo[0]->m_Data[0] );
   ASSERT_EQ( 0x02U, record.m_ExtendedDataRepo[0]->m_Data[1] );
   ASSERT_EQ( (std::size_t) 2, record.m_ExtendedDataRepo[1]->m_Data.size() );

   ASSERT_EQ( 0x03U, record.m_ExtendedDataRepo[1]->m_Data[0] );
   ASSERT_EQ( 0x04U, record.m_ExtendedDataRepo[1]->m_Data[1] );

   // call reset for the instance of ExtendedDataRecord
   record.reset();

   // expect that the ExtendedData objects are still there but now with empty m_Data
   ASSERT_EQ( 0x01U, record.m_ExtendedRecordNumber );
   ASSERT_EQ( (std::size_t) 2, record.m_ExtendedDataRepo.size() );

   ASSERT_EQ( (std::size_t) 0, record.m_ExtendedDataRepo[0]->m_Data.size() );

   ASSERT_EQ( (std::size_t) 0, record.m_ExtendedDataRepo[1]->m_Data.size() );
}

TEST_F( UTDemExtendedDataRecord, save )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord l_SavedRecord( 0x01U );

   // fill the instance with 2 instances of ExtendedData (DID 0x1234 and 0x5678)
   std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();

   m_pTestExtendedData1->m_Data.push_back( 0x01U );
   m_pTestExtendedData1->m_Data.push_back( 0x02U );
   std::unique_ptr<ExtendedData> m_pTestExtendedData2 = std::make_unique<ExtendedData>();

   m_pTestExtendedData2->m_Data.push_back( 0x03U );
   m_pTestExtendedData2->m_Data.push_back( 0x04U );
   l_SavedRecord.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
   l_SavedRecord.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData2 ) );

   // save the record
   std::vector<uint8_t> db;

   l_SavedRecord.save( db );

   // dump content
   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   ExtendedDataRecord l_LoadedRecord( 0U );

   (void) l_LoadedRecord.load( db, db.begin() );

   // compare saved and loaded data
   EXPECT_EQ( 2U, l_SavedRecord.m_ExtendedDataRepo.size() );

   EXPECT_EQ( l_LoadedRecord.m_ExtendedRecordNumber, l_SavedRecord.m_ExtendedRecordNumber );
   EXPECT_EQ( l_LoadedRecord.m_ExtendedDataRepo.size(), l_SavedRecord.m_ExtendedDataRepo.size() );
   EXPECT_TRUE( l_LoadedRecord == l_SavedRecord );
}

TEST_F( UTDemExtendedDataRecord, save_errorCase_nullptr )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord l_SavedRecord( 0x01U );

   std::unique_ptr<ExtendedData> m_pTestExtendedData1 { nullptr };

   l_SavedRecord.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );

   // save the record
   std::vector<uint8_t> db;

   l_SavedRecord.save( db );
   // dump content
   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   DIA_TR_INF( "%s", l_string.c_str() );

   ASSERT_EQ( (size_t) 9, db.size() );
   EXPECT_EQ( 0x01U, db[0] ); //!< m_ExtendedRecordNumber
   EXPECT_EQ( 0x01U, db[1] ); //!< m_ExtendedDataRepo.size() 8 Byte...
   EXPECT_EQ( 0x00U, db[2] ); //!<      "
   EXPECT_EQ( 0x00U, db[3] ); //!<      "
   EXPECT_EQ( 0x00U, db[4] ); //!<      "
   EXPECT_EQ( 0x00U, db[5] ); //!<      "
   EXPECT_EQ( 0x00U, db[6] ); //!<      "
   EXPECT_EQ( 0x00U, db[7] ); //!<      "
   EXPECT_EQ( 0x00U, db[8] ); //!<      "
}

TEST_F( UTDemExtendedDataRecord, operator_equal_differentRecordNumber )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord l_Record_1( 0x01U );
   ExtendedDataRecord l_Record_2( 0x02U );

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

TEST_F( UTDemExtendedDataRecord, operator_equal_differentRepoSize )
{
   ExtendedDataRecord l_Record_1( 0x01U );

   {
      std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();
      m_pTestExtendedData1->m_Data.push_back( 0x01U );
      m_pTestExtendedData1->m_Data.push_back( 0x02U );
      std::unique_ptr<ExtendedData> m_pTestExtendedData2 = std::make_unique<ExtendedData>();
      m_pTestExtendedData2->m_Data.push_back( 0x03U );
      m_pTestExtendedData2->m_Data.push_back( 0x04U );
      l_Record_1.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
      l_Record_1.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData2 ) );
   }

   ExtendedDataRecord l_Record_2( 0x01U );

   {
      std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();
      m_pTestExtendedData1->m_Data.push_back( 0x01U );
      m_pTestExtendedData1->m_Data.push_back( 0x02U );
      l_Record_2.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
   }

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

TEST_F( UTDemExtendedDataRecord, operator_equal_differentRepoElements )
{
   ExtendedDataRecord l_Record_1( 0x01U );

   {
      std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();
      m_pTestExtendedData1->m_Data.push_back( 0x01U );
      l_Record_1.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
   }

   ExtendedDataRecord l_Record_2( 0x01U );

   {
      std::unique_ptr<ExtendedData> m_pTestExtendedData1 = std::make_unique<ExtendedData>();
      m_pTestExtendedData1->m_Data.push_back( 0x02U );
      l_Record_2.m_ExtendedDataRepo.push_back( std::move( m_pTestExtendedData1 ) );
   }

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

TEST_F( UTDemExtendedDataRecord, getExtendedRecordNumber )
{
   // generate an instance of ExtendedDataRecord with record number 0x01
   ExtendedDataRecord l_Record_1( 0x01U );

   ASSERT_EQ( 0x01U, l_Record_1.getExtendedRecordNumber() );
}

} // namespace dem

} // namespace dia
