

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
 * \\file  svi_hdmapdatadatatransfer_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_HdMapDataDataTransfer
 *
 */
#ifndef HD_MAP_DATA_SVI_HDMAPDATADATATRANSFER_H_INCLUDED
#define HD_MAP_DATA_SVI_HDMAPDATADATATRANSFER_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>


namespace hd {
namespace map {
namespace data {

/**
 * Definition of output structures for methods.
 */
/** Output structure for HdMapAccountErrorData. **/
using OutputHdMapAccountErrorData = struct OutputHdMapAccountErrorData {
	  uint32_t ret{};
	};

class Svi_HdMapDataDataTransfer
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("hd.map.data.Svi_HdMapDataDataTransfer")};
        return identifier;
    }
};

} // namespace data
} // namespace map
} // namespace hd

#endif
