/*
 * SecurityAccess::Impl.h
 *
 *  Created on: 24.11.2020
 *      Author: HEX6LR
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_SECURITYACCESSIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_SECURITYACCESSIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/security_access.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

class SecurityAccess::Impl
   : public internal::AraUdsServiceHandler
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, SecurityAccess* interface_obj );

   ~Impl() override = default;

protected:
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ) override;
   void implOffer() override;
   void implStopOffer() override;

   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   // RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
      ara::core::Span<const uint8_t>                               f_requestData,
      const ara::diag::MetaInfo&                                   f_metaInfo,
      ara::diag::CancellationHandler                               f_cancellationHandler
      ) override;

private:

   Impl() = delete;                         // non default construction

   Impl( const Impl& ) = delete;            // non construction-copyable

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // non copyable

   Impl& operator=( Impl&& ) = delete;      // delete move assignment operator

   SecurityAccess*                      interfaceObj;
   std::shared_ptr<IUdsServiceSkeleton> getSeedSkeleton;
   std::shared_ptr<IUdsServiceSkeleton> compareKeySkeleton;

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onGetSeedOutputFutureReady( ara::core::Future<ara::core::Span<std::uint8_t>> getSeedOutputFuture );

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onCompareKeyOutputFutureReady( ara::core::Future<KeyCompareResultType> compareKeyOutputFuture );
};

} // namespace diag

} // namespace ara

#endif
