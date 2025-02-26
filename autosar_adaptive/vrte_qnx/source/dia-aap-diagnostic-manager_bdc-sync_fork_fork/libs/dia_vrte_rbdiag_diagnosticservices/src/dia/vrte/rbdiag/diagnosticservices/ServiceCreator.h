//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED

#include <aradiagd_flatcfg_generated.h>
#include <dia/vrte/rbdiag/diagnosticservices/AbstractServiceFactory.h>
#include <dia_IActivatable.h>
#include <dia_types.h>

#include <memory>
#include <vector>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class ServiceCreator
{
public:
   virtual ~ServiceCreator();

   dia::tDiaResult createServices( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices, AbstractServiceFactory& );
   dia::tDiaResult activateServices();
   dia::tDiaResult deactivateServices();

private:
   void addActivatable( std::shared_ptr<dia::ukernel::IActivatable>&& f_activatable );

   std::vector<std::shared_ptr<dia::ukernel::IActivatable>> m_activatables;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED
