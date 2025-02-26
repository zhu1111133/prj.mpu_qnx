// //! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED

#include <ara/diag/dynamic_access_list_diag_service_builder.h>

namespace ara {

namespace diag {

class Impl
{
public:
   MOCK_METHOD( ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>, getDynamicAccessList, ( ) );
};

}

}


#endif // TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED
