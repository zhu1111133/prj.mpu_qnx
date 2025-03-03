/*
 * RoutineControl.h
 *
 *  Created on: 28.10.2020
 *      Author: HSB3KOR
 */

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ROUTINECONTROL_H_

#include <dia_Routine.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class RoutineControl
   : public IActivatable
{
public:
   RoutineControl( const std::string&, std::uint16_t, routines::RoutineType,
                   std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String, std::map<uint16_t, std::pair<uint32_t, uint32_t>> )
   {
   }

   virtual ~RoutineControl()
   {
   }

   virtual dia::tDiaResult start( std::vector<uint8_t>&, uint8_t )
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult stop( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult requestResult( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   }

   virtual void vOnServiceTimeout()
   {
   }

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse )
   {
   }

   virtual dia::tDiaResult activate()
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult deactivate()
   {
      return DIA_SUCCESS;
   }

private:
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                          araDiagInstanceSpecifier;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
