#ifndef UCMM_VPKGFUNCTIONMANAGER_PKGMGR_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_PKGMGR_STUB_HPP

#include "componentParameterRef.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

enum class PkgType : UInt8
{
    kNotExist = 0U,
    kSwp,
    kVp,
};

class PkgMgr
{
public:
    using Ptr = std::shared_ptr<PkgMgr>;

    explicit PkgMgr(ComponentParameterRef& paraRef)
        : m_paraRef(paraRef)
    {
        ARATypes::TransferIdType tid{};
        tid[0] = 'S';
        tid[1] = 'W';
        tid[2] = 'P';
        m_swToTid["SWP_A"] = tid;
        m_tidToSw[tid] = "SWP_A";
        m_tidToUcm[tid] = "UCM_A";
        m_swToUcm["SWP_A"] = "UCM_A";
    }

    void cleanup()
    {
    }

    ARATypes::TransferIdType regVp()
    {
        ARATypes::TransferIdType tid{};
        tid[0] = 'V';
        tid[1] = 'P';
        m_tidToSw[tid] = "VPKG";
        m_tidToUcm[tid] = "UCM_A";
        return tid;
    }

    bool regSwp(const SwNameType& sw, const UCMIdentifierType& ucm, const String&, Double)
    {
        ARATypes::TransferIdType tid{};
        tid[0] = static_cast<UInt8>('A' + static_cast<UInt8>(m_swToTid.size()));
        m_swToTid[sw] = tid;
        m_tidToSw[tid] = sw;
        m_swToUcm[sw] = ucm;
        m_tidToUcm[tid] = ucm;
        return true;
    }

    Double getSize(const SwNameType&) const { return 1024.0; }
    String getVer(const SwNameType&) const { return "1.0"; }

    UCMIdentifierType getUcmId(const SwNameType& sw) const
    {
        auto it = m_swToUcm.find(sw);
        return it == m_swToUcm.end() ? "UCM_A" : it->second;
    }

    UCMIdentifierType getUcmId(const ARATypes::TransferIdType& tid) const
    {
        auto it = m_tidToUcm.find(tid);
        return it == m_tidToUcm.end() ? "UCM_A" : it->second;
    }

    SwNameType getSwName(const ARATypes::TransferIdType& tid) const
    {
        auto it = m_tidToSw.find(tid);
        return it == m_tidToSw.end() ? "" : it->second;
    }

    ARATypes::TransferIdType getTransferId(const SwNameType& sw) const
    {
        auto it = m_swToTid.find(sw);
        if (it != m_swToTid.end()) {
            return it->second;
        }
        ARATypes::TransferIdType tid{};
        return tid;
    }

    bool setTransferId(const SwNameType& sw, const ARATypes::TransferIdType& tid)
    {
        m_swToTid[sw] = tid;
        m_tidToSw[tid] = sw;
        if (m_swToUcm.count(sw) == 0U) {
            m_swToUcm[sw] = "UCM_A";
        }
        m_tidToUcm[tid] = m_swToUcm[sw];
        return true;
    }

    bool hasValidTransferId(const SwNameType& sw) const
    {
        return m_swToTid.count(sw) != 0U;
    }

    bool isExistSwp(const SwNameType& sw) const
    {
        return m_swToTid.count(sw) != 0U;
    }

    PkgType getPkgType(const ARATypes::TransferIdType& tid) const
    {
        if (m_tidToSw.count(tid) == 0U) {
            return PkgType::kNotExist;
        }
        const auto& sw = m_tidToSw.at(tid);
        return (sw == "VPKG") ? PkgType::kVp : PkgType::kSwp;
    }

    void unregSwp(const ARATypes::TransferIdType& tid)
    {
        auto it = m_tidToSw.find(tid);
        if (it != m_tidToSw.end()) {
            auto sw = it->second;
            m_swToTid.erase(sw);
            m_swToUcm.erase(sw);
            m_tidToSw.erase(it);
            m_tidToUcm.erase(tid);
        }
    }

private:
    ComponentParameterRef& m_paraRef;
    Map<SwNameType, ARATypes::TransferIdType> m_swToTid{};
    Map<ARATypes::TransferIdType, SwNameType> m_tidToSw{};
    Map<SwNameType, UCMIdentifierType> m_swToUcm{};
    Map<ARATypes::TransferIdType, UCMIdentifierType> m_tidToUcm{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
