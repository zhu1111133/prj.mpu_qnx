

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
 * \\file  persistencyinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PersistencyInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_PERSISTENCY_PERSISTENCYINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_PERSISTENCY_PERSISTENCYINTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"
#include "impl_type_opresult.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_datareadres.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace persistency {

/**
 * Definition of output structures for methods.
 */
/** Output structure for persistencyOperation. **/
using OutputpersistencyOperation = struct OutputpersistencyOperation {
	  string res{};
	};
/** Output structure for psisSetVal. **/
using OutputpsisSetVal = struct OutputpsisSetVal {
	  opresult res{};
	};
/** Output structure for psisGetVal. **/
using OutputpsisGetVal = struct OutputpsisGetVal {
	  string val{};
	};
/** Output structure for psisSetByteArray. **/
using OutputpsisSetByteArray = struct OutputpsisSetByteArray {
	  opresult res{};
	};
/** Output structure for psisGetByteArray. **/
using OutputpsisGetByteArray = struct OutputpsisGetByteArray {
	  dataReadRes ret{};
	};

class PersistencyInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.persistency.PersistencyInterface")};
        return identifier;
    }
};

} // namespace persistency
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
