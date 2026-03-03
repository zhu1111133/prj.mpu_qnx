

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/pkgmgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PKGMGR_HPP
#define PKGMGR_HPP

#include <sstream>
#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "aratypes.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 3143, 3726, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

//#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/  // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class Swp;
using StrongRevisionLabelString = String;
using SwpVer = StrongRevisionLabelString;
using SwpSize = Double;
using SwpMap = Map<SwNameType, Swp>;
using ImgMap = Map<SwNameType, SwNameType>;
using TidMap = Map<ARATypes::TransferIdType, SwNameType>;

/// PkgType enum type of std::uint16_t
enum class PkgType : std::uint16_t
{
    kNotExist = 0U,  /// kNotExist PkgType value 0
    kVp = 1U,        /// kVp PkgType value 1
    kSwp = 2U        /// kSwp PkgType value 2
};

/// \brief Details of a Software Package.
class Swp final
{
public:
    /// Default constructor.
    Swp()
        : m_ucmId{}
        , m_version{}
        , m_size{}
        , m_transferId{}
    {
    }

    /// Parameterized constructor.
    explicit Swp(const String& ucmid, const SwpVer& version, SwpSize size)
        : m_ucmId(ucmid)
        , m_version(version)
        , m_size{size}
        , m_transferId{}
    {
    }
    /// Copy constructor.
    Swp(const Swp& obj) = default;
    /// Move constructor.
    Swp(Swp&& obj) = default;
    /// Copy assignment.
    Swp& operator=(const Swp& obj) = default;
    /// Move assignment.
    Swp& operator=(Swp&& obj) & = default;
    // {
    //     if (this == &obj) {
    //         return *this;
    //     }
    //     m_ucmId = obj.m_ucmId;
    //     m_version = obj.m_version;
    //     m_size = obj.m_size;
    //     m_transferId = obj.m_transferId;
    //     return *this;
    // }
    /// Default destructor.
    ~Swp() = default;

    /// \brief Returns the ID of the associated UCM Subordinate.
    ///
    /// \return ID of the UCM Subordinate.
    String getUcmId() const
    {
        return m_ucmId;
    }

    /// \brief Returns the size of a Software Package.
    ///
    /// \return Size of the Software Package.
    /// \note the size is Double
    SwpSize getSize() const
    {
        return m_size;
    }

    /// \brief Returns the version of a Software Package.
    ///
    /// \return Version of the Software Package.
    SwpVer getVersion() const
    {
        return m_version;
    }

    /// \brief Returns the Transfer ID of a Software Package.
    ///
    /// \return Transfer ID of the Software Package.
    ARATypes::TransferIdType getTransferId() const
    {
        return m_transferId;
    }

    /// \brief Sets the Transfer ID of a Software Package.
    ///
    /// \param[in] tid expected transfer id of the software package
    void setTransferId(const ARATypes::TransferIdType& tid)
    {
        m_transferId = tid;
    }

    bool hasValidTransferId() const
    {
        for (auto& it : m_transferId) {
            if (it != 0) {
                return true;
            }
        }
        return false;
    }

private:
    String m_ucmId;                         /// IDs of the UCM subordinates
    SwpVer m_version;                       /// Version of the Software Package
    SwpSize m_size;                         /// Size of the Software Package
    ARATypes::TransferIdType m_transferId;  /// Transfer ID of the Software package
};

class PkgMgr final
{
public:
    using Ptr = std::shared_ptr<PkgMgr>;
    using Lock = std::lock_guard<Mutex>;

    explicit PkgMgr(ComponentParameterRef& paraRef);
    /// Default constructor.
    PkgMgr() = delete;
    /// Copy constructor.
    PkgMgr(const PkgMgr&) = delete;
    /// Move constructor.
    PkgMgr(PkgMgr&&) = delete;
    /// Copy assignment.
    PkgMgr& operator=(const PkgMgr&) = delete;
    /// Move assignment.
    PkgMgr& operator=(PkgMgr&&) = delete;
    //  destructor.
    ~PkgMgr() = default;

    /// \brief Associates a transfer ID to the Vehicle Packge.
    ///
    /// \return Transfer ID of the Vehicle Package.
    ARATypes::TransferIdType regVp();

    /// \brief Removes the Software/ Vehicle Package with the specified Transfer ID
    ///
    /// \param[in] tid the transfer ID of the software package
    /// \note Before the call of this method, it is necessary to verify that the target exists with getPkgType()
    void unregVp(const ARATypes::TransferIdType& tid);

    /// \brief Cleans up after the campaign is finished
    ///
    /// \note Clears the Vehicle- and SWP maps
    void cleanup();

    /// \brief Creates a new Swp object and inserts it in the Software Package map
    ///
    /// \param[in] name the name of the Software Package
    /// \param[in] ucmid the ID of the UCM Subordinate
    /// \param[in] version the version of the Software Package
    /// \param[in] size the size of the Software Package
    /// \return true in case of success
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with getPkgType()
    bool regSwp(const SwNameType& name, const String& ucmid, const SwpVer& version, SwpSize size);

    /// \brief Returns the Swp Description List
    ///
    /// \return List of Swp Descriptions, SwDescVectorType
    //SwPackageDescVectorType GetSwDescList(void) const;

    /// \brief Removes the Software/ Vehicle Package with the specified Transfer ID
    ///
    /// \param[in] tid the transfer ID of the Package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with getPkgType()
    void unregSwp(const ARATypes::TransferIdType& tid);

    /// \brief Sets the Transfer ID of the Software/ Vehicle Package
    ///
    /// \param[in] name the name of the Package
    /// \param[in] tid the expected transfer id
    /// \return true in case of success
    bool setTransferId(const SwNameType& name, const ARATypes::TransferIdType& tid);

    /// \brief Returns the id of the associated UCM Subordinate
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return id of the associated UCM Subordinate with the Package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with getPkgType()
    String getUcmId(const ARATypes::TransferIdType& tid);

    /// \brief Returns the id of the associated UCM Subordinate
    ///
    /// \param[in] name the name of the Package
    /// \return id of the associated UCM Subordinate with the Package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with isExistSwp()
    String getUcmId(const SwNameType& name);

    /// \brief Returns the version of the Software/ Vehicle Package
    ///
    /// \param[in] name the name of the Package
    /// \return version of the associated package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with isExistSwp()
    SwpVer getVer(const SwNameType& name);

    /// \brief Returns the size of the Software/ Vehicle Package
    ///
    /// \param[in] name the name of the Package
    /// \return size of the associated package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with isExistSwp()
    SwpSize getSize(const SwNameType& name);

    /// \brief Returns the transfer id of the Software/ Vehicle Package
    ///
    /// \param[in] name the name of the Package
    /// \return transfer id of the associated package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with isExistSwp()
    ARATypes::TransferIdType getTransferId(const SwNameType& name);

    /// \brief Returns the transfer id of the Software/ Vehicle Package
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return the name of the associated package
    ///
    /// \note Before the call of this method, it is necessary to verify that the target exists with getPkgType()
    SwNameType getSwName(const ARATypes::TransferIdType& tid);

    /// \brief Returns the type of the Package
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return the type of the Package
    PkgType getPkgType(const ARATypes::TransferIdType& tid);

    /// \brief Checks if the Software/ Vehicle Package exists
    ///
    /// \param[in] name the name of the Package
    /// \return true if the Package exists, false if not
    bool isExistSwp(const SwNameType& name) const;

    /// \note Before the call of this method, it is necessary to verify that the target exists with isExistSwp()
    bool hasValidTransferId(const SwNameType& name);

private:
    /// \brief Checks if the Software/ Vehicle Package exists
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return true if the Package exists, false if not
    bool isExistPkg(const ARATypes::TransferIdType& tid) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "PkgMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    const SwNameType m_vpName{"##****VehiclePackage****##"};  /// Default name of a Vehicle Package
    SwpMap m_swpMap{};                                        /// Map of Packages
    TidMap m_swpTidMap{};                                     /// Map of the Transfer ID of the Packages
    //SwPackageDescVectorType m_swpDescList{};                  /// List of SWP Descriptions
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //PKGMGR_HPP
