/*
 * GenericDataIdentifier::Impl.h
 *
 *  Created on: 09.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/generic_data_identifier.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

class GenericDataIdentifier::Impl
   : public internal::AraUdsServiceHandler
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataIdentifier* interface_obj );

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

   GenericDataIdentifier*               interfaceObj;
   std::shared_ptr<IUdsServiceSkeleton> readDataByIdentifierSkeleton;
   std::shared_ptr<IUdsServiceSkeleton> writeDataByIdentifierSkeleton;

   // RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onReadOperationOutputFutureReady( ara::core::Future<GenericDataIdentifier::OperationOutput> readOperationOutputFuture );
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onWriteOperationOutputFutureReady( ara::core::Future<void> writeOperationOutputFuture );
};

} // namespace diag

} // namespace ara

#endif
