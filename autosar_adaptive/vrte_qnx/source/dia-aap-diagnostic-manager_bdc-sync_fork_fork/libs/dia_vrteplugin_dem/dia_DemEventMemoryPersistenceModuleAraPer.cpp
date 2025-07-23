//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "dia_DemEventMemoryPersistenceModuleAraPer.h"
#include <ara/per/file_storage.h>
#include <ara/per/read_write_accessor.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/span.h>
#include <ara/core/vector.h>

namespace dia {

namespace dem {

const std::string DemEventMemoryPersistenceModuleAraPer::SHORTNAME = "PRPort_DemEventMemoryPersistency";
std::mutex        DemEventMemoryPersistenceModuleAraPer::s_mutex;

// override persistence::IPersistenceModule
tDiaResult DemEventMemoryPersistenceModuleAraPer::persist( std::vector<uint8_t> const& f_db, std::string const& f_fileName )
{
   DIA_TR_SCOPE();
   std::lock_guard<std::mutex>  lock( s_mutex );
   ara::core::InstanceSpecifier instSpec( SHORTNAME.c_str() );

   DIA_TR_INF( "SHORTNAME = %s", SHORTNAME.c_str() );
   auto fileStorageResult = ara::per::OpenFileStorage( instSpec );

   tDiaResult resultValue { DIA_E_STORING_FAILED };

   if( fileStorageResult )
   {
      auto fileStorage             = fileStorageResult.Value();
      auto readWriteAccessorResult = fileStorage->OpenFileWriteOnly( f_fileName.c_str() );

      if( readWriteAccessorResult )
      {
         auto readWriteAccessor = std::move( readWriteAccessorResult ).Value();

         if( !f_db.empty() )
         {
            ara::core::Vector<ara::core::Byte> l_ByteVector( f_db.begin(), f_db.end() );
            auto                               dbSpan = ara::core::MakeSpan( l_ByteVector.data(), l_ByteVector.size() );

            const auto writeResult = readWriteAccessor->WriteBinary( dbSpan );

            if( !writeResult )
            {
               DIA_TR_WRN( "WriteBinary failed. ErrorCode(%u)", writeResult.Error() );

               return resultValue;
            }
            else
            {
               DIA_TR_INF( "write success" );
            }
         }
         else
         {
            DIA_TR_INF( "DB is empty" );
         }
         readWriteAccessor->SyncToFile();
         resultValue = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_ERR( "OpenFileWriteOnly failed" );
      }
   }
   else
   {
      DIA_TR_ERR( "ara::per::OpenFileStorage failed, ErrorMsg = %s", fileStorageResult.Error().Message().data() );
   }

   return resultValue;
}

// override persistence::IPersistenceModule
tDiaResult DemEventMemoryPersistenceModuleAraPer::restore( std::vector<uint8_t>& f_db, const std::string& f_fileName )
{
   DIA_TR_SCOPE();
   std::lock_guard<std::mutex> lock( s_mutex );

   tDiaResult retVal { DIA_FAILED };

   ara::core::InstanceSpecifier instSpec( SHORTNAME.c_str() );
   auto                         fileStorageResult = ara::per::OpenFileStorage( instSpec );

   if( fileStorageResult )
   {
      auto fileStorage = fileStorageResult.Value();
      auto fileExists  = fileStorage->FileExists( f_fileName.c_str() );

      if( !fileExists.HasValue() )
      {
         DIA_TR_ERR( "Could not check for existence of file \"%s\" Error: %s", f_fileName.c_str(), fileExists.Error().Message().data() );
      }
      else if( !fileExists.Value() )
      {
         DIA_TR_INF( "File \"%s\" does not exist.", f_fileName.c_str() );
         retVal = DIA_E_FILE_DOES_NOT_EXIST;
      }
      else
      {
         auto readAccessorResult = fileStorage->OpenFileReadOnly( f_fileName.c_str() );

         if( readAccessorResult )
         {
            auto readAccessor = std::move( readAccessorResult ).Value();

            // read file
            auto readResult = readAccessor->ReadBinary();

            if( !readResult )
            {
               DIA_TR_WRN( "read failed from file (%s) error: %s", f_fileName.c_str(), readResult.Error().Message().data() );
            }
            else
            {
               DIA_TR_INF( "File opened ... now we read it." );
               f_db.clear();
               // allocate the needed storage space for the better performance
               f_db.reserve( readResult.Value().size() );
               // copy read data into vector
               std::transform( readResult.Value().begin(), readResult.Value().end(), std::back_inserter( f_db ),
                               [](ara::core::Byte byte)
                     {
                        return static_cast<unsigned char>( byte );
                     } );
               retVal = DIA_SUCCESS;
               DIA_TR_INF( "%zu bytes are read.", f_db.size() );
            }
         }
         else
         {
            DIA_TR_WRN( "OpenFileReadOnly(%s) from storage %s failed. Error: %s", f_fileName.c_str(), SHORTNAME.c_str(), readAccessorResult.Error().Message().data() );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "OpenFileStorage(%s) failed with %s", SHORTNAME.c_str(), fileStorageResult.Error().Message().data() );
   }

   return retVal;
}

} // namespace dem

} // namespace dia
