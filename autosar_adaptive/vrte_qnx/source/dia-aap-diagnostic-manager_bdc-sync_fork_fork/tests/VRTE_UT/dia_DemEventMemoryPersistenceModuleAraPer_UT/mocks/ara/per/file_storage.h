//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_FILE_STORAGE
#define TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_FILE_STORAGE

#include <memory>
#include <gmock/gmock.h>
#include <mock_delegatee.h>
#include <ara/core/string_view.h>
#include <ara/core/instance_specifier.h>
#include <ara/per/read_write_accessor.h>

namespace ara {

namespace per {

template<typename T>
using SharedHandle = std::shared_ptr<T>;

template<typename T>
using UniqueHandle = std::unique_ptr<T>;

class FileStorage
   : public MockDelegatee<FileStorage>
{
public:
   static inline const char* GetMockName()
   {
      return "FileStorageMock";
   }

   static FileStorage& GetDelegatee()
   {
      return MockDelegatee<FileStorage>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<SharedHandle<FileStorage>>, OpenFileStorage, ( const ara::core::InstanceSpecifier& fs ), ( noexcept ) );
   MOCK_METHOD( ara::core::Result<bool>, FileExists, ( ara::core::StringView fileName ), ( const noexcept ) );
   MOCK_METHOD( ara::core::Result<UniqueHandle<ReadAccessor>>, OpenFileReadOnly, ( ara::core::StringView fileName ), ( noexcept ) );
   MOCK_METHOD( ara::core::Result<UniqueHandle<ReadWriteAccessor>>, OpenFileWriteOnly, ( ara::core::StringView fileName ), ( noexcept ) );
};

inline ara::core::Result<SharedHandle<FileStorage>> OpenFileStorage( const ara::core::InstanceSpecifier& fs ) noexcept
{
   return FileStorage::GetDelegatee().OpenFileStorage( fs );
}

}  // namespace per

}  // namespace ara


#endif /* TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_FILE_STORAGE */
