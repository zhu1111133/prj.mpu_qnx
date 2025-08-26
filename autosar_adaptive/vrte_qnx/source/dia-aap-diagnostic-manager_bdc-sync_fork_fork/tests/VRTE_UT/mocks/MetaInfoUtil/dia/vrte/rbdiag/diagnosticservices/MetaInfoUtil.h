//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <dia_Message.h>
#include "gmock/gmock.h"
#include <mock_delegatee.h>
#include "MetaInfoUtilMock.h"

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class MetaInfoUtil
{
public:
   static bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType createMetaInfoFromMessage( std::shared_ptr<ukernel::Message> f_message );
};

bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType MetaInfoUtil::createMetaInfoFromMessage( std::shared_ptr<ukernel::Message> f_message )
{
   return MetaInfoUtilMock::GetDelegatee().createMetaInfoFromMessage( f_message );
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTIL_H_INCLUDED
