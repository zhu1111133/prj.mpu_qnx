//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_DemEventMemoryPersistenceModuleAraPer.h"

#include <limits.h>
#include <iostream>
#include <gtest/gtest.h>
#include <dia_DemEventMemoryConfiguration.h>
#include <ara/per/file_storage.h>
#include <ara/core/core_error_domain.h>
#include <algorithm>

using namespace ::testing;

/// Matches if two spans have the same content
MATCHER_P( SpanEqual, other, "" )
{
   return std::equal( other.begin(), other.end(), arg.begin(), arg.end() );
}

namespace {

const ara::core::InstanceSpecifier ARA_PER_INSTANCE_SPECIFIER { "PRPort_DemEventMemoryPersistency" };
const std::string                  ARA_PER_FILE_NAME { "ARA_PER_FILE" };

}

class dia_DemEventMemoryPersistenceModuleAraPer_UT
   : public ::testing::Test
{
public:
   dia_DemEventMemoryPersistenceModuleAraPer_UT()
   {
      m_fileStorage_p = std::make_shared<ara::per::FileStorage>();
   }

   std::shared_ptr<ara::per::FileStorage> m_fileStorage_p;
};

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistWithNotValidFileStorage )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( Return( ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>::FromError( ara::core::CoreErrc::kInvalidArgument ) ) );

   auto res = araPer.persist( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistWithFailingOpenFileWriteOnly )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, OpenFileWriteOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( []()
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError( ara::core::CoreErrc::kInvalidArgument );
   } );

   auto res = araPer.persist( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistWithFailingWrite )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   auto readWriteAccessor = std::make_unique<ara::per::ReadWriteAccessor>();

   EXPECT_CALL( *readWriteAccessor, WriteBinary( _ ) ).WillOnce( [&](auto)
   {
      return ara::core::Result<void>::FromError( ara::core::CoreErrc::kInvalidArgument );
   } );

   EXPECT_CALL( *m_fileStorage_p, OpenFileWriteOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( [&](auto)
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue( std::move( readWriteAccessor ) );
   } );

   auto res = araPer.persist( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_E_STORING_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistWithSuccess )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db = { 0x31, 0x32, 0x33, 0x34, 0x35 };
   ara::core::Vector<ara::core::Byte>              storeEvent { ara::core::Byte( 0x31 ), ara::core::Byte( 0x32 ), ara::core::Byte( 0x33 ), ara::core::Byte( 0x34 ), ara::core::Byte( 0x35 ) };
   ara::core::Span<const ara::core::Byte>          storeEventSpan { storeEvent };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   auto readWriteAccessor = std::make_unique<ara::per::ReadWriteAccessor>();

   EXPECT_CALL( *readWriteAccessor, WriteBinary( SpanEqual( storeEventSpan ) ) ).WillOnce( [&](auto)
   {
      return ara::core::Result<void>::FromValue();
   } );

   EXPECT_CALL( *readWriteAccessor, SyncToFile() ).Times( 1 );

   EXPECT_CALL( *m_fileStorage_p, OpenFileWriteOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( [&](auto)
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue( std::move( readWriteAccessor ) );
   } );

   auto res = araPer.persist( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_SUCCESS );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, persistWithSuccessDbEmpty )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db = {};
   ara::core::Vector<ara::core::Byte>              storeEvent {};
   ara::core::Span<const ara::core::Byte>          storeEventSpan { storeEvent };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   auto readWriteAccessor = std::make_unique<ara::per::ReadWriteAccessor>();

   EXPECT_CALL( *readWriteAccessor, WriteBinary( SpanEqual( storeEventSpan ) ) ).Times( 0 );

   EXPECT_CALL( *readWriteAccessor, SyncToFile() ).Times( 1 );

   EXPECT_CALL( *m_fileStorage_p, OpenFileWriteOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( [&](auto)
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue( std::move( readWriteAccessor ) );
   } );

   auto res = araPer.persist( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_SUCCESS );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithNotValidFileStorage )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( Return( ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>::FromError( ara::core::CoreErrc::kInvalidArgument ) ) );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithFailingOpenFileReadOnly )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, FileExists( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( Return( ara::core::Result<bool>( true ) ) );

   EXPECT_CALL( *m_fileStorage_p, OpenFileReadOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( []()
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>::FromError( ara::core::CoreErrc::kInvalidArgument );
   } );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithFileExistsError )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, FileExists( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( Return( ara::core::Result<bool>::FromError( ara::core::CoreErrc::kInvalidArgument ) ) );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithMissingFile )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, FileExists( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( Return( ara::core::Result<bool>( false ) ) );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_E_FILE_DOES_NOT_EXIST );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithFailingRead )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, FileExists( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( Return( ara::core::Result<bool>( true ) ) );

   auto readAccessor = std::make_unique<ara::per::ReadAccessor>();

   EXPECT_CALL( *readAccessor, ReadBinary() ).WillOnce( [&]()
   {
      return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError( ara::core::CoreErrc::kInvalidArgument );
   } );

   EXPECT_CALL( *m_fileStorage_p, OpenFileReadOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( [&]()
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>::FromValue( std::move( readAccessor ) );
   } );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_FAILED );
}

TEST_F( dia_DemEventMemoryPersistenceModuleAraPer_UT, restoreWithSuccess )
{
   dia::dem::DemEventMemoryPersistenceModuleAraPer araPer;
   std::vector<uint8_t>                            db;
   ara::core::Vector<ara::core::Byte>              readEvent { ara::core::Byte( 0x31 ), ara::core::Byte( 0x32 ), ara::core::Byte( 0x33 ), ara::core::Byte( 0x34 ), ara::core::Byte( 0x35 ) };

   EXPECT_CALL( *m_fileStorage_p, OpenFileStorage( ARA_PER_INSTANCE_SPECIFIER ) ).WillOnce( [&](auto&)
   {
      return m_fileStorage_p;
   } );

   EXPECT_CALL( *m_fileStorage_p, FileExists( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( Return( ara::core::Result<bool>( true ) ) );

   auto readAccessor = std::make_unique<ara::per::ReadAccessor>();

   EXPECT_CALL( *readAccessor, ReadBinary() ).WillOnce( [&]()
   {
      return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue( readEvent );
   } );

   EXPECT_CALL( *m_fileStorage_p, OpenFileReadOnly( ara::core::StringView( ARA_PER_FILE_NAME ) ) ).WillOnce( [&]()
   {
      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>::FromValue( std::move( readAccessor ) );
   } );

   auto res = araPer.restore( db, ARA_PER_FILE_NAME );

   EXPECT_EQ( res, dia::DIA_SUCCESS );

   std::vector<uint8_t> expectedReadEvent = { 0x31, 0x32, 0x33, 0x34, 0x35 };

   EXPECT_EQ( db, expectedReadEvent ) << "Read Event data is not as expected";
}
