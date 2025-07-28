//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_INCLUDED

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

class ReadDataByIdentifier
   : public engine::ServiceHandlerUDS,
     public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener,
     public dia::ukernel::IActivatable
{
public:
   ReadDataByIdentifier( std::uint16_t did, std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, std::uint32_t minRespLength, std::uint32_t maxRespLength );

   ~ReadDataByIdentifier() override;

   virtual void vProcessRequest( const std::vector<tArgsType>& ) override;
   virtual void vOnCancel() override;

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   virtual dia::tDiaResult activate() override;
   virtual dia::tDiaResult deactivate() override;

private:
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;
   std::uint32_t                                                                     minRespLength;
   std::uint32_t                                                                     maxRespLength;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_INCLUDED
