#ifndef ARA_DIAG_SECURITY_ACCESS_H_INCLUDED
#define ARA_DIAG_SECURITY_ACCESS_H_INCLUDED

#include "ara/core/future.h"
#include <ara/core/instance_specifier.h>
// #include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/diag/meta_info.h>
#include <ara/diag/cancellation_handler.h>
// #include <ara/diag/reentrancy.h>

namespace ara {

namespace diag {

enum class KeyCompareResultType : std::uint8_t
{
   kKeyValid   = 0x00,        ///< Key is valid
   kKeyInvalid = 0x01,        ///< Key is invalid
};


class SecurityAccess
{
public:

   explicit SecurityAccess( const ara::core::InstanceSpecifier& specifier)
   {
        // do nothing
   };

   virtual ~SecurityAccess() noexcept = default;

   virtual ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed(
      ara::core::Span<const std::uint8_t> securityAccessDataRecord,
      const MetaInfo&                     metaInfo,
      CancellationHandler                 cancellationHandler ) = 0;

   virtual ara::core::Future<KeyCompareResultType> CompareKey(
      ara::core::Span<const std::uint8_t> key,
      const MetaInfo&                     metaInfo,
      CancellationHandler                 cancellationHandler ) = 0;
};

}     //namespace diag

} //namespace ara

#endif
