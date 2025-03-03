#ifndef DIAGDMCLIENT_H__
#define DIAGDMCLIENT_H__

#include "ara/diag/internal/testerpresenteventinterface_proxy.h"

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagDMClient
{

public:
    static DiagDMClient& getInstance()
    {
        static DiagDMClient instance;
        return instance;
    }
    void stop() const;

private:
    DiagDMClient();
    ~DiagDMClient() = default;
    DiagDMClient(const DiagDMClient& copy) = delete;
    DiagDMClient& operator=(const DiagDMClient& assign) = delete;
    bool findAndSubscribeTesterPresentEvent();
    void receiveFuncTesterPresernt();

    std::unique_ptr<ara::diag::internal::proxy::TesterPresentEventInterfaceProxy> m_TesterPresentEventInterface_Proxy;
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGDMCLIENT_H__
