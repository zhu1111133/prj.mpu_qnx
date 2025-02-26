//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_SERIALIZERUTIL_UT_MOCKS_ARA_DIAG_GENERIC_ROUTINE_H_INCLUDED
#define TESTS_VRTE_UT_SERIALIZERUTIL_UT_MOCKS_ARA_DIAG_GENERIC_ROUTINE_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>
#include <ara/core/span.h>
#include <ara/diag/meta_info.h>
#include <ara/diag/cancellation_handler.h>
#include <cstdint>

namespace ara {

namespace diag {

class GenericRoutine
{
public:

   struct OperationOutput
   {
      ara::core::Vector<std::uint8_t> responseData {};
   };

public:

   explicit GenericRoutine( const ara::core::InstanceSpecifier& )
   {
   }

   virtual ~GenericRoutine() noexcept
   {
   }

   virtual ara::core::Future<OperationOutput> Start( std::uint16_t,
                                                     ara::core::Span<const std::uint8_t>,
                                                     const MetaInfo&,
                                                     CancellationHandler )
   {
      return ara::core::Future<OperationOutput>{};
   }

private:
   GenericRoutine() = delete;

   GenericRoutine( const GenericRoutine& ) = delete;            // non construction-copyable

   GenericRoutine& operator=( const GenericRoutine& ) = delete; // non copyable

   GenericRoutine( GenericRoutine&& ) =  delete;                // non construction movable

   GenericRoutine& operator=( GenericRoutine&& ) =  delete;     // non movable
};

} //namespace diag

} //namespace ara

#endif // TESTS_VRTE_UT_SERIALIZERUTIL_UT_MOCKS_ARA_DIAG_GENERIC_ROUTINE_H_INCLUDED
