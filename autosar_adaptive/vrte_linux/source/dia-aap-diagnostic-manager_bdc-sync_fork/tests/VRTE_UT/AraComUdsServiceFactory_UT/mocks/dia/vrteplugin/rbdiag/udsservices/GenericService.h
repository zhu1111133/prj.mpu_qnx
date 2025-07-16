#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_GENERICSERVICE_H
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_GENERICSERVICE_H

#include <dia_ServiceHandlerUDS.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class GenericService
   : public IActivatable
{
public:
   GenericService( std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String, uint8_t )
   {
   }

   GenericService( std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String, uint8_t, uint8_t )
   {
   }

   virtual ~GenericService()
   {
   }

   virtual void vProcessRequest( std::vector<tArgsType> const& )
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

   dia::tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   dia::tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif
