#ifndef _LOG_SERVER_INTERFACE_PROXY_H_
#define _LOG_SERVER_INTERFACE_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>

using operationResult = enum operationResult: uint8_t
	{
	    E_SUCCESS = 0,
	    E_ERROR = 1,
	    E_ONGOING = 2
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
};
}   // proxy
}   // logserver
}   // wave3
}   // bosch
}   // com

#endif  // _LOG_SERVER_INTERFACE_PROXY_H_