/*
 * ReadDataByIdentifier.h
 *
 *  Created on: 17.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ReadDataByIdentifier
   : public IActivatable
{
public:
   ReadDataByIdentifier( std::uint16_t, std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String, std::uint32_t, std::uint32_t )
   {
   }

   virtual ~ReadDataByIdentifier()
   {
   }

   virtual void vProcessRequest( const std::vector<tArgsType>& )
   {
   }

   virtual void vOnTimeout()
   {
   }

   virtual void vOnCancel()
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
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
