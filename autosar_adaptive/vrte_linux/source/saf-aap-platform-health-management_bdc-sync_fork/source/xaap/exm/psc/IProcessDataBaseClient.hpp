//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IProcessDataBaseClient.hpp
/// @brief     EXM-PHM API interface IProcessDataBaseClient
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

// WARNING: This dummy header is to be removed from this repository after EXM package for these headers are available.

#ifndef _IPROCESS_DATA_BASE_CLIENT_HPP_INCLUDED
#define _IPROCESS_DATA_BASE_CLIENT_HPP_INCLUDED

#include <map>
#include <vector>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

namespace xaap
{
namespace exm
{
namespace psc
{

//- @interface IProcessDataBaseClient
///
/// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100151}@tracestatus{draft}
/// @brief Definition of a "process data base client" interface.
///
///  The "process data base client" interface provides the APIs used by the Platform Health Management (PHM)
///  in order to gather information about the project configuration and assigned IDs by Execution Manamgenet (EXM)
///
///  The content of the database is:
///     - Mappings between: FunctionGroupState and assigned ID
///     - Mappings between: Modelled Proccess and assigned ID
///
///  where the IDs are assinged by EXM and the FunctionGroupState and Modelled Processes have an absolut AUTOSAR Path
///            e.g. AR_Package_1/AR_Package_2/Process_X
///  The absolute AUTOSAR Path assures that those elements can be identified by EXM and PHM.
///
/* RULECHECKER_comment(0, 70, check_rule_of_five, "Only stub implementation", true_no_defect) */
class IProcessDataBaseClient
{
public:
    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100152}@tracestatus{draft}
    /// @brief Constructor that creates the IProcessDataBaseClient.
    /// @details PHM shall create an instance of this class to collect the ProcessDataBase via the provided API.
    IProcessDataBaseClient() noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100154}@tracestatus{draft}
    /// @brief To prevent problems with resource allocations during copy operation, this class is non-copyable.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessDataBaseClient& operator=(const IProcessDataBaseClient& other) = delete;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100155}@tracestatus{draft}
    /// @brief Move-assign another IProcessDataBaseClient to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    /* RULECHECKER_comment(0, 2, check_unused_parameter, "Only stub implementation", true_no_defect) */
    IProcessDataBaseClient& operator=(xaap::exm::psc::IProcessDataBaseClient&& other) noexcept = default;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100153}@tracestatus{draft}
    /// @brief Destructor.
    virtual ~IProcessDataBaseClient() noexcept = default;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100156}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessDataBase.
    /// @returns An instance of ara::core::Result. The instance holds an xaap::exm::psc::ProcessStateClientErrc error
    /// code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() const noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100157}@tracestatus{draft}
    /// @brief For the given vector of FunctionGroupState names, the respective FunctionGroupState IDs (assigned by EXM)
    /// are collected and returned
    /// @param[in] f_listFgStateNames list of FunctionGroupState names as AUTOSAR Path
    /// @returns FunctionGroupState IDs in the same order as the given names in @a f_listFgStateNames. -1 if INVALID
    /* RULECHECKER_comment(0, 3, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
    ara::core::Vector<int16_t> GetFunctionGroupStateIdsByNames(
        const ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100158}@tracestatus{draft}
    /// @brief For the given vector of Modelled Process names, the respective Modelled Process IDs (assigned by EXM) are
    /// collected and returned
    /// @param[in] f_listProcessNames list of Modelled Process names as AUTOSAR Path
    /// @returns Modelled Process IDs in the same order as the given names in @a f_listProcessNames. -1 if INVALID
    /* RULECHECKER_comment(0, 2, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
    ara::core::Vector<int16_t> GetProcessIdsByNames(
        const ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept;

    /// @traceid{SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100159}@tracestatus{draft}
    /// @brief Retrieves the ID assigned by EXM to the given Modelled Process
    /// @param[in] f_processPath  Absolute AUTOSAR Path from the Modelled Process
    /// @returns ID assigned by EXM to the given Modelled Process. -1 if INVALID
    /* RULECHECKER_comment(0, 2, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
    int16_t GetIdByProcess(const ara::core::String& f_processPath) noexcept;

private:
    /// @brief Stores the mappings between ProcessId and the Process name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the Modelled Process
    /// name.
    std::map<std::string, int16_t> m_ProcessToIdMappings;

    /// @brief Stores the mappings between FunctionGroupStateId and the FunctionGroupState name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the
    /// FunctionGroupState name.
    std::map<std::string, int16_t> m_FunctionGroupStateToIdMappings;
};

}  // namespace psc
}  // namespace exm
}  // namespace xaap

#endif