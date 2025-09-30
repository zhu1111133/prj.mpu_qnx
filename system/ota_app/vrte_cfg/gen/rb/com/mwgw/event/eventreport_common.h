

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
 * \\file  eventreport_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for eventReport
 *
 */
#ifndef RB_COM_MWGW_EVENT_EVENTREPORT_H_INCLUDED
#define RB_COM_MWGW_EVENT_EVENTREPORT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include "impl_type_vector_faulteventlistitem.h"


namespace rb {
namespace com {
namespace mwgw {
namespace event {


class EventReport
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.com.mwgw.event.eventReport")};
        return identifier;
    }
};

} // namespace event
} // namespace mwgw
} // namespace com
} // namespace rb

#endif
