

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
 * \\file  swtestinject_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for SWTestInject
 *
 */
#ifndef COM_BOSCH_WAVE3_TESTINJECT_SWTESTINJECT_H_INCLUDED
#define COM_BOSCH_WAVE3_TESTINJECT_SWTESTINJECT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_test_exe_result.h"
#include "impl_type_testevent.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace testinject {

/**
 * Definition of output structures for methods.
 */
/** Output structure for reportTestExeResult. **/
using OutputreportTestExeResult = void;

class SWTestInject
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.testinject.SWTestInject")};
        return identifier;
    }
};

} // namespace testinject
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
