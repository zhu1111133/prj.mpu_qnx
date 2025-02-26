//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCK_FILE_STORAGE_H
#define MOCK_FILE_STORAGE_H

#include "gmock/gmock.h"
#include <ara/per/file_storage.h>
#include <ara/core/string_view.h>

class MockFileStorage
   : public ara::per::FileStorage
{
public:
   MockFileStorage()
   {
   };
   virtual ~MockFileStorage()
   {
   };

   virtual ara::core::Result<ara::core::Vector<ara::core::String>> GetAllFileNames() const noexcept
   {
      return GetAllFileNamesProxy();
   };
   virtual ara::core::Result<void> DeleteFile( ara::core::StringView fileName ) noexcept
   {
      return DeleteFileProxy( fileName );
   };
   virtual ara::core::Result<bool> FileExists( ara::core::StringView fileName ) const noexcept
   {
      return FileExistsProxy( fileName );
   };
   virtual ara::core::Result<void> RecoverFile( ara::core::StringView fileName ) noexcept
   {
      return RecoverFileProxy( fileName );
   };
   virtual ara::core::Result<void> ResetFile( ara::core::StringView fileName ) noexcept
   {
      return ResetFileProxy( fileName );
   };
   virtual ara::core::Result<uint64_t> GetCurrentFileSize( ara::core::StringView fileName ) const noexcept
   {
      return GetCurrentFileSizeProxy( fileName );
   };
   virtual ara::core::Result<ara::per::FileInfo> GetFileInfo( ara::core::StringView fileName ) const noexcept
   {
      return GetCurrentFileInfoProxy( fileName );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileReadWrite( ara::core::StringView fileName ) noexcept
   {
      return OpenFileReadWrite( fileName, ara::per::OpenMode::kAtTheBeginning );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileReadWrite( ara::core::StringView fileName, ara::per::OpenMode const mode ) noexcept
   {
      ara::core::Span<ara::core::Byte> buffer;

      return OpenFileReadWrite( fileName, mode, buffer );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileReadWrite( ara::core::StringView fileName, ara::per::OpenMode mode, ara::core::Span<ara::core::Byte> buffer ) noexcept
   {
      auto resultProxy = OpenFileReadWriteProxy( fileName, mode, buffer );

      if( resultProxy.HasValue() )
      {
         ara::per::UniqueHandle<ara::per::ReadWriteAccessor> value( resultProxy.Value() );

         return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue( std::move( value ) );
      }

      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError( resultProxy.Error() );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>> OpenFileReadOnly( ara::core::StringView fileName ) noexcept
   {
      return OpenFileReadOnly( fileName, ara::per::OpenMode::kAtTheBeginning );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>> OpenFileReadOnly( ara::core::StringView fileName, ara::per::OpenMode const mode ) noexcept
   {
      ara::core::Span<ara::core::Byte> buffer;

      return OpenFileReadOnly( fileName, mode, buffer );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>> OpenFileReadOnly( ara::core::StringView fileName, ara::per::OpenMode mode, ara::core::Span<ara::core::Byte> buffer ) noexcept
   {
      auto resultProxy = OpenFileReadOnlyProxy( fileName, mode, buffer );

      if( resultProxy.HasValue() )
      {
         ara::per::UniqueHandle<ara::per::ReadAccessor> value( resultProxy.Value() );

         return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>::FromValue( std::move( value ) );
      }

      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>::FromError( resultProxy.Error() );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileWriteOnly( ara::core::StringView fileName ) noexcept
   {
      return OpenFileWriteOnly( fileName, ara::per::OpenMode::kAtTheEnd );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileWriteOnly( ara::core::StringView fileName, ara::per::OpenMode const mode ) noexcept
   {
      ara::core::Span<ara::core::Byte> buffer;

      return OpenFileWriteOnly( fileName, mode, buffer );
   };
   virtual ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> OpenFileWriteOnly( ara::core::StringView fileName, ara::per::OpenMode mode, ara::core::Span<ara::core::Byte> buffer ) noexcept
   {
      auto resultProxy = OpenFileWriteOnlyProxy( fileName, mode, buffer );

      if( resultProxy.HasValue() )
      {
         ara::per::UniqueHandle<ara::per::ReadWriteAccessor> value( resultProxy.Value() );

         return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue( std::move( value ) );
      }

      return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError( resultProxy.Error() );
   };

   MOCK_CONST_METHOD0( GetAllFileNamesProxy, ara::core::Result<ara::core::Vector<ara::core::String>>() );
   MOCK_METHOD1( DeleteFileProxy, ara::core::Result<void>( ara::core::StringView fileName ) );
   MOCK_CONST_METHOD1( FileExistsProxy, ara::core::Result<bool>( ara::core::StringView fileName ) );
   MOCK_METHOD1( RecoverFileProxy, ara::core::Result<void>( ara::core::StringView fileName ) );
   MOCK_METHOD1( ResetFileProxy, ara::core::Result<void>( ara::core::StringView fileName ) );
   MOCK_CONST_METHOD1( GetCurrentFileSizeProxy, ara::core::Result<uint64_t>( ara::core::StringView fileName ) );
   MOCK_CONST_METHOD1( GetCurrentFileInfoProxy, ara::core::Result<ara::per::FileInfo>( ara::core::StringView fileName ) );
   MOCK_METHOD3( OpenFileReadWriteProxy, ara::core::Result<ara::per::ReadWriteAccessor*>( ara::core::StringView fileName, ara::per::OpenMode const mode, ara::core::Span<ara::core::Byte> buffer ) );
   MOCK_METHOD3( OpenFileReadOnlyProxy, ara::core::Result<ara::per::ReadAccessor*>( ara::core::StringView fileName, ara::per::OpenMode const mode, ara::core::Span<ara::core::Byte> buffer ) );
   MOCK_METHOD3( OpenFileWriteOnlyProxy, ara::core::Result<ara::per::ReadWriteAccessor*>( ara::core::StringView fileName, ara::per::OpenMode const mode, ara::core::Span<ara::core::Byte> buffer ) );

   MOCK_METHOD( ara::core::Result<std::uint64_t>, GetCurrentFileStorageSize, ( const ara::core::InstanceSpecifier& fs ), ( noexcept ) );

   static ara::core::StringView PROXY_NAME;
   static MockFileStorage*      CREATE_FILE_STORAGE_PTR;
   static MockFileStorage*      CREATE_FILE_STORAGE_PTR2;
};


class MockReadAccessor
   : public ara::per::ReadAccessor
{
public:
   MockReadAccessor()
   {
   };
   virtual ~MockReadAccessor()
   {
   };

   virtual ara::core::Result<char> PeekChar() const noexcept
   {
      return PeekCharProxy();
   }

   virtual ara::core::Result<ara::core::Byte> PeekByte() const noexcept
   {
      return PeekByteProxy();
   }

   virtual ara::core::Result<char> GetChar() noexcept
   {
      return GetCharProxy();
   }

   virtual ara::core::Result<ara::core::Byte> GetByte() noexcept
   {
      return GetByteProxy();
   }

   virtual ara::core::Result<ara::core::String> ReadText() noexcept
   {
      return ReadTextProxy();
   }

   virtual ara::core::Result<ara::core::String> ReadText( uint64_t n ) noexcept
   {
      return ReadText1Proxy( n );
   }

   virtual ara::core::Result<ara::core::Vector<ara::core::Byte>> ReadBinary() noexcept
   {
      return ReadBinaryProxy();
   }

   virtual ara::core::Result<ara::core::Vector<ara::core::Byte>> ReadBinary( uint64_t n ) noexcept
   {
      return ReadBinary1Proxy( n );
   }

   virtual ara::core::Result<ara::core::String> ReadLine( char delimiter = '\n' ) noexcept
   {
      return ReadLineProxy( delimiter );
   }

   virtual uint64_t GetSize() const noexcept
   {
      return GetSizeProxy();
   }

   virtual uint64_t GetPosition() const noexcept
   {
      return GetPositionProxy();
   }

   virtual ara::core::Result<void> SetPosition( uint64_t position ) noexcept
   {
      return SetPositionProxy( position );
   }

   virtual ara::core::Result<uint64_t> MovePosition( ara::per::Origin origin, int64_t offset ) noexcept
   {
      return MovePositionProxy( origin, offset );
   }

   virtual bool IsEof() const noexcept
   {
      return IsEofProxy();
   }

   MOCK_CONST_METHOD0( PeekCharProxy, ara::core::Result<char>() );
   MOCK_CONST_METHOD0( PeekByteProxy, ara::core::Result<ara::core::Byte>() );
   MOCK_METHOD0( GetCharProxy, ara::core::Result<char>() );
   MOCK_METHOD0( GetByteProxy, ara::core::Result<ara::core::Byte>() );
   MOCK_METHOD0( ReadTextProxy, ara::core::Result<ara::core::String>() );
   MOCK_METHOD1( ReadText1Proxy, ara::core::Result<ara::core::String>( uint64_t n ) );
   MOCK_METHOD0( ReadBinaryProxy, ara::core::Result<ara::core::Vector<ara::core::Byte>>() );
   MOCK_METHOD1( ReadBinary1Proxy, ara::core::Result<ara::core::Vector<ara::core::Byte>>( uint64_t n ) );
   MOCK_METHOD1( ReadLineProxy, ara::core::Result<ara::core::String>( char const delim ) );
   MOCK_CONST_METHOD0( GetSizeProxy, uint64_t() );
   MOCK_CONST_METHOD0( GetPositionProxy, uint64_t() );
   MOCK_METHOD1( SetPositionProxy, ara::core::Result<void>( uint64_t position ) );
   MOCK_METHOD2( MovePositionProxy, ara::core::Result<uint64_t>( ara::per::Origin origin, int64_t offsetP ) );
   MOCK_CONST_METHOD0( IsEofProxy, bool() );
};


class MockReadWriteAccessor
   : public ara::per::ReadWriteAccessor
{
public:
   MockReadWriteAccessor()
   {
   };
   virtual ~MockReadWriteAccessor()
   {
   };

   virtual ara::core::Result<char> PeekChar() const noexcept
   {
      return PeekCharProxy();
   }

   virtual ara::core::Result<ara::core::Byte> PeekByte() const noexcept
   {
      return PeekByteProxy();
   }

   virtual ara::core::Result<char> GetChar() noexcept
   {
      return GetCharProxy();
   }

   virtual ara::core::Result<ara::core::Byte> GetByte() noexcept
   {
      return GetByteProxy();
   }

   virtual ara::core::Result<ara::core::String> ReadText() noexcept
   {
      return ReadTextProxy();
   }

   virtual ara::core::Result<ara::core::String> ReadText( uint64_t n ) noexcept
   {
      return ReadText1Proxy( n );
   }

   virtual ara::core::Result<ara::core::Vector<ara::core::Byte>> ReadBinary() noexcept
   {
      return ReadBinaryProxy();
   }

   virtual ara::core::Result<ara::core::Vector<ara::core::Byte>> ReadBinary( uint64_t n ) noexcept
   {
      return ReadBinary1Proxy( n );
   }

   virtual ara::core::Result<ara::core::String> ReadLine( char delimiter = '\n' ) noexcept
   {
      return ReadLineProxy( delimiter );
   }

   virtual uint64_t GetSize() const noexcept
   {
      return GetSizeProxy();
   }

   virtual uint64_t GetPosition() const noexcept
   {
      return GetPositionProxy();
   }

   virtual ara::core::Result<void> SetPosition( uint64_t position ) noexcept
   {
      return SetPositionProxy( position );
   }

   virtual ara::core::Result<uint64_t> MovePosition( ara::per::Origin origin, int64_t offset ) noexcept
   {
      return MovePositionProxy( origin, offset );
   }

   virtual bool IsEof() const noexcept
   {
      return IsEofProxy();
   }

   MOCK_CONST_METHOD0( PeekCharProxy, ara::core::Result<char>() );
   MOCK_CONST_METHOD0( PeekByteProxy, ara::core::Result<ara::core::Byte>() );
   MOCK_METHOD0( GetCharProxy, ara::core::Result<char>() );
   MOCK_METHOD0( GetByteProxy, ara::core::Result<ara::core::Byte>() );
   MOCK_METHOD0( ReadTextProxy, ara::core::Result<ara::core::String>() );
   MOCK_METHOD1( ReadText1Proxy, ara::core::Result<ara::core::String>( uint64_t n ) );
   MOCK_METHOD0( ReadBinaryProxy, ara::core::Result<ara::core::Vector<ara::core::Byte>>() );
   MOCK_METHOD1( ReadBinary1Proxy, ara::core::Result<ara::core::Vector<ara::core::Byte>>( uint64_t n ) );
   MOCK_METHOD1( ReadLineProxy, ara::core::Result<ara::core::String>( char const delim ) );
   MOCK_CONST_METHOD0( GetSizeProxy, uint64_t() );
   MOCK_CONST_METHOD0( GetPositionProxy, uint64_t() );
   MOCK_METHOD1( SetPositionProxy, ara::core::Result<void>( uint64_t position ) );
   MOCK_METHOD2( MovePositionProxy, ara::core::Result<uint64_t>( ara::per::Origin origin, int64_t offsetP ) );
   MOCK_CONST_METHOD0( IsEofProxy, bool() );

   virtual ara::core::Result<void> SyncToFile() noexcept
   {
      return SyncToFileProxy();
   }

   virtual ara::core::Result<void> SetFileSize( uint64_t size ) noexcept
   {
      return SetFileSizeProxy( size );
   }

   virtual ara::core::Result<void> WriteText( ara::core::StringView s ) noexcept
   {
      return WriteTextProxy( s );
   }

   virtual ara::core::Result<void> WriteBinary( ara::core::Span<const ara::core::Byte> b ) noexcept
   {
      return WriteBinaryProxy( b );
   }

   virtual ReadWriteAccessor& operator<<( ara::core::StringView s ) noexcept
   {
      return operatorInProxy( s );
   }

   MOCK_METHOD0( SyncToFileProxy, ara::core::Result<void>() );
   MOCK_METHOD1( SetFileSizeProxy, ara::core::Result<void>( uint64_t size ) );
   MOCK_METHOD1( WriteTextProxy, ara::core::Result<void>( ara::core::StringView s ) );
   MOCK_METHOD1( WriteBinaryProxy, ara::core::Result<void>( ara::core::Span<const ara::core::Byte> b ) );
   MOCK_METHOD1( operatorInProxy, ara::per::ReadWriteAccessor& ( ara::core::StringView s ) );
};

#endif // include protection
