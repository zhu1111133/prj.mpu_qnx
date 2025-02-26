/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

// C++ standard library headers
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// project headers
#include "dia_DemEventMemoryPersistenceModuleFile.h"
#include <dia_File.h>


namespace dia {

namespace dem {

// ----------------------------------------------------------------------------

tDiaResult DemEventMemoryPersistenceModuleFile::persistEventMemory( std::vector<uint8_t> const& f_Db, const std::string& f_FileName )
{
   DIA_TR_SCOPE();

   dia::ukernel::File demFile( f_FileName );
   tDiaResult         retCode = demFile.open( "wb" );

   if( DIA_SUCCESS == retCode )
   {
      size_t numElements = f_Db.size();

      retCode = demFile.rawWrite( static_cast<uint8_t const*>( &f_Db[0U] ), &numElements );
      DIA_DBG_TR_INF( "Number of bytes (uint8_t chunks) written: %u", numElements );

      demFile.close();
      sync();
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult DemEventMemoryPersistenceModuleFile::restoreEventMemory( std::vector<uint8_t>& f_Db, const std::string& f_FileName )
{
   DIA_TR_SCOPE();

   dia::ukernel::File demFile( f_FileName );

   tDiaResult retCode = DIA_E_FILE_DOES_NOT_EXIST;

   // check if file exists
   if( demFile.doesExist() )
   {
      retCode = demFile.open( "rb" );

      if( DIA_SUCCESS == retCode )
      {
         retCode = demFile.rawRead( f_Db );

         DIA_TR_INF( "Number of bytes (uint8_t chunks) read: %zu", f_Db.size() );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "rawRead returned 0x%x.", retCode );
         }
      }
      else
      {
         DIA_TR_WRN( "Open file failed with ERROR CODE: %u", retCode );
      }

      demFile.close();
   }
   else
   {
      DIA_TR_WRN( "File does not exists. Failed with ERROR CODE: %u", retCode );
   }

   DIA_TR_WRN( "RetCode %u", retCode );

   return retCode;
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
