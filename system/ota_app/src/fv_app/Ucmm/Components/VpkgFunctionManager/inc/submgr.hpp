/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/submgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef SUBMGR_HPP
#define SUBMGR_HPP

#include <algorithm>
#include <fstream>
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "stepinfo.hpp"
#include "aratypes.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2528, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// #include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/ // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using UcmSubList = Vector<String>;
using UcmSwpInfoList = Vector<ARATypes::SwPackageInfoType>;
using UcmSwClusterList = Vector<ARATypes::SwDescType>;
using SubMap = Map<String, ARATypes::PackageManagerStatusType>;

///
/// \brief Manager for UCM subs
///
class SubMgr
{
public:
    /// constructor
    explicit SubMgr(ComponentParameterRef& paraRef)
        : m_paraRef{paraRef}
    {
    }
    /// Default destructor
    virtual ~SubMgr() = default;

    /// Copy constructor.
    SubMgr(const SubMgr&) = delete;
    /// Move constructor.
    SubMgr(SubMgr&&) = delete;
    /// Copy assignment.
    SubMgr& operator=(const SubMgr&) = delete;
    /// Move assignment.
    SubMgr& operator=(SubMgr&&) = delete;

    /// Adds a new sub to the map
    void regSub(String const& name);
    /// Sets the state for a certain UCM sub
    virtual void setState(String const& name, ARATypes::PackageManagerStatusType state);
    /// Gets the state for a certain UCM sub
    virtual ARATypes::PackageManagerStatusType getState(String const& name);
    /// Deletes one UCM sub from map
    void unregSub(String const& name);
    /// Retrieves a list with UCM Subs by id
    virtual UcmSubList getSubList();
    ///
    /// \brief List with sw packages from one UCM sub is appended to the general list
    ///
    /// \param swpsInfo list from one UCM sub
    ///
    void storeSwpsInfo(ARATypes::SwPackageInfoVectorType& swpsInfo);
    ///
    /// \brief Get the Swps Info General List object
    ///
    /// \return UcmSwpInfoList&
    ///
    UcmSwpInfoList& getSwpsInfoList() &;
    ///
    /// \brief Clear the general list of packages
    ///
    ///
    void clearSwpsInfo();

    ///
    /// \brief List with sw clusters from one UCM sub is appended to the general list
    ///
    /// \param swClusters list from one UCM sub
    ///
    void storeSwClustersInfo(ARATypes::SwDescVectorType& swClusters);
    ///
    /// \brief Get the SwClusters Info General List object
    ///
    /// \return UcmSwClusterList&
    ///
    UcmSwClusterList& getSwClusterInfoList() &;
    ///
    /// \brief Clear the general list of clusters
    ///
    ///
    void clearSwClustersInfo();

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "SubMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    SubMap m_campaignSubList{};           /// map with UCM Subs and its status
    UcmSwpInfoList m_swpsInfoList{};      /// General list of sw packages
    UcmSwClusterList m_swClustersList{};  /// General list of sw clusters
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
