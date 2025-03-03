//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READDATABYIDENTIFIER_H_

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

class ReadDataByIdentifier
   : public engine::ServiceHandlerUDS,
     public IUdsServiceListener,
     public IActivatable
{
public:
   ReadDataByIdentifier( std::uint16_t did, std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, std::uint32_t minRespLength, std::uint32_t maxRespLength );

   ~ReadDataByIdentifier() override;

   virtual void vProcessRequest( const std::vector<tArgsType>& ) override;
   virtual void vOnCancel() override;

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   virtual dia::tDiaResult activate() override;
   virtual dia::tDiaResult deactivate() override;

private:
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                          araDiagInstanceSpecifier;
   std::uint32_t                              minRespLength;
   std::uint32_t                              maxRespLength;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
