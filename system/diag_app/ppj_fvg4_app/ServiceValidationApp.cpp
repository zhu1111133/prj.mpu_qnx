//! @copyright 2018-2025 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceValidationApp.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/core/promise.h>

namespace
{
constexpr std::uint8_t kServiceSecurityAccess{0x27U};
constexpr std::uint8_t kSuppressPositiveResponseBit{0x80U};

bool IsSuppressPositiveResponseRequested(ara::core::Span<const std::uint8_t> requestData)
{
   return (requestData.size() > 1U) && ((requestData[1] & kSuppressPositiveResponseBit) != 0U);
}
} // anonymous namespace

namespace ara {

namespace diag {

namespace swc1 {

ServiceValidationAppl::ServiceValidationAppl( const ara::core::StringView& root_ctx )
   : ServiceValidation{ ara::core::InstanceSpecifier{ ara::core::String{ root_ctx } + "/diag_app_ApplicationComponent/validation" } }
{
}

ServiceValidationAppl::~ServiceValidationAppl() noexcept = default;
ara::core::Future<void> ServiceValidationAppl::Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo )
{
   static_cast<void>( metaInfo );

   ara::core::Promise<void, ara::core::ErrorCode> promise;

   if (requestData.empty())
   {
      std::cout << "ServiceValidationAppl::Validate request data is empty, skip manufacturer validation" << std::endl;
      promise.set_value();
      return promise.get_future();
   }

   if( (requestData[0] == kServiceSecurityAccess) && IsSuppressPositiveResponseRequested(requestData) )
   {
      std::cout << "ServiceValidationAppl::Validate reject SecurityAccess suppress positive response request with NRC 0x12" << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );
      return promise.get_future();
   }

   std::cout << "ServiceValidationAppl::Validate request accepted by manufacturer validation" << std::endl;
   promise.set_value();

   return promise.get_future();
}

ara::core::Future<void> ServiceValidationAppl::Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo )
{
   static_cast<void>( status );
   static_cast<void>( metaInfo );

   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace swc1

} // namespace diag

} // namespace ara
