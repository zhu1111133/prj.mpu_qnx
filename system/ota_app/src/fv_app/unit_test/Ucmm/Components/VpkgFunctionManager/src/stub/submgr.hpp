#ifndef UCMM_VPKGFUNCTIONMANAGER_SUBMGR_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_SUBMGR_STUB_HPP

#include "componentParameterRef.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using UcmSubList = Vector<String>;

class SubMgr
{
public:
    explicit SubMgr(ComponentParameterRef& paraRef)
        : m_paraRef(paraRef)
    {
        m_stateMap["UCM_A"] = ARATypes::PackageManagerStatusType::kIdle;
    }

    virtual ~SubMgr() = default;

    virtual void regSub(const String& id)
    {
        if (std::find(m_subList.begin(), m_subList.end(), id) == m_subList.end()) {
            m_subList.push_back(id);
        }
        m_stateMap[id] = ARATypes::PackageManagerStatusType::kIdle;
    }

    virtual void setState(String const& id, ARATypes::PackageManagerStatusType st)
    {
        m_stateMap[id] = st;
    }

    virtual ARATypes::PackageManagerStatusType getState(String const& id) const
    {
        auto it = m_stateMap.find(id);
        if (it != m_stateMap.end()) {
            return it->second;
        }
        return ARATypes::PackageManagerStatusType::kIdle;
    }

    virtual UcmSubList getSubList()
    {
        return m_subList;
    }

    void clearSwpsInfo() {}
    void clearSwClustersInfo() {}
    void clearSubList() { m_subList.clear(); }

private:
    ComponentParameterRef& m_paraRef;
    UcmSubList m_subList{"UCM_A"};
    Map<String, ARATypes::PackageManagerStatusType> m_stateMap{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
