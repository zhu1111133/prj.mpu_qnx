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
 * \\file  logserverinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for logServerInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_LOGSERVER_LOGSERVERINTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
// #include "utils/HashFnv1a.hpp"
// #include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_operationresult.h"
#include "impl_type_gatherlogres.h"
#include "impl_type_orininfo.h"

using namespace std;

namespace com {
namespace bosch {
namespace wave3 {
namespace logserver {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for clearLog. **/
  using OutputclearLog = struct OutputclearLog {
      operationResult result;
  };
  /** Output structure for getClearLogResult. **/
  using OutputgetClearLogResult = struct OutputgetClearLogResult {
      operationResult result;
  };
  /** Output structure for gatherLog. **/
  using OutputgatherLog = struct OutputgatherLog {
      operationResult result;
  };
  /** Output structure for getGatherLogResult. **/
  using OutputgetGatherLogResult = struct OutputgetGatherLogResult {
      gatherLogRes res;
  };

class LogServerInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        // uint64_t identifier = ::com::utils::HashFnv1a64("com/bosch/wave3/logserver/LogServerInterface");
        // return identifier;
        return 0;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "0.0";
        return version;
    }

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 0;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
