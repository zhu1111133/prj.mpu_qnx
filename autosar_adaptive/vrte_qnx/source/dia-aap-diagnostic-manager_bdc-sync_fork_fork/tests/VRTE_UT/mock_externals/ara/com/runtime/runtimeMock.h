//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIMEMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIMEMOCK_H_INCLUDED

#include <gmock/gmock.h>
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "ara/com/com_error_domain.h"
#include "mock_delegatee.h"
namespace ara {

namespace com {

/** @brief Forward declaration of InstanceIdentifier. */
class InstanceIdentifier;

/** @brief Forward declaration of InstanceIdentifierContainer. */
using InstanceIdentifierContainer = ara::core::Vector<InstanceIdentifier>;

namespace runtime {

class araComRuntimeMock
   : public MockDelegatee<araComRuntimeMock>
{
public:
   static inline const char* GetMockName()
   {
      return "araComRuntimeMock";
   }

   static araComRuntimeMock& GetDelegatee()
   {
      return MockDelegatee<araComRuntimeMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::InstanceIdentifierContainer>, ResolveInstanceIDs, ( ara::core::InstanceSpecifier modelName ) );
};

} // namespace runtime

} // namespace com

} // namespace ara
#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_RUNTIME_RUNTIMEMOCK_H_INCLUDED
