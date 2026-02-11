

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/pkgmgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "pkgmgr.hpp"
#include "fileUtility.hpp"
#include "uuidv4.hpp"
#include "ucmmpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
PkgMgr::PkgMgr(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
{
}
ARATypes::TransferIdType PkgMgr::regVp()
{
    ARATypes::TransferIdType tid{};
    if (m_swpMap.emplace(m_vpName, Swp()).second) {
        swupdate::utl::UUIDv4 uuid;
        tid = std::move(uuid.getId());
        // set tid to swp
        m_swpMap[m_vpName].setTransferId(tid);
    }
    else {
        tid = m_swpMap[m_vpName].getTransferId();
    }
    std::ignore = m_swpTidMap.emplace(tid, m_vpName);
    return tid;
}
/* Before the call of this method, it is necessary to verify that the target exists with getPkgType() */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void PkgMgr::unregVp(const ARATypes::TransferIdType& tid)
{
    unregSwp(tid);
}

void PkgMgr::cleanup()
{
    swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
    m_swpTidMap.clear();
    m_swpMap.clear();
}

/* RULECHECKER_comment(1,1, check_max_parameters, "initial architectural decision", true_no_defect); */
bool PkgMgr::regSwp(const SwNameType& name, const String& ucmid, const SwpVer& version, SwpSize size)
{
    m_swpMap[name] = Swp(ucmid, version, size);

    // SwDescType desc;
    // desc.Name = name;
    // desc.Version = version;
    // desc.Size = static_cast<std::uint64_t>(size) + 1UL;
    // desc.TypeApproval = "India";
    // desc.License = "VRTE1";
    // desc.ReleaseNotes = "Draft1";
    // SwPackageDescType wrapper;
    // wrapper.SwDesc = desc;
    // wrapper.PackageAction = ActionType::kInstall;
    // wrapper.Duration = 0U;
    // m_swpDescList.push_back(wrapper);
    return true;
}

// SwPackageDescVectorType PkgMgr::GetSwDescList() const
// {
//     return m_swpDescList;
// }

/* Before the call of this method, it is necessary to verify that the target exists with getPkgType() */
void PkgMgr::unregSwp(const ARATypes::TransferIdType& tid)
{
    if (m_swpTidMap.count(tid) != 0U) {
        const auto name = getSwName(tid);
        std::ignore = m_swpTidMap.erase(tid);
        std::ignore = m_swpMap.erase(name);
    }
}
bool PkgMgr::setTransferId(const SwNameType& name, const ARATypes::TransferIdType& tid)
{
    bool ret{false};
    if (isExistSwp(name)) {
        m_swpMap[name].setTransferId(tid);
        std::ignore = m_swpTidMap.emplace(tid, name);
        ret = true;
    }
    return ret;
}
/* Before the call of this method, it is necessary to verify that the target exists with getPkgType() */
String PkgMgr::getUcmId(const ARATypes::TransferIdType& tid)
{
    return getUcmId(getSwName(tid));
}
/* Before the call of this method, it is necessary to verify that the target exists with isExistSwp() */
String PkgMgr::getUcmId(const SwNameType& name)
{
    return m_swpMap[name].getUcmId();
}
/* Before the call of this method, it is necessary to verify that the target exists with isExistSwp() */
SwpVer PkgMgr::getVer(const SwNameType& name)
{
    return m_swpMap[name].getVersion();
}
/* Before the call of this method, it is necessary to verify that the target exists with isExistSwp() */
SwpSize PkgMgr::getSize(const SwNameType& name)
{
    return m_swpMap[name].getSize();
}
/* Before the call of this method, it is necessary to verify that the target exists with isExistSwp() */
ARATypes::TransferIdType PkgMgr::getTransferId(const SwNameType& name)
{
    return m_swpMap[name].getTransferId();
}
/* Before the call of this method, it is necessary to verify that the target exists with getPkgType() */
SwNameType PkgMgr::getSwName(const ARATypes::TransferIdType& tid)
{
    return m_swpTidMap[tid];
}

PkgType PkgMgr::getPkgType(const ARATypes::TransferIdType& tid)
{
    if (isExistPkg(tid)) {
        if (getSwName(tid) == m_vpName) {
            return PkgType::kVp;
        }
        else {
            return PkgType::kSwp;
        }
    }
    return PkgType::kNotExist;
}
bool PkgMgr::isExistSwp(const SwNameType& name) const
{
    return (m_swpMap.count(name) != 0UL);
}
bool PkgMgr::isExistPkg(const ARATypes::TransferIdType& tid) const
{
    return (m_swpTidMap.count(tid) != 0UL);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
bool PkgMgr::hasValidTransferId(const SwNameType& name)
{
    return m_swpMap[name].hasValidTransferId();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
