//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICELISTENER_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICELISTENER_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class IUdsServiceListener
{
public:
   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) = 0;

protected:
   virtual ~IUdsServiceListener() = default;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICELISTENER_H_INCLUDED
