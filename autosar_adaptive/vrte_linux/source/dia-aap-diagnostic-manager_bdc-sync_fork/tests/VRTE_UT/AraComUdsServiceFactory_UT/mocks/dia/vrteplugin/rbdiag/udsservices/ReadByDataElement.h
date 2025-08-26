#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

struct ProcessProxyHandler
{
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                          araDiagInstanceSpecifier;
   uint32_t                                   byteOffset;
   uint32_t                                   minDataElementLength;
};

class ReadByDataElement
   : public IActivatable
{
public:
   ReadByDataElement( std::uint16_t, std::vector<ProcessProxyHandler>, std::uint32_t )
   {
   }

   virtual ~ReadByDataElement()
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

private:
   std::vector<uint8_t>                             finalResponse;
   std::vector<ProcessProxyHandler>::const_iterator processProxyHandlerIterator;
   const std::vector<ProcessProxyHandler>           processProxyHandlerList;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
