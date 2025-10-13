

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
 * \\file  adcc_aomdb_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ADCC_AomDB
 *
 */
#ifndef RB_CAMERA_SERVICE_ADCC_AOMDB_H_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_AOMDB_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_array_data.h"
#include "impl_type_array_datatype.h"


namespace rb {
namespace camera {
namespace service {

/**
 * Definition of output structures for methods.
 */
/** Output structure for GetPackageData. **/
using OutputGetPackageData = struct OutputGetPackageData {
	  Array_Data ret{};
	};

class ADCC_AomDB
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("rb.camera.service.ADCC_AomDB")};
        return identifier;
    }
};

} // namespace service
} // namespace camera
} // namespace rb

#endif
