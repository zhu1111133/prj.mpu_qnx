//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_COMMON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_COMMON_H_INCLUDED

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_bytevectortype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsnegativeresponsecode.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsservicerequesttype.h"
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <vector>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

/**
 * Definition of typedefs for method input parameters
 */

/* typedefs for process*/
    #ifndef SERVICE_GEN_SERVICEHANDLER_ARA_DIAG_INSTANCE_SPECIFIER
    #define SERVICE_GEN_SERVICEHANDLER_ARA_DIAG_INSTANCE_SPECIFIER
using ara_diag_instance_specifier_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType;
    #endif
/* typedefs for process*/
    #ifndef SERVICE_GEN_SERVICEHANDLER_REQUEST_TYPE
    #define SERVICE_GEN_SERVICEHANDLER_REQUEST_TYPE
using request_type_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;
    #endif
/* typedefs for process*/
    #ifndef SERVICE_GEN_SERVICEHANDLER_REQUEST_DATA
    #define SERVICE_GEN_SERVICEHANDLER_REQUEST_DATA
using request_data_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType;
    #endif
/* typedefs for process*/
    #ifndef SERVICE_GEN_SERVICEHANDLER_META_INFO
    #define SERVICE_GEN_SERVICEHANDLER_META_INFO
using meta_info_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType;
    #endif
/* typedefs for cancel*/
    #ifndef SERVICE_GEN_SERVICEHANDLER_META_INFO
    #define SERVICE_GEN_SERVICEHANDLER_META_INFO
using meta_info_t = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType;
    #endif

/**
 * Definition of output structures for methods
 */
struct Outputprocess
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType          response_data;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode response_code;

   Outputprocess( void )
      : response_code( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kGeneralReject )
   {
   }
};

/** Output structure for process **/
using Outputprocess = struct Outputprocess;

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_COMMON_H_INCLUDED
