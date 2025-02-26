/*!
 * \file       dia_UTDemSnapshotDataRecord.cpp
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
#include "dia_DemSnapshotDataRecord.h"
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemSnapshotDataRecord
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

void UTDemSnapshotDataRecord::SetUp()
{
}

void UTDemSnapshotDataRecord::TearDown()
{
}

TEST_F( UTDemSnapshotDataRecord, create_emptyRecord )
{
   SnapshotDataRecord record( 0x01 );

   ASSERT_EQ( 0x01, record.m_SnapshotRecordNumber );
   ASSERT_EQ( (std::size_t) 0, record.m_SnapshotDataRepo.size() );
}

/// Description:
///    Test for covering the reset error case if dataItem is nullptr
///
/// Expected result:
///    no crash, warning that dataItem is nullptr
TEST_F( UTDemSnapshotDataRecord, reset_badCase )
{
   // generate an instance of SnapshotDataRecord with record number 0x01
   SnapshotDataRecord record( 0x01 );
   // fill the instance with a unique_ptr of type SnapshotData which is a nullptr
   std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = nullptr;

   record.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );

   record.reset();
}

TEST_F( UTDemSnapshotDataRecord, reset )
{
   // generate an instance of SnapshotDataRecord with record number 0x01
   SnapshotDataRecord record( 0x01 );

   // fill the instance with 2 instances of SnapshotData (DID 0x1234 and 0x5678)
   std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );

   m_pTestFreezeFrame1->m_Data.push_back( 0x01U );
   m_pTestFreezeFrame1->m_Data.push_back( 0x02U );
   std::unique_ptr<SnapshotData> m_pTestFreezeFrame2 = std::make_unique<SnapshotData>( 0x5678U );

   m_pTestFreezeFrame2->m_Data.push_back( 0x03U );
   m_pTestFreezeFrame2->m_Data.push_back( 0x04U );
   record.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
   record.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame2 ) );

   // check correct content of instance of SnapshotDataRecord
   ASSERT_EQ( 0x01U, record.m_SnapshotRecordNumber );
   ASSERT_EQ( (std::size_t) 2, record.m_SnapshotDataRepo.size() );
   ASSERT_EQ( (std::size_t) 2, record.m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x1234U, record.m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( 0x01U, record.m_SnapshotDataRepo[0]->m_Data[0] );
   ASSERT_EQ( 0x02U, record.m_SnapshotDataRepo[0]->m_Data[1] );
   ASSERT_EQ( (std::size_t) 2, record.m_SnapshotDataRepo[1]->m_Data.size() );
   ASSERT_EQ( 0x5678U, record.m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( 0x03U, record.m_SnapshotDataRepo[1]->m_Data[0] );
   ASSERT_EQ( 0x04U, record.m_SnapshotDataRepo[1]->m_Data[1] );

   // call reset for the instance of SnapshotDataRecord
   record.reset();

   // expect that the SnapShotData objects are still there but now with empty m_Data
   ASSERT_EQ( 0x01U, record.m_SnapshotRecordNumber );
   ASSERT_EQ( (std::size_t) 2, record.m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x1234U, record.m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( (std::size_t) 0, record.m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x5678U, record.m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( (std::size_t) 0, record.m_SnapshotDataRepo[1]->m_Data.size() );
}

TEST_F( UTDemSnapshotDataRecord, save )
{
   // generate an instance of SnapshotDataRecord with record number 0x01
   SnapshotDataRecord l_SavedRecord( 0x01U );

   // fill the instance with 2 instances of SnapshotData (DID 0x1234 and 0x5678)
   std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );

   m_pTestFreezeFrame1->m_Data.push_back( 0x01U );
   m_pTestFreezeFrame1->m_Data.push_back( 0x02U );
   std::unique_ptr<SnapshotData> m_pTestFreezeFrame2 = std::make_unique<SnapshotData>( 0x5678U );

   m_pTestFreezeFrame2->m_Data.push_back( 0x03U );
   m_pTestFreezeFrame2->m_Data.push_back( 0x04U );
   l_SavedRecord.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
   l_SavedRecord.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame2 ) );

   // save the record
   std::vector<uint8_t> db;

   l_SavedRecord.save( db );

   // dump content
   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   SnapshotDataRecord l_LoadedRecord( 0U );

   (void) l_LoadedRecord.load( db, db.begin() );

   // compare saved and loaded data
   EXPECT_EQ( 2U, l_SavedRecord.m_SnapshotDataRepo.size() );
   EXPECT_EQ( 0x1234U, l_SavedRecord.m_SnapshotDataRepo[0]->m_DID );

   EXPECT_EQ( l_LoadedRecord.m_SnapshotRecordNumber, l_SavedRecord.m_SnapshotRecordNumber );
   EXPECT_EQ( l_LoadedRecord.m_SnapshotDataRepo.size(), l_SavedRecord.m_SnapshotDataRepo.size() );
   EXPECT_TRUE( l_LoadedRecord == l_SavedRecord );
}

// future extension
#if 0
TEST_F( UTDemSnapshotDataRecord, load_GoodCase )
{
   //                         m_SnapshotRecordNumber
   //                         |  |--- m_SnapshotDataRepo.size() --------------|  |---DID--|  |----size------------------------------------|  |-data---|  |---DID--|  |----size------------------------------------|  |-data---|
   std::vector<uint8_t> db { 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x12, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x78, 0x56, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x04 };
   SnapshotDataRecord   l_LoadedRecord( 0U );
   auto                 it = l_LoadedRecord.load( db, db.begin() );

   EXPECT_EQ( 33U, db.size() );
}

TEST_F( UTDemSnapshotDataRecord, load_Error_TooLessData )
{
   //                         m_SnapshotRecordNumber
   //                         |  |--- m_SnapshotDataRepo.size() --------------|  |---DID--|  |----size------------------------------------|
   std::vector<uint8_t> db { 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x12, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
   SnapshotDataRecord   l_LoadedRecord( 0U );
   auto                 it = l_LoadedRecord.load( db, db.begin() );
}
#endif

TEST_F( UTDemSnapshotDataRecord, save_errorCase_nullptr )
{
   // generate an instance of SnapshotDataRecord with record number 0x01
   SnapshotDataRecord l_SavedRecord( 0x01U );

   std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 { nullptr };

   l_SavedRecord.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );

   // save the record
   std::vector<uint8_t> db;

   l_SavedRecord.save( db );
   // dump content
   std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );

   DIA_TR_INF( "%s", l_string.c_str() );

   ASSERT_EQ( (size_t) 9, db.size() );
   EXPECT_EQ( 0x01U, db[0] ); //!< m_SnapshotRecordNumber
   EXPECT_EQ( 0x01U, db[1] ); //!< m_SnapshotDataRepo.size() 8 Byte...
   EXPECT_EQ( 0x00U, db[2] ); //!<      "
   EXPECT_EQ( 0x00U, db[3] ); //!<      "
   EXPECT_EQ( 0x00U, db[4] ); //!<      "
   EXPECT_EQ( 0x00U, db[5] ); //!<      "
   EXPECT_EQ( 0x00U, db[6] ); //!<      "
   EXPECT_EQ( 0x00U, db[7] ); //!<      "
   EXPECT_EQ( 0x00U, db[8] ); //!<      "
}

TEST_F( UTDemSnapshotDataRecord, operator_equal_differentRecordNumber )
{
   // generate an instance of SnapshotDataRecord with record number 0x01
   SnapshotDataRecord l_Record_1( 0x01U );
   SnapshotDataRecord l_Record_2( 0x02U );

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

TEST_F( UTDemSnapshotDataRecord, operator_equal_differentRepoSize )
{
   SnapshotDataRecord l_Record_1( 0x01U );

   {
      std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x01U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x02U );
      std::unique_ptr<SnapshotData> m_pTestFreezeFrame2 = std::make_unique<SnapshotData>( 0x5678U );
      m_pTestFreezeFrame2->m_Data.push_back( 0x03U );
      m_pTestFreezeFrame2->m_Data.push_back( 0x04U );
      l_Record_1.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
      l_Record_1.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame2 ) );
   }

   SnapshotDataRecord l_Record_2( 0x01U );

   {
      std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x01U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x02U );
      l_Record_2.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
   }

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

TEST_F( UTDemSnapshotDataRecord, operator_equal_differentRepoElements )
{
   SnapshotDataRecord l_Record_1( 0x01U );

   {
      std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x01U );
      l_Record_1.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
   }

   SnapshotDataRecord l_Record_2( 0x01U );

   {
      std::unique_ptr<SnapshotData> m_pTestFreezeFrame1 = std::make_unique<SnapshotData>( 0x1234U );
      m_pTestFreezeFrame1->m_Data.push_back( 0x02U );
      l_Record_2.m_SnapshotDataRepo.push_back( std::move( m_pTestFreezeFrame1 ) );
   }

   EXPECT_FALSE( l_Record_1 == l_Record_2 );
}

} // namespace dem

} // namespace dia
