//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED

#include <dia_IActivatable.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>
#include <mutex>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

struct ProcessProxyHandler
{
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy {};
   ara::core::String                                                                 araDiagInstanceSpecifier {};
   std::uint32_t                                                                     byteOffset {};
   std::uint32_t                                                                     minDataElementLength {};
};

class ReadByDataElement
   : public engine::ServiceHandlerUDS,
     public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener,
     public dia::ukernel::IActivatable
{
public:
   ReadByDataElement( std::uint16_t did, std::vector<ProcessProxyHandler> processProxyHandlerLst, std::uint32_t maxResponseLength );

   ~ReadByDataElement() override;

   virtual void vProcessRequest( const std::vector<tArgsType>& ) override;
   virtual void vOnCancel() override;

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   virtual dia::tDiaResult activate() override;
   virtual dia::tDiaResult deactivate() override;

private:
   std::mutex                                       m_Mutex;                     //!< synchronization object used to synchronize concurrent access from multiple threads
   std::vector<uint8_t>                             finalResponse;
   std::vector<ProcessProxyHandler>::const_iterator processProxyHandlerIterator;
   const std::vector<ProcessProxyHandler>           processProxyHandlerList;
   std::uint32_t                                    maxResponseLength;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED
