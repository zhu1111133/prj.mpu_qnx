/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_PersistenceModuleFile.h"
#include <dia_File.h>

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


namespace dia {

namespace persistence {

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceModuleFile::persist( std::vector<uint8_t> const& f_db, const std::string& f_fileName )
{
   DIA_TR_SCOPE();

   dia::ukernel::File outputFile( f_fileName );
   tDiaResult         retCode { outputFile.open( "wb" ) };

   if( DIA_SUCCESS == retCode )
   {
      size_t numElements = f_db.size();

      retCode = outputFile.rawWrite( static_cast<uint8_t const*>( &f_db[0U] ), &numElements );
      DIA_DBG_TR_INF( "Number of bytes (uint8_t chunks) written: %u", numElements );

      outputFile.close();
      sync();
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceModuleFile::restore( std::vector<uint8_t>& f_db, const std::string& f_fileName )
{
   DIA_TR_SCOPE();

   dia::ukernel::File outputFile( f_fileName );

   tDiaResult retCode { DIA_E_FILE_DOES_NOT_EXIST };

   // check if file exists
   if( outputFile.doesExist() )
   {
      retCode = outputFile.open( "rb" );

      if( DIA_SUCCESS == retCode )
      {
         retCode = outputFile.rawRead( f_db );

         DIA_TR_INF( "Number of bytes (uint8_t chunks) read: %zu", f_db.size() );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "rawRead returned 0x%x.", retCode );
         }
      }
      else
      {
         DIA_TR_WRN( "Open file failed with ERROR CODE: %u", retCode );
      }

      outputFile.close();
   }
   else
   {
      DIA_TR_WRN( "File does not exists. Failed with ERROR CODE: %u", retCode );
   }

   DIA_TR_WRN( "RetCode %u", retCode );

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
