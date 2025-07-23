//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_COMMON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_COMMON_H_INCLUDED

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsnegativeresponsecode.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsservicerequesttype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

/**
 * Definition of output structures for methods.
 */
/** Output structure for process. **/
using OutputprocessReset = struct OutputprocessReset
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode response_code;
};

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_COMMON_H_INCLUDED
