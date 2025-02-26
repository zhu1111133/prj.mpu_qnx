//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "MockFileStorage.h"

ara::core::StringView MockFileStorage::PROXY_NAME               = "PRPort_DemEventMemoryPersistency";
MockFileStorage*      MockFileStorage::CREATE_FILE_STORAGE_PTR  = nullptr;
MockFileStorage*      MockFileStorage::CREATE_FILE_STORAGE_PTR2 = nullptr;

namespace ara {

namespace per {

ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>> OpenFileStorage( const ara::core::InstanceSpecifier& fs ) noexcept
{
   auto key( fs.ToString() );

   using my_result_t = ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>;

   if( key == MockFileStorage::PROXY_NAME )
   {
      if( MockFileStorage::CREATE_FILE_STORAGE_PTR )
      {
         std::unique_ptr<MockFileStorage> fileStorage( MockFileStorage::CREATE_FILE_STORAGE_PTR );
         MockFileStorage::CREATE_FILE_STORAGE_PTR = nullptr;

         return my_result_t::FromValue( std::move( fileStorage ) );
      }
      else if( MockFileStorage::CREATE_FILE_STORAGE_PTR2 )
      {
         std::unique_ptr<MockFileStorage> fileStorage( MockFileStorage::CREATE_FILE_STORAGE_PTR2 );
         MockFileStorage::CREATE_FILE_STORAGE_PTR2 = nullptr;

         return my_result_t::FromValue( std::move( fileStorage ) );
      }
   }

   return my_result_t::FromError( ara::per::PerErrc::kStorageNotFound );
}

} // namespace per

} // namespace ara
