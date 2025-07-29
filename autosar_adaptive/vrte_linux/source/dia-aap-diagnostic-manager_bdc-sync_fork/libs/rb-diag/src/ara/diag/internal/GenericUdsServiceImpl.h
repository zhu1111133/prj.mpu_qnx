/*!
 * \file
 *
 * \brief     GenericUDSService::Impl class header
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICUDSSERVICEIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICUDSSERVICEIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/generic_uds_service.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

class GenericUDSService::Impl
   : public internal::AraUdsServiceHandler
{
public:

   //! Constructor
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericUDSService* interface_obj );

   //! Destructor
   ~Impl() override = default;

protected:

   //--- overriding AraUdsServiceHandler methods
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ) override;

   //! Offer service method
   void implOffer() override;

   //! Stop offer service method
   void implStopOffer() override;

   //! Process messages from AraUdsServiceHandler received via ara::com
   // \return rb_diag_udsservices::ServiceResponse - response from the generic service application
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

   //! Generic Service object
   GenericUDSService* interfaceObj;

   //! Generic Service skeleton
   std::shared_ptr<IUdsServiceSkeleton> genericServiceSkeleton;

   //! Method to be called by the Generic Service application
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onGenericServiceOutputFutureReady( ara::core::Future<GenericUDSService::OperationOutput> genericServiceOutputFuture );
};

} // namespace diag

} // namespace ara

#endif
