#ifndef DIAGLOGCLIENT_H__
#define DIAGLOGCLIENT_H__

#include "DiagBaseClient.h"
#include "com/bosch/wave3/logserver/logserverinterface_proxy.h"
#include <atomic>

namespace diag {
namespace rbcommon {
namespace proxy {
class DiagLogClient : public DiagBaseClient
{
private:
    static std::unique_ptr<com::bosch::wave3::logserver::proxy::LogServerInterfaceProxy> m_LogServerInterface_Proxy;
    DiagLogClient();
    ~DiagLogClient();
    DiagLogClient(const DiagLogClient& copy) = delete;
    DiagLogClient& operator=(const DiagLogClient& assign) = delete;
    bool findAndSubscribeToLogServerInterface(void);

public:
    static DiagLogClient& getInstance()
    {
        static DiagLogClient instance;
        return instance;
    }
    bool clearLog(operationResult& result, uint32_t waitDuration = 20000);
    bool getClearLogResult(operationResult& result, uint32_t waitDuration = 20000);

    bool gatherLog(bool isMaster, operationResult& result, uint32_t waitDuration = 20000);
    bool getGatherLogResult(gatherLogRes& result, uint32_t waitDuration = 20000);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag
#endif // DIAGLOGCLIENT_H__
