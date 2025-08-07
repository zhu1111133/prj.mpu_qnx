#ifndef _SEC_MANAGER_INTERFACE_PROXY_H_
#define _SEC_MANAGER_INTERFACE_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>

using crypresult = enum class crypresult:uint8_t {
                    SUCCESS = 0U,
                    FAILURE = 1U
                };

using getseedresult = struct getseedresult {
                        std::vector<uint8_t> seed_str;
                        crypresult result;
                    };

using secaccverifyrequest = struct secaccverifyrequest {
                            uint32_t sec_level;
                            std::vector<uint8_t> cmac_str;
                            };

using odm_data = struct odm_data{
		         uint64_t OdmId;
		         uint32_t OdmInfo;
	             };

namespace com{
namespace bosch{
namespace wave3{
namespace sec_manager{

/** Output structure for GetSeed. **/
using OutputGetSeed = struct OutputGetSeed {
    getseedresult seed_result;
};
/** Output structure for SecAccVerify. **/
using OutputSecAccVerify = struct OutputSecAccVerify {
    crypresult sec_acc_ver_result;
};
using OutputGetFuseODMData = struct OutputGetFuseODMData {
    odm_data odm_data_result;
};

namespace proxy{

class Mock_FindService
{
public:
    using HandleType = ara::common::AraComProxyBase::HandleType;
    MOCK_METHOD(ara::core::Result<std::vector<HandleType>>, FindService, (ara::com::InstanceIdentifier insIden));
};

class SecManagerInterfaceProxy : public ara::common::AraComProxyBase
{
private:
    static SecManagerInterfaceProxy& getInstance()
    {
        static SecManagerInterfaceProxy sInstance;
        return sInstance;
    };

public:
    SecManagerInterfaceProxy() = default;
    explicit SecManagerInterfaceProxy(HandleType type)
    {
        std::ignore = type;
    };
    MOCK_METHOD(ara::core::Future<OutputGetSeed>, GetSeed, (uint32_t));
    MOCK_METHOD(ara::core::Future<OutputSecAccVerify>, SecAccVerify, (secaccverifyrequest));
    MOCK_METHOD(ara::core::Future<OutputGetFuseODMData>, GetFuseODMData, ());
    static Mock_FindService *mock_findService;
    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        return mock_findService->FindService(insIden);
        // std::ignore = insIden;
        // using HandleType = ara::common::AraComProxyBase::HandleType;
        // std::vector<HandleType> handlers{HandleType(insIden)};
        // return ara::core::Result(std::move(handlers));
        // return getInstance().FindServiceImpl();
    };

};
}   // proxy
}   // sec_manager
}   // wave3
}   // bosch
}   // com

#endif  // _MOCK_SEC_MANAGER_INTERFACE_PROXY_H_