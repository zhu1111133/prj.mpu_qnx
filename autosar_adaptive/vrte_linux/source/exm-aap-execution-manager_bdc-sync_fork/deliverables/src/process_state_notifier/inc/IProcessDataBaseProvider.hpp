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
/// @file      IProcessDataBaseProvider.hpp
/// @brief     EXM-PHM API interface IProcessDataBaseProvider
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

#ifndef _IPROCESS_DATA_BASE_PROVIDER_HPP_INCLUDED
#define _IPROCESS_DATA_BASE_PROVIDER_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/map.h"

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"

#include "log/Log.hpp"

namespace exm
{
namespace pdbp
{

//- @interface IProcessDataBaseProvider
///
/// @brief Definition of a "process data base provider" interface.
///
///  The "process data base provider" interface provides the API used by the Execution Management (EXM)
///  in order to gather and provide information about the project configuration and assigned IDs to the Platform Heatl Management (PHM)
///
///  The content of the database is:
///     - Mappings between: FunctionGroupState and assigned ID
///     - Mappings between: Modelled Proccess and assigned ID
///
///  where the IDs are assinged by EXM and the FunctionGroupState and Modelled Processes have an absolut AUTOSAR Path
///            e.g. AR_Package_1/AR_Package_2/Process_X
///  The absolute AUTOSAR Path assures that those elements can be identified by EXM and PHM.
///
class IProcessDataBaseProvider
{
public:

    /// @brief Constructor that creates the IProcessDataBaseProvider.
    /// @details EXM shall create an instance of this class to write the process database via the provided API.
    IProcessDataBaseProvider() noexcept  = default;

    /// @brief Copy constructor that creates the IProcessDataBaseProvider.
    IProcessDataBaseProvider(IProcessDataBaseProvider const&) noexcept  = delete;

    /// @brief Move constructor that creates the IProcessDataBaseProvider.
    IProcessDataBaseProvider(IProcessDataBaseProvider&&) noexcept  = delete;

    /// @brief Copy-assign another IProcessDataBaseProvider to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessDataBaseProvider& operator=(const IProcessDataBaseProvider& other) = delete;

    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    IProcessDataBaseProvider& operator= (IProcessDataBaseProvider &&other) = delete;

    /// @brief Destructor.
    virtual ~IProcessDataBaseProvider() noexcept  = default;

    // >>>>>>>>>>>>>> Handling Database at IPC level <<<<<<<<<<<<<<<<<<

    /// @traceid{SWS_EM_EXT_100101}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for writing the ProcessDataBase.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError 
    ///          or a void-value if no error occured.
    virtual ara::core::Result<void> Init() noexcept = 0;


    /// @traceid{SWS_EM_EXT_100102}@tracestatus{draft}
    /// @traceid{SWS_EM_EXT_100103}@tracestatus{draft}
    /// @brief Stores in one call the complete Database, which shall be passed to PHM via IPC at startup and during an update session.
    /// @returns void if no error, ProcessStateClientErrc::kCommunicationError if error during writing. For any other error ProcessStateClientErrc::kGeneralError.
    virtual ara::core::Result<void> WriteProcessDataBase() noexcept = 0;

    // Note: opening, closing IPC connection, writing, erasing, re-writing data via IPC, are methods, which need to be added during the 
    //          implementation of this API. Since only at that time, the details of implementation will be clear and known.


    // >>>>>>>>>>>>>> Handling Database at dynamic memory level <<<<<<<<<<<<<<<<<<

    /// @traceid{SWS_EM_EXT_100104}@tracestatus{draft}
    /// @brief Removes the elements from previous DataBase. 
    /// @details this call may be used during an update session, since the database, probably still contains the information at machine startup,
    ///           which probably changed partially during the update session. So first step clean the data, and then write the new data.
    /// @returns void if no error, ProcessStateClientErrc::kCommunicationError if error during cleaning. For any other error ProcessStateClientErrc::kGeneralError.
    virtual ara::core::Result<void> CleanProcessDataBase() noexcept = 0;

    /// @traceid{SWS_EM_EXT_100106}@tracestatus{draft}
    /// @brief Adds a new mapping Modelled-Process with ID to the database
    /// @param[in] f_processArPath  Absolute AUTOSAR Path from the Modelled Process
    /// @param[in] f_processId Assigned Id to the Modelled processed (type int16_t)
    /// @returns false if an error occured
    virtual bool AppendProcessWithId(const ara::core::String& f_processArPath, const exm::AppInstId f_processId) noexcept = 0;

    /// @traceid{SWS_EM_EXT_100105}@tracestatus{draft}
    /// @brief Adds a new mapping FunctionGroupState with ID to the database
    /// @param[in] f_funcGroupStateArPath  Absolute AUTOSAR Path from the FunctionGroupState
    /// @param[in] f_funcGroupStateId Assigned Id to the FunctionGroupState (type int16_t)
    /// @returns false if an error occured
    virtual bool AppendFuncGroupStateWithId(const ara::core::String& f_funcGroupStateArPath, const int16_t f_funcGroupStateId) noexcept = 0;


private:
    
    /// @brief Stores the mappings between ProcessId and the Process name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the Modelled Process name.
    ara::core::Map<ara::core::String, int16_t> m_ProcessToIdMappings = {};

    /// @brief Stores the mappings between FunctionGroupStateId and the FunctionGroupState name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the FunctionGroupState name.
    ara::core::Map<ara::core::String, int16_t> m_FunctionGroupStateToIdMappings = {};
};


} // namespace pdbp
} // namespace exm


#endif
