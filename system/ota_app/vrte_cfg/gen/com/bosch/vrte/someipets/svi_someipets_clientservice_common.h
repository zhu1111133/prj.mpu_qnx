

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
 * \\file  svi_someipets_clientservice_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_SomeipEts_ClientService
 *
 */
#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_CLIENTSERVICE_H_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_CLIENTSERVICE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include <cstdint>


namespace com {
namespace bosch {
namespace vrte {
namespace someipets {


class Svi_SomeipEts_ClientService
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.vrte.someipets.Svi_SomeipEts_ClientService")};
        return identifier;
    }
};

} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com

#endif
