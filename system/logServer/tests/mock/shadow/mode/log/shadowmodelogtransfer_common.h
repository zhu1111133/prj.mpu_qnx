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
 * \\file  shadowmodelogtransfer_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for shadowmodelogtransfer
 *
 */
#ifndef SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_H_INCLUDED
#define SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_H_INCLUDED

#include <impl_type_string.h>

namespace ara
{
namespace com
{
using ServiceIdentifier = std::string;
using ServiceVersion = std::string;
} // namespace com
} // namespace ara

namespace shadow {
namespace mode {
namespace log {

class Shadowmodelogtransfer
{
public:
    static uint64_t GetServiceIdentifier()
    {
        // uint64_t identifier = ::com::utils::HashFnv1a64("shadow/mode/log/Shadowmodelogtransfer");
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

} // namespace log
} // namespace mode
} // namespace shadow

#endif
