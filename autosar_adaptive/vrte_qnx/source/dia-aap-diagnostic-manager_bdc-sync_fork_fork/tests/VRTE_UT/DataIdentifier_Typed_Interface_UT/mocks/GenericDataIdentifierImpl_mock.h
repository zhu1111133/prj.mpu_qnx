/*
 * GenericDataIdentifier::Impl_mock.h
 *
 *  Created on: 07.01.2021
 *      Author: tva9kor
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/diag/generic_data_identifier.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

class GenericDataIdentifier::Impl
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataIdentifier* interface_obj );

   virtual ~Impl()
   {
   }

//protected:
public:
   GenericDataIdentifier*                                                            interfaceObj;
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType,
      ara::core::Span<const std::uint8_t>,
      const ara::diag::MetaInfo&,
      ara::diag::CancellationHandler );
};

} //diag

} //ara


#endif /* LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_ */
