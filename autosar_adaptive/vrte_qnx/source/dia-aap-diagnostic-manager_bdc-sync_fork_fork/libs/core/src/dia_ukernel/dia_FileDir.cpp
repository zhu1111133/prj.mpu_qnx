/*!
 * \file
 *
 * \brief      Directory handling
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_FileDir.h>

// 3rd library headers

// C++ standard library headers
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

FileDir::FileDir( std::string const f_name, dia_enFilePermission f_permissions )
   : m_dirName( std::move( f_name ) ),
     m_permissions( f_permissions )
{
}

//-----------------------------------------------------------------------------

FileDir::FileDir( const char* f_name_p, dia_enFilePermission f_permissions )
   : m_dirName( f_name_p ),
     m_permissions( f_permissions )
{
}

//-----------------------------------------------------------------------------

int FileDir::mkpath( std::string f_path, mode_t f_mode )
{
   DIA_TR_SCOPE();
   int retValue { 0 };

   if( f_path.empty() )
   {
      DIA_TR_INF( "Directory string is empty." );

      return retValue;
   }

   // check if the path ends with a  / --> we can handle everything in loop
   if( f_path[f_path.size() - 1] != '/' )
   {
      f_path += '/';
   }

   size_t curPathPos { 0U };

   while( ( curPathPos = f_path.find_first_of( '/', curPathPos ) ) != std::string::npos )
   {
      std::string const subPath { f_path.substr( 0, curPathPos++ ) };

      // check is needed for a leading / --> we can skip creation
      if( !subPath.empty() )
      {
         if( ( retValue = mkdir( subPath.c_str(), f_mode ) ) && errno != EEXIST )
         {
            DIA_TR_ERR( "CREATION OF DIRECTORY \"%s\" FAILED WITH ERRNO %d as string %s !", subPath.c_str(), errno, std::strerror( errno ) );

            return retValue;
         }
      }
   }

   return retValue;
}

//-----------------------------------------------------------------------------

tDiaResult FileDir::create()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( !doesExist() )
   {
      // @TODO: set permissions according to the m_permissions attribute
      if( mkpath( m_dirName.c_str(), S_IRWXU | S_IRWXG | S_IRWXO ) != 0 )
      {
         DIA_TR_ERR( "CREATION OF DIRECTORY \"%s\" FAILED WITH ERRNO %d as string %s !", m_dirName.c_str(), errno, std::strerror( errno ) );
         retCode = DIA_E_DIR_CREATE_FAILED;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult FileDir::remove()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_E_OPERATION_INVALID };

   if( doesExist() )
   {
      if( rmdir( m_dirName.c_str() ) != 0 )
      {
         DIA_TR_ERR( "DELETION OF DIRECTORY \"%s\" FAILED WITH ERRNO %d as string %s !", m_dirName.c_str(), errno, std::strerror( errno ) );
         retCode = DIA_E_DIR_DELETE_FAILED;
      }
      else
      {
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

bool FileDir::doesExist() const
{
   DIA_TR_SCOPE();

   bool retCode { false };

   struct stat currentFileStatus;

   if( ( stat( m_dirName.c_str(), &currentFileStatus ) == 0 ) && S_ISDIR( currentFileStatus.st_mode ) )
   {
      retCode = true;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
