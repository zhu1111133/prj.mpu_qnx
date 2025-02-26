#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_TRANSFERDATA_H
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_TRANSFERDATA_H

#include <dia_IActivatable.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class TransferData
   : public dia::ukernel::IActivatable
{
public:
   TransferData( std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String )
   {
   }

   virtual ~TransferData()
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

#endif
