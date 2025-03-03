/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

// Workaround for CodeGuide: files must not be empty
#include <dia_core.h>

#if 0

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

#include <dia_MockUpDownloadStrategy.h>

#include <dia_core.h>
#include <dia_Dataset.h>
#include <dia_DataDownloadManagerPlugin.h>

namespace dia {

namespace updownload {

constexpr uint32_t DIA_C_U32_STRATEGY_ID = 0x00000001U;

//-----------------------------------------------------------------------------

class dia_UTDataDownloadManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   DataDownloadManagerPlugin* mTestObj;
};

//-----------------------------------------------------------------------------

void dia_UTDataDownloadManager::SetUp( void )
{
   mTestObj = dia_DataDownloadManager::getInstance();
}

//-----------------------------------------------------------------------------

void dia_UTDataDownloadManager::TearDown( void )
{
   dia_DataDownloadManager::deleteInstance();
   mTestObj = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataset_OK )
{
   dia_Dataset* pDataset = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( 0, mTestObj->numberOfDataSets() );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( 1, mTestObj->numberOfDataSets() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataset_NullPointer )
{
   EXPECT_EQ( 0, mTestObj->numberOfDataSets() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, mTestObj->addDataset( 0 ) );
   EXPECT_EQ( 0, mTestObj->numberOfDataSets() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataset_Adding2ndTime )
{
   dia_Dataset* pDataset = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( 1, mTestObj->numberOfDataSets() );
   EXPECT_EQ( DIA_FAILED, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( 1, mTestObj->numberOfDataSets() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, removeDataset_OK )
{
   dia_Dataset* pDataset = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->removeDataset( 0x003000 ) );
   EXPECT_EQ( 0, mTestObj->numberOfDataSets() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, removeDataset_NotFound )
{
   dia_Dataset* pDataset = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( DIA_E_NOT_FOUND, mTestObj->removeDataset( 0x003888 ) );
   EXPECT_EQ( 1, mTestObj->numberOfDataSets() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, queryDataset_OK )
{
   dia_Dataset* pDatasetQueried = 0;
   dia_Dataset* pDataset        = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->queryDataset( 0x003000, &pDatasetQueried ) );
   EXPECT_EQ( pDataset, pDatasetQueried );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, queryDataset_InvalidPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, mTestObj->queryDataset( 0x003000, 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, queryDataset_NotFound )
{
   dia_Dataset* pDatasetQueried = 0;
   dia_Dataset* pDataset        = new dia_Dataset( "AUDIO_SOUND_PARAMS", 0x003000, 1330, DIA_PROP_UT_DP_STR_100 );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataset( pDataset ) );
   EXPECT_EQ( DIA_E_NOT_FOUND, mTestObj->queryDataset( 0x003888, &pDatasetQueried ) );
   EXPECT_EQ( 0, pDatasetQueried );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataDownloadStrategy_OK )
{
   dia::MockUploadDownloadStrategy* pStrategy = new dia::MockUploadDownloadStrategy( "MyDataDownloadStrategy", DIA_C_U32_STRATEGY_ID );

   EXPECT_EQ( 2, mTestObj->numberOfDataDownloadStrategies() );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataDownloadStrategy( pStrategy ) );
   EXPECT_EQ( 3, mTestObj->numberOfDataDownloadStrategies() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataDownloadStrategy_NullPointer )
{
   EXPECT_EQ( 2, mTestObj->numberOfDataDownloadStrategies() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, mTestObj->addDataDownloadStrategy( 0 ) );
   EXPECT_EQ( 2, mTestObj->numberOfDataDownloadStrategies() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, addDataDownloadStrategy_Adding2ndTime )
{
   dia::MockUploadDownloadStrategy* pStrategy = new dia::MockUploadDownloadStrategy( "MyDataDownloadStrategy", DIA_C_U32_STRATEGY_ID );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataDownloadStrategy( pStrategy ) );
   EXPECT_EQ( 3, mTestObj->numberOfDataDownloadStrategies() );
   EXPECT_EQ( DIA_FAILED, mTestObj->addDataDownloadStrategy( pStrategy ) );
   EXPECT_EQ( 3, mTestObj->numberOfDataDownloadStrategies() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, removeDataDownloadStrategy_OK )
{
   dia::MockUploadDownloadStrategy* pStrategy = new dia::MockUploadDownloadStrategy( "MyDataDownloadStrategy", DIA_C_U32_STRATEGY_ID );

   EXPECT_EQ( DIA_SUCCESS, mTestObj->addDataDownloadStrategy( pStrategy ) );
   EXPECT_EQ( 3, mTestObj->numberOfDataDownloadStrategies() );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->removeDataDownloadStrategy( DIA_C_U32_STRATEGY_ID ) );
   EXPECT_EQ( 2, mTestObj->numberOfDataDownloadStrategies() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTDataDownloadManager, removeDataDownloadStrategy_NotFound )
{
   EXPECT_EQ( DIA_E_NOT_FOUND, mTestObj->removeDataDownloadStrategy( DIA_C_U32_STRATEGY_ID ) );
   EXPECT_EQ( 2, mTestObj->numberOfDataDownloadStrategies() );
}

} // namespace updownload

} // namespace dia
#endif
