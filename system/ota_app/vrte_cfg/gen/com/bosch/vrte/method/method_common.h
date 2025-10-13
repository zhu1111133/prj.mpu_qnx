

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
 * \\file  method_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Method
 *
 */
#ifndef COM_BOSCH_VRTE_METHOD_METHOD_H_INCLUDED
#define COM_BOSCH_VRTE_METHOD_METHOD_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_msgresponse.h"
#include "impl_type_msgrequest.h"


namespace com {
namespace bosch {
namespace vrte {
namespace method {

/**
 * Definition of output structures for methods.
 */
/** Output structure for MethodIO. **/
using OutputMethodIO = struct OutputMethodIO {
	  MsgResponse m_value_out{};
	  bool m_res_out{};
	};

class Method
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.vrte.method.Method")};
        return identifier;
    }
};

} // namespace method
} // namespace vrte
} // namespace bosch
} // namespace com

#endif
