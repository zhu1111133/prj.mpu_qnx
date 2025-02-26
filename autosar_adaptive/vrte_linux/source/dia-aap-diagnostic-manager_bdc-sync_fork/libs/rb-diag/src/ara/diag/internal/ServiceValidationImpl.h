/**
 * \file
 *
 * \brief ServiceValidation::Impl class header
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_SERVICEVALIDATIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_SERVICEVALIDATIONIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/service_validation.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

/**
 * @class
 * @brief Implementation class of ServiceValidation class
 */
class ServiceValidation::Impl
   : public internal::AraUdsServiceHandler
{
public:

   /**
    *  @brief Constructor
    *
    *  @details Get skeleton class for validate and confirmation from factory class
    *
    *  @param[in] ara_diag_instance_specifier Instance specifier which is used to communicate with rb-dm
    *  @param[in] interface_obj Pointer to the user interface class
    */
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ServiceValidation* interface_obj );

   /**
    *  @brief Destructor
    */
   ~Impl() override = default;

protected:

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ) override;

   /**
    *  @brief Transfer Offer request from user interface to common service interface skeleton
    */
   void implOffer() override;

   /**
    * @brief Transfer StopOffer request from user interface to common service interface skeleton
    */
   void implStopOffer() override;

   /**
    * @brief Transfer process request from common service interface skeleton to user interface class
    *
    * @details This method is called from AraComUdsServiceSkeleton class which is an interface for the common service interface for service handlers
    * and calls SeviceValidation class which is user interface class.<br>
    * This method calls ServiceValidation::Validate() or ServiceValidation::Confirmation() based on the content of f_requestData according to f_requestType argument.
    *
    * @param[in] f_requestType Request type to process
    * @param[in] f_requestData Request data to process
    *
    * @return response of processing
    */
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   // RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   // RULECHECKER_comment(1, 1, check_max_parameters, "analyzed by PWI #34512", true);
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
      ara::core::Span<const uint8_t>                               f_requestData,
      const ara::diag::MetaInfo&                                   f_metaInfo,
      ara::diag::CancellationHandler                               f_cancellationHandler
      ) override;

private:
   Impl( const Impl& ) = delete;

   Impl( Impl&& ) = delete;

   Impl& operator=( const Impl& ) = delete;
   Impl& operator=( Impl&& )      = delete;

   ServiceValidation* interfaceObj;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);                                                                                                                                               /// Pointer to the user interface class
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onValidateOperationOutputFutureReady( ara::core::Future<void> validateOperationOutputFuture );         /// Callback function which is called from user interface class as response of validate()

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onConfirmationOperationOutputFutureReady( ara::core::Future<void> confirmationOperationOutputFuture ); /// Callback function which is called from user interface class as response of confirmation()

   std::shared_ptr<IUdsServiceSkeleton> serviceValidationValidateSkeleton;                                                                                                                 /// Skeleton for validate
   std::shared_ptr<IUdsServiceSkeleton> serviceValidationConfirmationSkeleton;                                                                                                             /// Skeleton for confirmation
};

} // namespace diag

} // namespace ara

#endif
