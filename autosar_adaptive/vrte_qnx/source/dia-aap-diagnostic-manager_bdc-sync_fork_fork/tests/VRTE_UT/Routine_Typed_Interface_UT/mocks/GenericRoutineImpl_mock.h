/*
 * GenericRoutine::Impl.h
 *
 *  Created on: 28.10.2020
 *      Author: xza2abt
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICROUTINEIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICROUTINEIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/diag/generic_routine.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

class GenericRoutine::Impl
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericRoutine* interface_obj );

   virtual ~Impl()
   {
   }

//protected:
public:
   GenericRoutine*                                                                   interfaceObj;
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType,
      ara::core::Span<const std::uint8_t>,
      const ara::diag::MetaInfo&,
      ara::diag::CancellationHandler );
};

} //diag

} //ara


#endif /* LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICROUTINEIMPL_H_ */
