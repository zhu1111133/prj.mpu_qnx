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
/// @file      ProcessDataBaseClient.hpp
/// @brief     Header of ProcessDataBaseClient implementation
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================

#ifndef _PROCESS_DATA_BASE_CLIENT_HPP_INCLUDED
#define _PROCESS_DATA_BASE_CLIENT_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "exm/psc/IProcessDataBaseClient.hpp"

namespace exm
{
namespace psc
{
/// @traceid{SWS_EM_EXT_100151}@tracestatus{draft}
/// @brief Implementation of the ProcessDataBaseClient interface.
class ProcessDataBaseClient : public IProcessDataBaseClient
{
public:
    /// @traceid{SWS_EM_EXT_100152}@tracestatus{draft}
    /// @brief Constructor that creates the ProcessDataBaseClient.
    /// @details PHM shall create an instance of this class to collect the ProcessDataBase via the provided API.
    ProcessDataBaseClient() noexcept;

    /// @brief Copy constructor that creates the ProcessDataBaseClient.
    ProcessDataBaseClient(ProcessDataBaseClient const&) noexcept = delete;

    /// @brief Move constructor that creates the ProcessDataBaseClient.
    ProcessDataBaseClient(ProcessDataBaseClient&&) noexcept = delete;

    /// @traceid{SWS_EM_EXT_100154}@tracestatus{draft}
    /// @brief To prevent problems with resource allocations during copy operation, this class is non-copyable.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessDataBaseClient& operator=(const ProcessDataBaseClient& other) = delete;

    /// @traceid{SWS_EM_EXT_100155}@tracestatus{draft}
    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessDataBaseClient& operator=(ProcessDataBaseClient&& other) = delete;

    /// @traceid{SWS_EM_EXT_100153}@tracestatus{draft}
    /// @brief Destructor.
    ~ProcessDataBaseClient() noexcept override;

    /// @traceid{SWS_EM_EXT_100156}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessDataBase.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() noexcept override;

    /// @traceid{SWS_EM_EXT_100157}@tracestatus{draft}
    /// @brief For the given vector of FunctionGroupState names, the respective FunctionGroupState IDs (assigned by EXM) are collected and returned
    /// @param[in] f_listFgStateNames list of FunctionGroupState names as AUTOSAR Path
    /// @returns FunctionGroupState IDs in the same order as the given names in @a f_listFgStateNames. -1 if INVALID
    ara::core::Vector<int16_t> GetFunctionGroupStateIdsByNames(ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept override;

    /// @traceid{SWS_EM_EXT_100158}@tracestatus{draft}
    /// @brief For the given vector of Modelled Process names, the respective Modelled Process IDs (assigned by EXM) are collected and returned
    /// @param[in] f_listProcessNames list of Modelled Process names as AUTOSAR Path
    /// @returns Modelled Process IDs in the same order as the given names in @a f_listProcessNames. -1 if INVALID
    ara::core::Vector<int16_t> GetProcessIdsByNames(ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept override;

    /// @traceid{SWS_EM_EXT_100159}@tracestatus{draft}
    /// @brief Retrieves the ID assigned by EXM to the given Modelled Process
    /// @param[in] f_processPath  Absolute AUTOSAR Path from the Modelled Process
    /// @returns ID assigned by EXM to the given Modelled Process. -1 if INVALID
    int16_t GetIdByProcess(const ara::core::String& f_processPath) noexcept override;

private:
    /// @brief Stores the mappings between ProcessId and the Process name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the Modelled Process name.
    ara::core::Map<ara::core::String, int16_t> m_ProcessToIdMappings;

    /// @brief Stores the mappings between FunctionGroupStateId and the FunctionGroupState name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the FunctionGroupState name.
    ara::core::Map<ara::core::String, int16_t> m_FunctionGroupStateToIdMappings;
};

} // namespace psc
} // namespace exm

#endif
