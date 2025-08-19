//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICECREATOR_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICECREATOR_H_

#include <dia/vrteplugin/rbdiag/udsservices/AbstractUdsServiceFactory.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia_ConfigurationManager.h>
#include <dia_types.h>
#include <memory>
#include <vector>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ServiceCreator
{
public:
   virtual ~ServiceCreator();

   dia::tDiaResult createServices( const ukernel::ConfigurationManager&, AbstractUdsServiceFactory& );
   dia::tDiaResult activateServices();
   dia::tDiaResult deactivateServices();

private:
   void addActivatable( std::shared_ptr<IActivatable>&& f_activatable );

   std::vector<std::shared_ptr<IActivatable>> activatables;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
