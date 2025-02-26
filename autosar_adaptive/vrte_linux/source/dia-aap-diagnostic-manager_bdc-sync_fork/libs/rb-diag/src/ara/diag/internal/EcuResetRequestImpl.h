/*
 * \file
 * \brief      EcuResetRequest::Impl Class
 *
 * \component  Diagnostics
 * \ingroup    rb-diag
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ECURESETREQUESTIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ECURESETREQUESTIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/ecu_reset_request.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

class EcuResetRequest::Impl
   : public internal::AraUdsServiceHandler
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, EcuResetRequest* interface_obj );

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
   Impl() = delete;                         // delete default constructor

   Impl( const Impl& ) = delete;            // delete copy constructor

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // delete copy assignment operator
   Impl& operator=( Impl&& )      = delete; // delete move assignment operator

   EcuResetRequest*                     interfaceObj;
   std::shared_ptr<IUdsServiceSkeleton> resetRequestSkeleton;
   std::shared_ptr<IUdsServiceSkeleton> executeResetSkeleton;
   static ResetRequestType extractResetType( std::uint8_t resetType );

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onResetOperationResultFutureReady( ara::core::Future<void> requestResetOutputFuture );

#if 0 // Not yet supported in VRTE
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onEnableRapidShutdownResultFutureReady( ara::core::Future<void> enableRapidShutdownOutputFuture );
#endif
};

} // namespace diag

} // namespace ara

#endif
