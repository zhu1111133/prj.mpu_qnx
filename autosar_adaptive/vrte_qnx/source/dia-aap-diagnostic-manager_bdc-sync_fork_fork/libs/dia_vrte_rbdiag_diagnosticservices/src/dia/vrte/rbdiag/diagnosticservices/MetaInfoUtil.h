/// @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <dia_Message.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class MetaInfoUtil
{
public:
   static bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType createMetaInfoFromMessage( std::shared_ptr<ukernel::Message> f_message );
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED
