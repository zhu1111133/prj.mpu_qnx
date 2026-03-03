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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/vehiclepackage.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef VEHICLEPACKAGE_HPP
#define VEHICLEPACKAGE_HPP

#include "componentParameterRef.hpp"
#include "manifestparser.hpp"
#include "pkgmgr.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using ManifestPath = String;

enum class VPkgFormat : std::uint8_t
{
    Unknown = 0,
    Zip = 1,
    Tar = 2,
};

/// \brief Class which is responsible for Vehicle Package unpacking and setting it up in memory.
class VPkg
{
public:
    using Ptr = std::unique_ptr<VPkg>;

    /// \brief All possible states of VPkg after initialization
    enum class Status : std::uint8_t
    {
        NotInitialized,
        Interrupted,
        NoOngoingCampaign,
        FailedWithCompleteFile,
        SucceededWithCompleteFile,
        FailedWithIncompleteFile,
        SucceededWithIncompleteFile,
    };

    /// \brief The only constructor to build the class
    ///
    /// Creates the vehicle package manifest class from the persisted data.
    /// Provided data is assumed to be correct always. It means that if UCMM starts without persisted data
    /// for example for the first time, the data which will be provided to this constructor does not matter much,
    /// because during creation of this class the vpkg... file is checked and if it does not match the input,
    /// the input is invalidated and it starts from scratch. Note that constructor does not perform any actions,
    /// they should be triggered manually either by calling ReopenVehiclePackage() or OpenVehiclePackage().
    VPkg(ComponentParameterRef& paraRef,
         PkgMgr::Ptr& pkgMgr,
         StepMgr& stepMgr,
         SubMgr& subMgr,
         const ARATypes::TransferIdType& transferId,
         UInt64 expectedBytes,
         UInt64 receivedBytes,
         UInt64 expectedBlock);

    virtual ~VPkg() = default;

    VPkg() = delete;
    VPkg(const VPkg&) = delete;
    VPkg(VPkg&&) = delete;
    VPkg& operator=(const VPkg&) = delete;
    VPkg& operator=(VPkg&&) = delete;

    virtual Status getResultOfRecovery() const
    {
        return m_resultOfRecovery;
    }

    /// \brief Performs all checks, extraction and authentication of the manifest
    virtual void reopenVehiclePackage();
    /// \brief Performs standard checks after the file is received for the first time
    /// \return error code of the operation
    virtual Bool openVehiclePackage();

    virtual void setTransferId(const ARATypes::TransferIdType& transferId) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    {
        m_transferId = transferId;
    }

    virtual void setExpectedBytes(std::uint64_t expectedBytes)
    {
        m_expectedBytes = expectedBytes;
    }

    virtual void setReceivedBytes(std::uint64_t receivedBytes)
    {
        m_receivedBytes = receivedBytes;
    }

    virtual void setExpectedBlock(std::uint64_t expectedBlock)
    {
        m_expectedBlock = expectedBlock;
    }

    virtual void setFileDescriptor(Int32 fileDescriptor)
    {
        m_fileDescriptor = fileDescriptor;
    }

private:
    /// \brief Helper which extracts contents of vehiclepkg.tar
    /// \return true if succeeded, false otherwise
    virtual Bool extract(VPkgFormat format);
    Bool extractTar() const;
    Bool extractZip() const;
    /// \brief Helper which checks authentication of contents of vehiclepkg.tar
    /// \return true if succeeded, false otherwise
    virtual Bool checkAuthentication();
    /// \brief Deploys the campaign structure data into memory
    /// \return true if succeeds, false otherwise
    virtual Bool parseAndLoad();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "VehiclePkg"; }

private:
    ComponentParameterRef& m_paraRef;
    mnf_parser::ManifestParser m_manifestParser;

    ARATypes::TransferIdType m_transferId{};
    std::uint64_t m_expectedBytes{};
    std::uint64_t m_receivedBytes{};
    std::uint64_t m_expectedBlock{};
    Int32 m_fileDescriptor{};

    Status m_resultOfRecovery;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
