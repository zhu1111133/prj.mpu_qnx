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
 * \\file  sysinfointerface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for SysInfoInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_H_INCLUDED

#include <string>
using namespace std;

// #include "ara/com/types.h"
// #include "ara/runtime.h"
// #include "utils/HashFnv1a.hpp"
// #include "ara/com/exceptions.hpp"
// //------------------
// #include "impl_type_string.h"
#include "impl_type_sysinforesult.h"
#include "impl_type_sysinfo.h"
#include "impl_type_updateinfo.h"
#include "impl_type_union_type.h"

namespace ara
{
namespace com
{
using ServiceIdentifier = std::string;
using ServiceVersion = std::string;

template<typename MethodOutput_T, typename... TArgs>
class ProxyMethod
{
};

} // namespace com
} // namespace ara

namespace com
{
    namespace bosch
    {
    namespace wave3
    {
    namespace sysinfo
    {

    /**
     * Definition of output structures for methods.
     */

    /** Output structure for GetSoftwarePartNumber. **/
    using OutputGetSoftwarePartNumber = struct OutputGetSoftwarePartNumber {
        string softwarePartNumber;
        };
    /** Output structure for SetSoftwarePartNumber. **/
    using OutputSetSoftwarePartNumber = struct OutputSetSoftwarePartNumber {
        SysInfoResult result;
        };

    /** Output structure for GetSysInfo. **/
    using OutputGetSysInfo = struct OutputGetSysInfo
    {
        SysInfo sysinfo;
    };
    /** Output structure for GetSparePartNumber. **/
    using OutputGetSparePartNumber = struct OutputGetSparePartNumber
    {
        string sparePartNumber;
    };
    /** Output structure for SetSparePartNumber. **/
    using OutputSetSparePartNumber = struct OutputSetSparePartNumber
    {
        SysInfoResult result;
    };
    /** Output structure for GetEcuSerialNumber. **/
    using OutputGetEcuSerialNumber = struct OutputGetEcuSerialNumber
    {
        string ecuSerialNumber;
    };
    /** Output structure for SetEcuSerialNumber. **/
    using OutputSetEcuSerialNumber = struct OutputSetEcuSerialNumber
    {
        SysInfoResult result;
    };
    /** Output structure for GetVinDataIdentifier. **/
    using OutputGetVinDataIdentifier = struct OutputGetVinDataIdentifier
    {
        string vinDataIdentifier;
    };
    /** Output structure for SetVinDataIdentifier. **/
    using OutputSetVinDataIdentifier = struct OutputSetVinDataIdentifier
    {
        SysInfoResult result;
    };
    /** Output structure for GetProductPartNumber. **/
    using OutputGetProductPartNumber = struct OutputGetProductPartNumber
    {
        string productPartNumber;
    };
    /** Output structure for SetProductPartNumber. **/
    using OutputSetProductPartNumber = struct OutputSetProductPartNumber
    {
        SysInfoResult result;
    };
    /** Output structure for GetProductSerialNumber. **/
    using OutputGetProductSerialNumber = struct OutputGetProductSerialNumber
    {
        string productSerialNumber;
    };
    /** Output structure for SetProductSerialNumber. **/
    using OutputSetProductSerialNumber = struct OutputSetProductSerialNumber
    {
        SysInfoResult result;
    };
      /** Output structure for GetHardwareNumber. **/
  using OutputGetHardwareNumber = struct OutputGetHardwareNumber {
      string hardwareNumber;
  };
  /** Output structure for SetHardwareNumber. **/
  using OutputSetHardwareNumber = struct OutputSetHardwareNumber {
      SysInfoResult result;
  };
    /** Output structure for GetUpdateInfo. **/
    using OutputGetUpdateInfo = struct OutputGetUpdateInfo
    {
        UpdateInfo updateInfo;
    };

      /** Output structure for GetByDID. **/
    using OutputGetByDID = struct OutputGetByDID {
        UNION_Type dataUnion;        
    };
    /** Output structure for SetByDID. **/
    using OutputSetByDID = struct OutputSetByDID {
        SysInfoResult result;        
    };

    class SysInfoInterface
    {
    public:
        static uint64_t GetServiceIdentifier()
        {
            // uint64_t identifier =
            // ::com::utils::HashFnv1a64("com/bosch/wave3/sysinfo/SysInfoInterface");
            return 0;
        }

        static const ara::com::ServiceIdentifier &GetServiceVersion()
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

        static bool IsSerialized()
        {
            return false;
        }
    };

    }    // namespace sysinfo
    }    // namespace wave3
    }    // namespace bosch
}    // namespace com

#endif
