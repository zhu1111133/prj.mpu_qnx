//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

struct ProcessProxyHandler
{
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;
   uint32_t                                                                          byteOffset;
   uint32_t                                                                          minDataElementLength;
};

class ReadByDataElement
   : public dia::ukernel::IActivatable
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

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READBYDATAELEMENT_H_INCLUDED
