#ifndef COM_BOSCH_WAVE3_THERMAL_THERMALINFO_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_PROXY_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.h"
#include "ara/com/types.h"
#include "ara/core/vector.h"
#include "ara/core/string.h"
#include "ara/common/mock_aracomproxybase.h"

using string = ara::core::String;
using SysInfo = struct SysInfo {
                   string socVersion;
                   string mcuVersion;
                   string mcuVersion_slave;
                   uint32_t socBoardId;
                   uint32_t mcuBoardId;
                   uint32_t mcuBoardId_slave;
                   string manufacturerLogisticSoftwarePartNumber;
                   string manufacturerEcuSoftwareVersionNumber;
                   string systemSupplierIdentifier;
                   string bootloaderVersion;
                   string bootloaderVersion_slave;
                   string hardwareNumber;
                   string pcba_dmc;
                   string pcba_dmc_slave;
                 };

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo
{
namespace proxy
{
using OutputGetSysInfo = struct OutputGetSysInfo {
    SysInfo sysinfo;        
};


class SysInfoInterfaceProxy : public ara::common::AraComProxyBase
{
public:
    SysInfoInterfaceProxy() = default;
    explicit SysInfoInterfaceProxy(HandleType type)
    {
        std::ignore = type;
    };
    static ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
    };
    MOCK_METHOD(ara::core::Future<OutputGetSysInfo>, GetSysInfo, ());
};

}
}
}
}
}

#endif