#ifndef PROXYMANAGER_HPP
#define PROXYMANAGER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "ara/ara_ucm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class ProxyManager
{
public:
    using Ptr = std::unique_ptr<ProxyManager>;
    using Proxy = ::ara::ucm::pkgmgr::proxy::PackageManagementProxy;

    explicit ProxyManager(ComponentParameterRef& paraRef)
        : m_paraRef(paraRef)
    {
    }

    virtual ~ProxyManager() = default;

    virtual void startFindService(UInt32 = 0U)
    {
    }

    void stopFindService()
    {
    }

public:
    static inline bool s_availableReturnFalse{false};

protected:
    virtual bool available(InstanceId sid, std::shared_ptr<Proxy> proxy)
    {
        if (s_availableReturnFalse) return false;
        m_proxyMap[sid] = std::move(proxy);
        return true;
    }

    virtual bool unavailable(InstanceId sid)
    {
        return (m_proxyMap.erase(sid) > 0U);
    }

    std::shared_ptr<Proxy> getInstance(InstanceId sid)
    {
        auto it = m_proxyMap.find(sid);
        if (it == m_proxyMap.end()) {
            return nullptr;
        }
        return it->second;
    }

private:
    ComponentParameterRef& m_paraRef;
    Map<InstanceId, std::shared_ptr<Proxy>> m_proxyMap{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
