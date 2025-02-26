/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  servicehandler_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for ServiceHandler
 *
 */
#ifndef SERVICE_SERVICEHANDLER_H_INCLUDED
#define SERVICE_SERVICEHANDLER_H_INCLUDED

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
/** Output structure for process **/
using Outputprocess = struct Outputprocess
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType          response_data;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode response_code;
};

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // SERVICE_SERVICEHANDLER_H_INCLUDED
