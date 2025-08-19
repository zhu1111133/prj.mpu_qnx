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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_MockDemPersistenceManager.h>
#include <dia_MockDemEventMemoryConfiguration.h>
#include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventMemoryPersistenceModuleFile.h>

#include <dia_DemPersistenceManager.h>
#include <dia_DemEventMemoryPersistenceModuleFile.h>
#include <dia_File.h>
//#include "dia_DemEventRecordData.h"
//#include "dia_DemEventMemoryConfiguration.h"

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemPersistenceManager
   : public ::testing::Test
{
public:

protected:
   UTDemPersistenceManager()
   {
      m_pConfig          = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );
      m_pMockEventMemory = std::make_shared<MockDemEventMemory>( std::move( m_pConfig ) );

      m_pConfig_NotExists          = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[3] ); // for nonExistingFile
      m_pMockEventMemory_NotExists = std::make_shared<MockDemEventMemory>( std::move( m_pConfig_NotExists ) );

      m_pConfig_NewFile          = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[4] );   // for testFile(newFile)
      m_pMockEventMemory_NewFile = std::make_shared<MockDemEventMemory>( std::move( m_pConfig_NewFile ) );

      auto pMockEventMemoryPersistenceModuleFile = std::make_unique<MockDemEventMemoryPersistenceModuleFile>();

      m_pMockEventMemoryPersistenceModuleFile = pMockEventMemoryPersistenceModuleFile.get();

      MockDemPersistenceManager::useMockSingleton = false;
      m_pTestObj                                  = getInstanceOfPersistenceManager();

      m_pTestObj->setDemEventMemoryPersistenceModule( std::move( pMockEventMemoryPersistenceModuleFile ) );
      m_pMockEventMemory->mockAddEventRecords();           // add the records at setup

      m_pMockEventMemory_NotExists->mockAddEventRecords(); // add the records at setup
      m_pMockEventMemory_NewFile->mockAddEventRecords();   // add the records at setup
   }

   ~UTDemPersistenceManager()
   {
      releaseInstanceOfPersistenceManager();
      m_pTestObj = 0;
   }

   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<MockDemEventMemory>              m_pMockEventMemory;
   std::unique_ptr<MockDemEventMemoryConfiguration> m_pConfig;

   std::shared_ptr<MockDemEventMemory>              m_pMockEventMemory_NotExists;
   std::unique_ptr<MockDemEventMemoryConfiguration> m_pConfig_NotExists;
   std::shared_ptr<MockDemEventMemory>              m_pMockEventMemory_NewFile;
   std::unique_ptr<MockDemEventMemoryConfiguration> m_pConfig_NewFile;
   DemEventMemoryPersistenceModuleFile*             m_pMockEventMemoryPersistenceModuleFile;

   PersistenceManager* m_pTestObj;

   // holds Test Data for Memeroy Configuration
   MockMemoryData m_MemoryData;
};


void UTDemPersistenceManager::SetUp( void )
{
   DIA_TR_INF( "UTDemPersistenceManager::SetUp" );
}

void UTDemPersistenceManager::TearDown( void )
{
   MockDemPersistenceManager::useMockSingleton = false;
}

//! Save records with force mode on
TEST_F( UTDemPersistenceManager, saveRecords_forceMode_true )
{
   // \TODO: dmdm: remove if store and load is completely supported and active
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      ASSERT_EQ( DIA_SUCCESS, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
   }
   else
   {
      EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), persistEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_INVALID_POINTER ) );
      ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
   }
}

//! Save records with force mode off
TEST_F( UTDemPersistenceManager, saveRecords_forceMode_false )
{
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), false ) );
   // vi81hi: extend this test case later when storage strategies are included into the persistence manager
}

//! Save records and load them afterwars
TEST_F( UTDemPersistenceManager, saveRecords_forceMode_true_Load )
{
   // \TODO: dmdm: remove if store and load is completely supported and active
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      // save Events
      ASSERT_EQ( DIA_SUCCESS, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
      // load Events
      ASSERT_EQ( DIA_SUCCESS, m_pTestObj->load( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName() ) );
   }
   else
   {
      EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), restoreEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_INVALID_POINTER ) );
      EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), persistEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_INVALID_POINTER ) );
      // save Events
      ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
      // load Events
      ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->load( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName() ) );
   }
}

//! Load records from file which does not exists
TEST_F( UTDemPersistenceManager, loadRecords_nonExistingFile )
{
   // load Events from non existing file
   EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), restoreEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_FILE_DOES_NOT_EXIST ) );
   ASSERT_EQ( DIA_E_FILE_DOES_NOT_EXIST, m_pTestObj->load( m_pMockEventMemory, m_pMockEventMemory_NotExists->getConfiguration()->getFileName() ) );
}

//! Load records with EventMemory object nullptr
TEST_F( UTDemPersistenceManager, loadRecords_EventMemoryIsNullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->load( nullptr, m_pMockEventMemory->getConfiguration()->getFileName() ) );
}

//! Save records and load them afterwars (using a new filename)
TEST_F( UTDemPersistenceManager, saveRecords_toTestFile_Load )
{
   // \TODO: dmdm: remove if store and load is completely supported and active
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      // save Events
      ASSERT_EQ( DIA_SUCCESS, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory_NewFile->getConfiguration()->getFileName(), true ) );
      // load Events
      ASSERT_EQ( DIA_SUCCESS, m_pTestObj->load( m_pMockEventMemory, m_pMockEventMemory_NewFile->getConfiguration()->getFileName() ) );
   }
   else
   {
      EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), restoreEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_INVALID_POINTER ) );
      EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), persistEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_E_INVALID_POINTER ) );
      // save Events
      ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory_NewFile->getConfiguration()->getFileName(), true ) );
      // load Events
      ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->load( m_pMockEventMemory, m_pMockEventMemory_NewFile->getConfiguration()->getFileName() ) );
   }
}

//! Save records with EventMemory object nullptr
TEST_F( UTDemPersistenceManager, saveRecords_EventMemoryIsNullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->save( nullptr, m_pMockEventMemory->getConfiguration()->getFileName(), false ) );
}

//! Save records with save EventMemory successful
TEST_F( UTDemPersistenceManager, saveErrorMemory_Success )
{
   EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), persistEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
}

//! Save records with save EventMemory fail
TEST_F( UTDemPersistenceManager, saveErrorMemory_Fail )
{
   EXPECT_CALL( *( dynamic_cast<MockDemEventMemoryPersistenceModuleFile*>( m_pMockEventMemoryPersistenceModuleFile ) ), persistEventMemory( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );
   ASSERT_EQ( DIA_FAILED, m_pTestObj->save( m_pMockEventMemory, m_pMockEventMemory->getConfiguration()->getFileName(), true ) );
}

} //namespace dem

} //namespace dia
