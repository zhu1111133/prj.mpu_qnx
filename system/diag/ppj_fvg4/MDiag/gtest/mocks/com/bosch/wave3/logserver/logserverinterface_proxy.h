#ifndef _LOG_SERVER_INTERFACE_PROXY_H_
#define _LOG_SERVER_INTERFACE_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/string.h"
#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>

using string = ara::core::String;
// using operationResult = enum operationResult: uint8_t
// 	{
// 	    E_SUCCESS = 0,
// 	    E_ERROR = 1,
// 	    E_ONGOING = 2
// 	};
using orinInfo = enum class orinInfo:uint8_t {
                    E_MASTER = 0U,
                    E_SLAVE = 1U
                };

using operationResult = enum class operationResult:uint8_t {
                            E_SUCCESS = 0U,
                            E_ERROR = 1U,
                            E_ONGOING = 2U
                        };

using gatherLogRes = struct gatherLogRes {
                        operationResult result;
                        string path;
                    };
namespace com{
namespace bosch{
namespace wave3{
namespace logserver{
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
namespace proxy{

class LogServerInterfaceProxy : public ara::common::AraComProxyBase
{
public:
    LogServerInterfaceProxy() = default;
    explicit LogServerInterfaceProxy(HandleType type)
    {
        std::ignore = type;
    };

    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
    };

    MOCK_METHOD(ara::core::Future<OutputclearLog>, clearLog, ());
    MOCK_METHOD(ara::core::Future<OutputgetClearLogResult>, getClearLogResult, ());
    MOCK_METHOD(ara::core::Future<OutputgatherLog>, gatherLog, (orinInfo));
    MOCK_METHOD(ara::core::Future<OutputgetGatherLogResult>, getGatherLogResult, ());
};
}   // proxy
}   // logserver
}   // wave3
}   // bosch
}   // com

#endif  // _LOG_SERVER_INTERFACE_PROXY_H_