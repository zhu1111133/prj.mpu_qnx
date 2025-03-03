#ifndef DIAGLOGCLIENT_H__
#define DIAGLOGCLIENT_H__

#include "gmock/gmock.h"
#include "ara/core/string.h"
using string = ara::core::String;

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
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagLogClient
{
public:

    static DiagLogClient& getInstance()
    {
        static DiagLogClient instance;
        return instance;
    }
    MOCK_METHOD(bool, clearLog, (operationResult&));
    MOCK_METHOD(bool, clearLog, (operationResult&, uint32_t));
    MOCK_METHOD(bool, getClearLogResult, (operationResult&));
    MOCK_METHOD(bool, getClearLogResult, (operationResult&, uint32_t));
    MOCK_METHOD(bool, gatherLog, (bool, operationResult&));
    MOCK_METHOD(bool, gatherLog, (bool, operationResult&, uint32_t));
    MOCK_METHOD(bool, getGatherLogResult, (gatherLogRes&));
    MOCK_METHOD(bool, getGatherLogResult, (gatherLogRes&, uint32_t));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag
#endif // DIAGLOGCLIENT_H__