//! @copyright 2018-2025 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceValidationApp.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/core/promise.h>

#include <sstream>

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
   : ServiceValidation( ara::core::InstanceSpecifier( ara::core::String( root_ctx ) + "/diag_app_ApplicationComponent/validation" ) )
{
}

ServiceValidationAppl::~ServiceValidationAppl()
{
}

ara::core::Future<void> ServiceValidationAppl::Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& meta_info )
{
   std::cout << "ServiceValidationAppl::Validate received" << std::endl;
   std::cout << "ServiceValidationAppl::Validate requestData: " << requestData.size() << " BYTE: " << std::hex;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "ServiceValidationAppl::Validate - Tester Source Address : " << testerAddress << std::endl;

   for( auto byte : requestData )
   {
      std::cout << "0x" << (int) byte << std::hex << ",";
   }
   std::cout << std::endl;

   ara::core::Promise<void, ara::core::ErrorCode> promise;

   if (requestData.empty())
   {
      std::cout << "ServiceValidationAppl::Validate request data is empty, skip manufacturer validation" << std::endl;
      promise.set_value();
      return promise.get_future();
   }

   // not to update confirmation status when validation is called by set test case or get test result
   if( (requestData.size() > 3U) && (requestData[0] == 0x31U) && (requestData[2] == 0xF0U) && (requestData[3] == 0x0CU) )
   {
      // Return positive when validation is called for RoutineControl RequestResult getting Service Validation result
      if( requestData[1] == 0x03U )
      {
         std::cout << "ServiceValidationAppl::Validation not needed for RoutineControl RequestResult" << std::endl;
         promise.set_value();

         return promise.get_future();
      }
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

ara::core::Future<void> ServiceValidationAppl::Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& meta_info )
{
   std::cout << "ServiceValidationAppl::Confirmation received status " << std::hex << static_cast<int>( status ) << std::endl;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "ServiceValidationAppl::Confirmation - Tester Source Address : " << testerAddress << std::endl;

   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace swc1

} // namespace diag

} // namespace ara
