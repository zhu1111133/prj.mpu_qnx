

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
 * \\file  pdcameraintersocitf_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PdCameraInterSocItf
 *
 */
#ifndef COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAINTERSOCITF_H_INCLUDED
#define COM_BOSCH_WAVE3_PDCAMERA_PDCAMERAINTERSOCITF_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>


namespace com {
namespace bosch {
namespace wave3 {
namespace pdcamera {

/**
 * Definition of output structures for methods.
 */
/** Output structure for SendSocMsg. **/
using OutputSendSocMsg = struct OutputSendSocMsg {
	  uint8_t result{};
	};

class PdCameraInterSocItf
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.pdcamera.PdCameraInterSocItf")};
        return identifier;
    }
};

} // namespace pdcamera
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
