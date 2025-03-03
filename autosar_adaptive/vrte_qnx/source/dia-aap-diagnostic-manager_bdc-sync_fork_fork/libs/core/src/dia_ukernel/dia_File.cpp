/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_FileDir.h>
#include "dia_File.h"

// 3rd library headers

// C++ standard library headers
#include <sys/types.h> //lint !e451 !e537 repeatedly included header file without standard include guard
#include <sys/stat.h>  //lint !e451 !e537 repeatedly included header file without standard include guard
#include <grp.h>       //lint !e451 !e537 repeatedly included header file without standard include guard
#include <fcntl.h>     //lint !e451 !e537 repeatedly included header file without standard include guard
#include <unistd.h>    //lint !e451 !e537 repeatedly included header file without standard include guard
#include <cerrno>
#include <limits>
#include <fstream>
#include <cstring>

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

File::File( char const* f_fileWithPath_p )
   : m_filePathName( f_fileWithPath_p )
{
   DIA_TR_SCOPE();

   processName();
}

//-----------------------------------------------------------------------------

File::File( std::string const f_fileWithPath )
   : m_filePathName( std::move( f_fileWithPath ) )
{
   DIA_TR_SCOPE();

   processName();
}

//-----------------------------------------------------------------------------

File::~File() noexcept
{
   if( isOpen() )
   {
      (void) close();
   }
}

//-----------------------------------------------------------------------------

void File::processName()
{
   // find last path file trailing symbol within the string
   size_t const sep { m_filePathName.find_last_of( "\\/" ) };
   std::string  fileName { m_filePathName };

   if( sep != std::string::npos )
   {
      m_pathName = m_filePathName.substr( 0U, sep );
      fileName   = m_filePathName.substr( sep + 1U, m_filePathName.size() - sep - 1U );
   }

   size_t dot = fileName.find_last_of( "." );

   if( dot != std::string::npos )
   {
      m_fileBaseName = fileName.substr( 0U, dot );
      m_fileExtName  = fileName.substr( dot, fileName.size() - dot );
   }
   else
   {
      m_fileBaseName = fileName;
      m_fileExtName  = "";
   }

   DIA_TR_INF( "File-Path Name: \"%s\"", m_filePathName );
   DIA_TR_INF( "Path Name:      \"%s\"", m_pathName );
   DIA_TR_INF( "FileBase Name:  \"%s\"", m_fileBaseName );
   DIA_TR_INF( "FileExt Name:   \"%s\"", m_fileExtName );
}

//-----------------------------------------------------------------------------

bool File::doesExist() const
{
   DIA_TR_SCOPE();

   struct stat statBuffer;
   bool        retVal { stat( m_filePathName.c_str(), &statBuffer ) == 0 };

   DIA_TR_INF( "returning %s", ( retVal ) ? "\"YES\"" : "\"NO\"" );

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult File::open( char const* f_pOptions )
{
   tDiaResult retVal { DIA_SUCCESS };

   DIA_TR_SCOPE();

   FileDir dir( m_pathName );

   if( !dir.doesExist() )
   {
      retVal = dir.create();

      if( DIA_SUCCESS != retVal )
      {
         DIA_TR_WRN( "Creation of directory %s failed." );

         return retVal;
      }
   }

   m_fd = fopen( m_filePathName.c_str(), f_pOptions );

   if( nullptr == m_fd )
   {
      DIA_TR_WRN( "File open failed with errno %d as string %s ", errno, std::strerror( errno ) );
      retVal = DIA_E_FILE_OPEN_FAILED;
   }
   DIA_TR_INF( "returning 0x%08x (name=\"%s\", options %s)", retVal, m_filePathName.c_str(), f_pOptions );

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult File::close()
{
   DIA_TR_SCOPE();

   if( nullptr == m_fd )
   {
      return DIA_FAILED;
   }

   tDiaResult retCode { DIA_SUCCESS };

   if( fclose( m_fd ) == EOF )
   {
      retCode = DIA_E_FILE_CLOSE_FAILED;
   }
   m_fd = nullptr;
   DIA_TR_INF( "returning 0x%08x", retCode );

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult File::create()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( !m_filePathName.empty() )
   {
      std::ofstream file { m_filePathName.c_str() };
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult File::remove()
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   if( 0 != std::remove( m_filePathName.c_str() ) )
   {
      retVal = DIA_FAILED;
   }
   DIA_TR_INF( "returning 0x%08x", retVal );

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult File::getLine( std::string& f_line )
{
   tDiaResult returnValue { DIA_FAILED };

   if( nullptr == m_fd )
   {
      returnValue = DIA_E_INVALID_FILE_HANDLE;
   }
   else
   {
      char fileBuffer[s_fileBufferSize] { 0U };

      if( fgets( fileBuffer, static_cast<int>( sizeof( fileBuffer ) ), m_fd ) != nullptr )
      {
         f_line.assign( fileBuffer, ::strnlen( fileBuffer, s_fileBufferSize ) );
         returnValue = DIA_SUCCESS;
      }
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

tDiaResult File::getLine( char* f_buffer_p, int32_t f_bufferSize, uint32_t* f_lenReadStr_p )
{
   tDiaResult returnValue { DIA_SUCCESS };

   if( nullptr == f_buffer_p )
   {
      returnValue = DIA_E_INVALID_POINTER;
   }
   else if( nullptr == f_lenReadStr_p )
   {
      returnValue = DIA_E_INVALID_LENGTH;
   }
   else if( nullptr == m_fd )
   {
      returnValue = DIA_E_INVALID_FILE_HANDLE;
   }
   else if( nullptr != fgets( f_buffer_p, f_bufferSize, m_fd ) )
   {
      *f_lenReadStr_p = static_cast<uint32_t>( ::strlen( f_buffer_p ) );
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

tDiaResult File::rawRead( uint8_t* f_data_p, size_t* f_dataLength_p )
{
   DIA_TR_SCOPE();

   tDiaResult returnValue { DIA_FAILED };

   if( nullptr == m_fd )
   {
      returnValue = DIA_E_INVALID_FILE_HANDLE;
   }
   else if( nullptr == f_dataLength_p )
   {
      returnValue = DIA_E_INVALID_LENGTH;
   }
   else if( nullptr == f_data_p )
   {
      returnValue = DIA_E_INVALID_POINTER;
   }
   else
   {
      DIA_TR_INF( "maxBytes = %d", *f_dataLength_p );
      size_t numBytesRead { fread( f_data_p, sizeof( uint8_t ), *f_dataLength_p, m_fd ) };

      if( 0U < numBytesRead )
      {
         *f_dataLength_p = static_cast<uint32_t>( numBytesRead );
         returnValue     = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_ERR( "fread failed (numBytesRead = %d, errno=%s)", numBytesRead, strerror( errno ) );
      }
   }
   DIA_TR_INF( "returned 0x%08x", returnValue );

   return returnValue;
}

//-----------------------------------------------------------------------------

tDiaResult File::rawRead( std::vector<uint8_t>& f_data )
{
   DIA_TR_SCOPE();
   bool retVal = DIA_SUCCESS;

   if( nullptr == m_fd )
   {
      retVal = DIA_FAILED;
   }
   else
   {
      (void) fseek( m_fd, 0, SEEK_END );
      int fsize = (int) ftell( m_fd );
      (void) fseek( m_fd, 0, SEEK_SET );

      if( 0 <= fsize )
      {
         f_data.resize( fsize );

         size_t numBytesRead = fread( f_data.data(), sizeof( uint8_t ), static_cast<size_t>( fsize ), m_fd );

         if( numBytesRead != (size_t) fsize )
         {
            DIA_TR_INF( "rawRead ERR fsize=%i numBytesRead=%u", fsize, (uint32_t) numBytesRead );
            retVal = DIA_FAILED;
         }
      }
      else
      {
         DIA_TR_INF( "fsize is negative" );
         retVal = DIA_FAILED;
      }
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult File::writeLine( char const* f_line_p )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( ( nullptr != m_fd ) && ( nullptr != f_line_p ) )
   {
      if( fprintf( m_fd, "%s\n", f_line_p ) > 0 )
      {
         retCode = DIA_SUCCESS;
      }
   }
   DIA_TR_INF( "returning 0x%08x", retCode );

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult File::rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "rawWrite: = f_data_p=%p f_dataLength_p=%p", f_data_p, f_dataLength_p );

   tDiaResult returnValue { DIA_FAILED };

   if( nullptr == m_fd )
   {
      DIA_TR_INF( "rawWrite: = DIA_E_INVALID_FILE_HANDLE" );
      returnValue = DIA_E_INVALID_FILE_HANDLE;
   }
   else if( nullptr == f_dataLength_p )
   {
      DIA_TR_INF( "rawWrite: = DIA_E_INVALID_LENGTH" );
      returnValue = DIA_E_INVALID_LENGTH;
   }
   else if( nullptr == f_data_p )
   {
      DIA_TR_INF( "rawWrite: = DIA_E_INVALID_POINTER" );
      returnValue = DIA_E_INVALID_POINTER;
   }
   else
   {
      const uint32_t numBytesWritten { static_cast<uint32_t>( fwrite( f_data_p, sizeof( uint8_t ), *f_dataLength_p, m_fd ) ) };
      DIA_TR_INF( "numBytesWritten = %u", numBytesWritten );

      if( 0U < numBytesWritten )
      {
         *f_dataLength_p = numBytesWritten;
         returnValue     = DIA_SUCCESS;
      }
   }
   DIA_TR_INF( "returning 0x%08x", returnValue );

   return returnValue;
}

//-----------------------------------------------------------------------------

bool File::endOfFile()
{
   DIA_TR_SCOPE();

   bool returnValue { true };

   if( nullptr == m_fd )
   {
      DIA_TR_ERR( "returning true. File descriptor is null." );
   }
   else
   {
      returnValue = ( 0 != feof( m_fd ) );
   }
   DIA_TR_INF( "returning %s", ( returnValue ) ? "true" : "false" );

   return returnValue;
}

//-----------------------------------------------------------------------------

tDiaResult File::setGroupByName( const char* f_groupName_p )
{
   DIA_TR_SCOPE();

   int currentFileDescriptor { ::open( m_filePathName.c_str(), O_RDWR ) };

   if( currentFileDescriptor == -1 )
   {
      DIA_TR_ERR( "INVALID FILE DESCRIPTOR" );

      return DIA_E_INVALID_FILE_HANDLE;
   }

   tDiaResult retCode { DIA_FAILED };

   struct group* pGroupInfo { ::getgrnam( f_groupName_p ) };

   if( nullptr != pGroupInfo )
   {
      if( ::fchown( currentFileDescriptor, static_cast<uid_t>( -1 ), pGroupInfo->gr_gid ) != -1 )
      {
         retCode = DIA_SUCCESS;
      }
      else
      {
         //TODO: Add trace with errno translation here.
         DIA_TR_ERR( "FAILED TO MODIFY OWNWERSHIP" );
         DIA_TR_ERR( "      ERRNO: %s\n", strerror( errno ) );
      }
   }
   else
   {
      //TODO: Add trace with errno translation here.
      DIA_TR_ERR( "INVALID GROUP NAME" );
   }

   (void) ::close( currentFileDescriptor );

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult File::setGroupByID( uint32_t f_groupId )
{
   DIA_TR_SCOPE();

   int currentFileDescriptor { ::open( m_filePathName.c_str(), O_RDWR ) };

   if( currentFileDescriptor == -1 )
   {
      DIA_TR_ERR( "INVALID FILE DESCRIPTOR" );

      return DIA_E_INVALID_FILE_HANDLE;
   }

   tDiaResult retCode { DIA_FAILED };

   if( ::fchown( currentFileDescriptor, static_cast<uid_t>( -1 ), static_cast<gid_t>( f_groupId ) ) != -1 )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      //TODO: Add trace with errno translation here.
      DIA_TR_ERR( "FAILED TO MODIFY OWNWERSHIP" );
   }

   (void) ::close( currentFileDescriptor );

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult File::changeMode( dia_FileMode f_fileMode )
{
   DIA_TR_SCOPE();

   int currentFileDescriptor { ::open( m_filePathName.c_str(), O_RDWR ) };

   if( currentFileDescriptor == -1 )
   {
      DIA_TR_ERR( "INVALID FILE DESCRIPTOR" );

      return DIA_E_INVALID_FILE_HANDLE;
   }

   tDiaResult retCode { DIA_FAILED };

   // Following code might be moved to dia_File.chmod(mode_t mode)
   if( ::fchmod( currentFileDescriptor, f_fileMode ) != -1 )
   {
      retCode = DIA_SUCCESS;
   }
   else
   {
      //TODO: Add trace with errno translation here.
      DIA_TR_ERR( "FAILED TO CHANGE MODE" );
   }

   (void) ::close( currentFileDescriptor );

   return retCode;
}

//-----------------------------------------------------------------------------

uint32_t File::getSize()
{
   DIA_TR_SCOPE();

   uint32_t      retVal { std::numeric_limits<uint32_t>::max() }; //error
   std::ifstream currentFileStream( m_filePathName.c_str(), std::ios::binary );

   if( !currentFileStream.fail() )
   {
      currentFileStream.seekg( 0LL, std::ios::end );

      auto const currentFileStreamSize = currentFileStream.tellg(); // This limits the filesize to ~2GB which should be acceptable for now

      if( -1 == currentFileStreamSize )
      {
         DIA_TR_ERR( "std::istream::tellg returned -1 for file %s.", m_filePathName.c_str() );
      }
      else
      {
         DIA_TR_INF( "File size is %d bytes", currentFileStreamSize );

         if( currentFileStreamSize >= 0 )
         {
            retVal = static_cast<uint32_t>( currentFileStreamSize );
         }
         else
         {
            DIA_TR_ERR( "Incorrect size %d for file %s.", currentFileStreamSize, m_filePathName.c_str() );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "File '%s' cannot be opened.", m_filePathName.c_str() );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

bool File::readFile( char const* f_name_p, std::vector<uint8_t>& f_data )
{
   bool retVal { false };

   if( f_name_p )
   {
      File file { f_name_p };

      if( DIA_SUCCESS == file.open( "rb" ) )
      {
         retVal = ( file.rawRead( f_data ) == DIA_SUCCESS );
         file.close();
      }
   }

   return retVal;
}

//-----------------------------------------------------------------------------

bool File::writeFile( char const* f_name_p, std::vector<uint8_t> const& f_data )
{
   return writeFile( f_name_p, f_data.data(), f_data.size() );
}

//-----------------------------------------------------------------------------

bool File::writeFile( char const* f_name_p, std::string const& f_data )
{
   return writeFile( f_name_p, reinterpret_cast<const uint8_t*>( f_data.data() ), f_data.size() );
}

//-----------------------------------------------------------------------------

bool File::writeFile( char const* f_name_p, uint8_t const* f_data_p, size_t f_numBytes )
{
   bool retVal { false };

   if( f_name_p )
   {
      File file { f_name_p };

      if( DIA_SUCCESS == file.open( "wb" ) )
      {
         size_t numBytesWritten { f_numBytes };

         if( f_numBytes )
         {
            if( f_data_p && ( file.rawWrite( f_data_p, &numBytesWritten ) == DIA_SUCCESS ) )
            {
               if( numBytesWritten == f_numBytes )
               {
                  retVal = true;
               }
            }
         }
         else
         {
            retVal = true;
         }

         file.close();
      }
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult File::readChunkData( int32_t const f_iposStart, int32_t const f_iposEnd, std::string& f_data_p )
{
   DIA_TR_SCOPE();
   tDiaResult retVal { DIA_SUCCESS };

   std::ifstream currentFileStream( m_filePathName.c_str(), std::ios::binary );

   int32_t posBeg { 0 };

   currentFileStream.seekg( 0, std::ios::end );
   auto const fsize = currentFileStream.tellg();

   if( ( f_iposStart < posBeg ) || ( fsize < f_iposEnd ) )
   {
      DIA_TR_ERR( "Input parameter is out of range" );
      retVal = DIA_FAILED;
   }
   else if( f_iposStart > f_iposEnd )
   {
      DIA_TR_ERR( "Start point can't be greater than end point" );
      retVal = DIA_FAILED;
   }
   else
   {
      currentFileStream.seekg( f_iposStart, std::ios::beg );
      std::string data( ( f_iposEnd - f_iposStart ), '\0' ); // construct string to stream size
      currentFileStream.read( &data[0], ( f_iposEnd - f_iposStart ) );
      f_data_p = data;
      currentFileStream.close();
   }

   return retVal;
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
