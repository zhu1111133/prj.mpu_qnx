/*
 * GenericDataIdentifierImpl_mock.h
 *
 *  Created on: 26.08.2021
 *      Author: bot6abt
 */


#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_

#include <ara/core/instance_specifier.h>
#include <bosch/vrte/dia/generic_data_element.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <ara/core/span.h>


namespace bosch {

namespace vrte {

namespace dia {

class GenericDataElement::Impl
{
public:
   Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, bosch::vrte::dia::GenericDataElement* interface_obj );

   virtual ~Impl()
   {
   }

   // protected:
public:
   bosch::vrte::dia::GenericDataElement*                                             interfaceObj;
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType,
      ara::core::Span<const std::uint8_t>,
      const ara::diag::MetaInfo&,
      ara::diag::CancellationHandler );
};

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif /* LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_GENERICDATAIDENTIFIERIMPL_H_ */
