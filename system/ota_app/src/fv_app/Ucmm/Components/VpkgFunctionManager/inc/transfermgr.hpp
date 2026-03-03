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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/transfermgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef TRANSFERMGR_HPP
#define TRANSFERMGR_HPP

#include <cmath>
#include <algorithm>
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "aratypes.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2528, 4400 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4400 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

//#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/ // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using Percent = std::uint8_t;
using RsvProcList = Vector<ARATypes::TransferIdType>;
using ProcessingList = Vector<ARATypes::TransferIdType>;
using PercentList = Vector<Percent>;

/// \brief Internal transfer reservation manager of UCM Master
class RsvXferMgr
{
    using RsvMap = Map<SwNameType, bool>;
    using RequestedMap = Map<SwNameType, bool>;

public:
    /// Default constructor.
    RsvXferMgr() = default;
    /// Default destructor.
    virtual ~RsvXferMgr() = default;

    /// Copy constructor.
    RsvXferMgr(const RsvXferMgr&) = delete;
    /// Move constructor.
    RsvXferMgr(RsvXferMgr&&) = delete;
    /// Copy assignment.
    RsvXferMgr& operator=(const RsvXferMgr&) = delete;
    /// Move assignment.
    RsvXferMgr& operator=(RsvXferMgr&&) = delete;

    /// \brief Reserves for the transfer of the SwPackage
    ///
    /// \param[in] name the name of the Package
    void registerRsv(const SwNameType& name);

    /// \brief Deletes the reservation for the transfer of the SwPackage
    ///
    /// \param[in] name the name of the Package
    void unregisterRsv(const SwNameType& name);

    /// \brief Checks if the SwPackage is reserved for the transfer
    ///
    /// \param[in] name the name of the Package
    /// \return true if the SwPackage is reserved for the transfer, false if not
    bool isRsvd(const SwNameType& name) const;

    /// \brief Checks if the transfer is started in the current sequence
    ///
    /// \return true if pkg transfer is started, false if not
    bool isStartedTransfer() const;

    /// \brief Returns the name of the next SwPackage in the transfer queue
    ///
    /// \return the name of the next SwPackage in the transfer queue
    SwNameType getNextSwName();

    Vector<SwNameType> allRsvdSwNames();
    void registerRequested(const SwNameType& name);
    void unregisterRequested(const SwNameType& name);
    bool isRequested(const SwNameType& name) const;

private:
    RsvMap m_rsvMap{};              /// Map of Packages reserved for transfer
    RequestedMap m_requestedMap{};  /// Map of requesting Packages
    bool m_startedTransfer{false};  /// Flag indicating whether transfer is started
};

/// \brief Internal transfer status manager of UCM Master
class XferStsMgr
{
    using XferringMap = Map<ARATypes::TransferIdType, bool>;
    using XferredMap = Map<ARATypes::TransferIdType, bool>;

public:
    /// Default constructor.
    XferStsMgr() = default;
    /// Default destructor.
    virtual ~XferStsMgr() = default;

    /// Copy constructor.
    XferStsMgr(const XferStsMgr&) = delete;
    /// Move constructor.
    XferStsMgr(XferStsMgr&&) = delete;
    /// Copy assignment.
    XferStsMgr& operator=(const XferStsMgr&) = delete;
    /// Move assignment.
    XferStsMgr& operator=(XferStsMgr&&) = delete;

    /// \brief Checks if the SwPackage of the tid is being transferred
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return true if the SwPackage is being transferred, false if not
    bool isXferring(const ARATypes::TransferIdType& tid) const;

    /// \brief Checks if the SwPackage of the tid is transferred
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return true if the SwPackage is transferred, false if not
    bool isXferred(const ARATypes::TransferIdType& tid) const;

    /// \brief Changes the transfer status of the SwPackage to started
    ///
    /// \param[in] tid the transfer id of the Package
    void xferStarted(const ARATypes::TransferIdType& tid);

    /// \brief Changes the transfer status of the SwPackage to completed
    ///
    /// \param[in] tid the transfer id of the Package
    void xferCompleted(const ARATypes::TransferIdType& tid);

private:
    XferringMap m_xferringMap{};  /// Map of transferring Packages
    XferredMap m_xferredMap{};    /// Map of transferred Packages
};

/// \brief Internal processing status manager of UCM Master
class ProcessStsMgr
{
    using ProcessingMap = Map<ARATypes::TransferIdType, Percent>;  /// Use Map<ARATypes::TransferIdType, Percent>
    using ProcessedMap = Map<ARATypes::TransferIdType, bool>;      /// Use Map<ARATypes::TransferIdType, bool>
    using RsvProcMap = Map<ARATypes::TransferIdType, bool>;        /// Use Map<ARATypes::TransferIdType, bool>
public:
    /// Default constructor.
    ProcessStsMgr() = default;
    /// Default destructor.
    virtual ~ProcessStsMgr() = default;

    /// Copy constructor.
    ProcessStsMgr(const ProcessStsMgr&) = delete;
    /// Move constructor.
    ProcessStsMgr(ProcessStsMgr&&) = delete;
    /// Copy assignment.
    ProcessStsMgr& operator=(const ProcessStsMgr&) = delete;
    /// Move assignment.
    ProcessStsMgr& operator=(ProcessStsMgr&&) = delete;

    /// \brief Checks if the processing is started in the current sequence
    ///
    /// \return true if pkg processing is started, false if not
    bool isStartedProcess() const;

    /// \brief Checks if the SwPackage of the tid is being processed
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return true if the SwPackage is being processed, false if not
    bool isProcessing(const ARATypes::TransferIdType& tid) const;

    /// \brief Checks if the SwPackage of the tid is processed
    ///
    /// \param[in] tid the transfer id of the Package
    /// \return true if the SwPackage is processed, false if not
    bool isProcessed(const ARATypes::TransferIdType& tid) const;

    /// \brief Reserves the SwPackage for the processing
    ///
    /// \param[in] tid the transfer id of the Package
    void processReserve(const ARATypes::TransferIdType& tid);

    /// \brief Changes the processing status of the SwPackage to started
    ///
    /// \param[in] tid the transfer id of the Package
    void processStarted(const ARATypes::TransferIdType& tid);

    /// \brief Changes the processing status of the SwPackage to completed
    ///
    /// \param[in] tid the transfer id of the Package
    void processCompleted(const ARATypes::TransferIdType& tid);

    /// \brief Returns the list of SwPackages which are reserved for the processing
    ///
    /// \return the list of SwPackages which are reserved for the processing
    RsvProcList getRsvProcList();

    /// \brief Returns the list of SwPackages which processing status is started
    ///
    /// \return the list of SwPackages which processing status is started
    ProcessingList getProcessingList();

    /// \brief Returns the list of processing percentages for the SwPackages whose status is started
    ///
    /// \return the list of processing percentages for SwPackages whose status is started
    PercentList getPercentList();

    /// \brief Returns the number of SwPackages which are processed
    ///
    /// \return the number of SwPackages which are processed
    std::size_t getProcessedNum() const;

    /// \brief Sets the percentage of processing progress of the SwPackage
    ///
    /// \param[in] tid the transfer id of the Package
    /// \param[in] progress the processing percentage of the Package
    void setProgress(const ARATypes::TransferIdType& tid, Percent progress);

    /// \brief Getter for m_processingMap
    ///
    /// \return member variable m_processingMap
    ProcessingMap getProcessingMap() const
    {
        return m_processingMap;
    }

private:
    RsvProcMap m_rsvProcMap{};        /// Map of Packages reserved for processing
    ProcessingMap m_processingMap{};  /// Map of processing Packages
    ProcessedMap m_processedMap{};    /// Map of processed Packages
    bool m_startedProcess{false};     /// Flag indicating whether processing is started
};

/// \brief Internal transfer and processing manager of UCM Master
/* RULECHECKER_comment(1,1, check_multiple_non_interface_bases, "initial architectural decision", true_no_defect); */
class TransferMgr
    : public RsvXferMgr,
      public XferStsMgr,
      public ProcessStsMgr
{
    using ProcessingMap = Map<ARATypes::TransferIdType, bool>;

public:
    /// Parameterized constructor.
    TransferMgr(ComponentParameterRef& paraRef, std::size_t totalnum, Double totalbytes)
        : RsvXferMgr{}
        , XferStsMgr{}
        , ProcessStsMgr{}
        , m_paraRef{paraRef}
        , m_processProgress{}
        , m_totalNum{totalnum}
        , m_totalBytes{totalbytes} {};
    /// Default destructor.
    ~TransferMgr() override = default;

    /// Default constructor.
    TransferMgr() = delete;
    /// Copy constructor.
    TransferMgr(const TransferMgr&) = delete;
    /// Move constructor.
    TransferMgr(TransferMgr&&) = delete;
    /// Copy assignment.
    TransferMgr& operator=(const TransferMgr&) = delete;
    /// Move assignment.
    TransferMgr& operator=(TransferMgr&&) = delete;

    /// \brief Records the total bytes of the transferred packages
    ///
    /// \param[in] bytes size of the transferred packages
    void xferredData(std::size_t bytes);

    /// \brief Returns the percentage of the transfer progress
    ///
    /// \return the percentage of the transfer progress
    Percent getSwTransferProgress() const;

    /// \brief Returns the percentage of the process progress
    ///
    /// \return the percentage of the process progress
    Percent getSwProcessProgress();

private:
    ComponentParameterRef& m_paraRef;
    const Double m_percent{100.0};    /// Max percentage
    ProcessingMap m_processProgress;  /// Map of progress for processing Packages
    std::size_t m_totalNum;           /// The total number of Packages
    Double m_totalBytes;              /// The total bytes of Packages
    Double m_xferrdBytes{};           /// The bytes of transferred Packages
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
