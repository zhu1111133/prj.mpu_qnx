//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <limits.h>
#include <iostream>
#include <gtest/gtest.h>
#include <MockFileStorage.h>
#include <dia_DemEventMemoryConfiguration.h> // mocks
#include "dia_DemEventMemoryPersistenceModuleAraPer.h"


using namespace ::testing;

class dia_DemEventMemoryPersistenceModuleAraPer_UT
   : public ::testing::Test
{
public:
   dia_DemEventMemoryPersistenceModuleAraPer_UT()
   {
   }

protected:
   virtual void SetUp( void );
   virtual void TearDown( void );

protected:
   std::unique_ptr<dia::dem::EventMemoryConfiguration> m_pConfig { nullptr };
};

void dia_DemEventMemoryPersistenceModuleAraPer_UT::SetUp( void )
{
   m_pConfig = std::make_unique<dia::dem::EventMemoryConfiguration>();
   ASSERT_NE( nullptr, m_pConfig );
}

void dia_DemEventMemoryPersistenceModuleAraPer_UT::TearDown( void )
{
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistEventMemoryWithNotValidFileStorage )
{
   MockFileStorage::PROXY_NAME = "NotRbDiag";
   auto                 ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   std::vector<uint8_t> db     = { 0x31, 0x32, 0x33, 0x34, 0x35 };
   auto                 res    = ap_ptr->persistEventMemory( ( std::vector<uint8_t> const& ) db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistEventMemoryWithFailingOpenFileWriteOnly )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   std::vector<uint8_t> db = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   auto result = ara::core::Result<ara::per::ReadWriteAccessor*>::FromError( ara::per::PerErrc::kOutOfStorageSpace );

   EXPECT_CALL( *mockFileStoragePtr, OpenFileWriteOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->persistEventMemory( ( std::vector<uint8_t> const& ) db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistEventMemoryWithFailingWrite )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   MockReadWriteAccessor* mockReadWriteAccessorPtr = new MockReadWriteAccessor();

   std::vector<uint8_t> db               = { 0x31, 0x32, 0x33, 0x34, 0x35 };
   auto                 writeEventResult = ara::core::Result<void>::FromError( ara::per::PerErrc::kIllegalWriteAccess );

   auto result = ara::core::Result<ara::per::ReadWriteAccessor*>::FromValue( mockReadWriteAccessorPtr );

   EXPECT_CALL( *mockFileStoragePtr, OpenFileWriteOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );
   EXPECT_CALL( *mockReadWriteAccessorPtr, WriteBinaryProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( writeEventResult ) ); // write error

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->persistEventMemory( ( std::vector<uint8_t> const& ) db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistEventMemoryWithSuccess )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   MockReadWriteAccessor* mockReadWriteAccessorPtr = new MockReadWriteAccessor();

   std::vector<uint8_t> db               = { 0x31, 0x32, 0x33, 0x34, 0x35 };
   auto                 writeEventResult = ara::core::Result<void>::FromValue();

   auto result = ara::core::Result<ara::per::ReadWriteAccessor*>::FromValue( mockReadWriteAccessorPtr );

   EXPECT_CALL( *mockFileStoragePtr, OpenFileWriteOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );
   EXPECT_CALL( *mockReadWriteAccessorPtr, WriteBinaryProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( writeEventResult ) ); // => successful write

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->persistEventMemory( ( std::vector<uint8_t> const& ) db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_SUCCESS );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreEventMemoryWithNotValidFileStorage )
{
   MockFileStorage::PROXY_NAME = "NotRbDiag";
   auto                 ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   std::vector<uint8_t> db;
   auto                 res = ap_ptr->restoreEventMemory( db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreEventMemoryWithFailingOpenFileReadOnly )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   std::vector<uint8_t> db;

   auto result = ara::core::Result<ara::per::ReadAccessor*>::FromError( ara::per::PerErrc::kFileNotFound );

   EXPECT_CALL( *mockFileStoragePtr, FileExistsProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<bool>( true ) ) );
   EXPECT_CALL( *mockFileStoragePtr, OpenFileReadOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->restoreEventMemory( db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreEventMemoryWithMissingFile )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   std::vector<uint8_t> db;

   auto result = ara::core::Result<ara::per::ReadAccessor*>::FromError( ara::per::PerErrc::kFileNotFound );

   EXPECT_CALL( *mockFileStoragePtr, FileExistsProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<bool>( false ) ) );

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->restoreEventMemory( db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_E_FILE_DOES_NOT_EXIST );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreEventMemoryWithFailingRead )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   MockReadAccessor* mockReadAccessorPtr = new MockReadAccessor();

   std::vector<uint8_t>               db;
   ara::core::Vector<ara::core::Byte> readEvent { ara::core::Byte( 0x30 ), ara::core::Byte( 0x31 ), ara::core::Byte( 0x32 ), ara::core::Byte( 0x33 ), ara::core::Byte( 0x34 ) };
   auto                               readEventResult = ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError( ara::per::PerErrc::kResourceBusy );

   auto result = ara::core::Result<ara::per::ReadAccessor*>::FromValue( mockReadAccessorPtr );

   InSequence s;

   EXPECT_CALL( *mockFileStoragePtr, FileExistsProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<bool>( true ) ) );
   EXPECT_CALL( *mockFileStoragePtr, OpenFileReadOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );
   EXPECT_CALL( *mockReadAccessorPtr, ReadBinaryProxy() )
   .Times( 1 )
   .WillOnce( Return( readEventResult ) ); // => successful read

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->restoreEventMemory( db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_FAILED );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreEventMemoryWithSuccess )
{
   MockFileStorage::PROXY_NAME = "PRPort_DemEventMemoryPersistency";
   MockFileStorage* mockFileStoragePtr = new MockFileStorage();

   MockFileStorage::CREATE_FILE_STORAGE_PTR = mockFileStoragePtr;

   MockReadAccessor* mockReadAccessorPtr = new MockReadAccessor();

   std::vector<uint8_t>               db;
   ara::core::Vector<ara::core::Byte> readEvent { ara::core::Byte( 0x31 ), ara::core::Byte( 0x32 ), ara::core::Byte( 0x33 ), ara::core::Byte( 0x34 ), ara::core::Byte( 0x35 ) };
   auto                               readEventResult = ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue( readEvent );

   auto result = ara::core::Result<ara::per::ReadAccessor*>::FromValue( mockReadAccessorPtr );

   InSequence s;

   EXPECT_CALL( *mockFileStoragePtr, FileExistsProxy( _ ) )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<bool>( true ) ) );
   EXPECT_CALL( *mockFileStoragePtr, OpenFileReadOnlyProxy( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ReturnPointee( &result ) );
   EXPECT_CALL( *mockReadAccessorPtr, ReadBinaryProxy() )
   .Times( 1 )
   .WillOnce( Return( readEventResult ) ); // => successful read

   auto ap_ptr = std::make_unique<dia::dem::DemEventMemoryPersistenceModuleAraPer>();
   auto res    = ap_ptr->restoreEventMemory( db, m_pConfig->getFileName() );

   EXPECT_EQ( res, dia::DIA_SUCCESS );
   EXPECT_EQ( MockFileStorage::CREATE_FILE_STORAGE_PTR, nullptr );
   std::vector<uint8_t> expectedReadEvent = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   EXPECT_EQ( db, expectedReadEvent ) << "Read Event data is not as expected";
}
