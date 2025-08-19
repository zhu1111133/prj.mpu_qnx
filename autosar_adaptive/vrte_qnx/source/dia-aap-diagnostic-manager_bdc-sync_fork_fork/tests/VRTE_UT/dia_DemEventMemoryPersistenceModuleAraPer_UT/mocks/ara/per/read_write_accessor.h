//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_READ_WRITE_ACCESSOR
#define TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_READ_WRITE_ACCESSOR

#include <gmock/gmock.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>
#include <ara/core/span.h>
#include <ara/core/vector.h>

namespace ara {

namespace per {

class ReadAccessor
{
public:
   MOCK_METHOD( ara::core::Result<ara::core::Vector<ara::core::Byte>>, ReadBinary, ( ), ( noexcept ) );
};

class ReadWriteAccessor
   : public ReadAccessor
{
public:
   MOCK_METHOD( ara::core::Result<void>, WriteBinary, ( ara::core::Span<const ara::core::Byte> b ), ( noexcept ) );
   MOCK_METHOD( ara::core::Result<void>, SyncToFile, ( ), ( noexcept ) );
};

}  // namespace per

}  // namespace ara

#endif // TESTS_VRTE_UT_DIA_DEMEVENTMEMORYPERSISTENCEMODULEARAPER_UT_MOCKS_ARA_PER_READ_WRITE_ACCESSOR
