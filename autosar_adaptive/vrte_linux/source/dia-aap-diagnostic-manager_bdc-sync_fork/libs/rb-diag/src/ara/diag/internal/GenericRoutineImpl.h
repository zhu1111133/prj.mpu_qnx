/*
 * GenericRoutine::Impl.h
 *
 *  Created on: 28.10.2020
 *      Author: xza2abt
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICROUTINEIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICROUTINEIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <ara/diag/generic_routine.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

class GenericRoutine::Impl
   : public internal::AraUdsServiceHandler
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericRoutine* interface_obj );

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
   Impl() = delete;

   Impl( const Impl& ) = delete;

   Impl& operator=( const Impl& ) = delete;

   Impl( Impl&& ) = delete;

   Impl& operator=( Impl&& ) = delete;

   GenericRoutine*                      interfaceObj;
   std::shared_ptr<IUdsServiceSkeleton> routineControlStartSkeleton;
   std::shared_ptr<IUdsServiceSkeleton> routineControlStopSkeleton;
   std::shared_ptr<IUdsServiceSkeleton> routineControlRequestResultSkeleton;
   // RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onRoutineControlStartOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStartOutputFuture );
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onRoutineControlStopOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStopOutputFuture );
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onRoutineControlRequestResultOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlRequestResultOutputFuture );
};

} //diag

} //ara


#endif
