//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      IProcessDataBaseProvider.hpp
/// @brief     EXM-PHM API interface IProcessDataBaseProvider
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Paul Puscas
//====================================================================================
#ifndef _PROCESS_DATA_BASE_PROVIDER_HPP_INCLUDED
#define _PROCESS_DATA_BASE_PROVIDER_HPP_INCLUDED

#include <IProcessDataBaseProvider.hpp>

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"
#include "exm/psc/common.hpp"

#include "pipc_sa/shmem/MappedPtr.hpp"

namespace exm
{
namespace pdbp
{
/// @brief Implementation of the ProcessDataBaseProvider interface.
class ProcessDataBaseProvider : public IProcessDataBaseProvider
{
public:
    /// @brief Constructor that creates the IProcessDataBaseProvider.
    /// @details EXM shall create an instance of this class to write the process database via the provided API.
    ProcessDataBaseProvider() noexcept;

    /// @brief Copy-assign another IProcessDataBaseProvider to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessDataBaseProvider& operator=(const ProcessDataBaseProvider& other) = delete;

    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ProcessDataBaseProvider& operator=(ProcessDataBaseProvider&& other) = delete;

    /// @brief Copy constructor that creates the ProcessDataBaseProvider.
    ProcessDataBaseProvider(ProcessDataBaseProvider const&) noexcept = delete;

    /// @brief Move constructor that creates the ProcessDataBaseProvider.
    ProcessDataBaseProvider(ProcessDataBaseProvider&&) noexcept = delete;

    /// @brief Destructor.
    ~ProcessDataBaseProvider() noexcept override = default;

    // >>>>>>>>>>>>>> Handling Database at IPC level <<<<<<<<<<<<<<<<<<

    /// @traceid{SWS_EM_EXT_100101}@tracestatus{draft}
    /// @brief Opens the communication channel (e.g. POSIX shared memory) for writing the ProcessDataBase.
    /// @returns An instance of ara::core::Result. The instance holds an exm::psc::ProcessStateClientErrc error code kCommunicationError
    ///          or a void-value if no error occured.
    ara::core::Result<void> Init() noexcept override;

    /// @traceid{SWS_EM_EXT_100102}@tracestatus{draft}
    /// @traceid{SWS_EM_EXT_100103}@tracestatus{draft}
    /// @brief Stores in one call the complete Database, which shall be passed to PHM via IPC at startup and during an update session.
    /// @returns void if no error, ProcessStateClientErrc::kCommunicationError if error during writing. For any other error
    /// ProcessStateClientErrc::kGeneralError.
    ara::core::Result<void> WriteProcessDataBase() noexcept override;

    // Note: opening, closing IPC connection, writing, erasing, re-writing data via IPC, are methods, which need to be added during the
    //          implementation of this API. Since only at that time, the details of implementation will be clear and known.

    // >>>>>>>>>>>>>> Handling Database at dynamic memory level <<<<<<<<<<<<<<<<<<

    /// @traceid{SWS_EM_EXT_100104}@tracestatus{draft}
    /// @brief Removes the elements from previous DataBase.
    /// @details this call may be used during an update session, since the database, probably still contains the information at machine
    /// startup,
    ///           which probably changed partially during the update session. So first step clean the data, and then write the new data.
    /// @returns void if no error, ProcessStateClientErrc::kCommunicationError if error during cleaning. For any other error
    /// ProcessStateClientErrc::kGeneralError.
    ara::core::Result<void> CleanProcessDataBase() noexcept override;

    /// @traceid{SWS_EM_EXT_100106}@tracestatus{draft}
    /// @brief Adds a new mapping Modelled-Process with ID to the database
    /// @param[in] f_processArPath  Absolute AUTOSAR Path from the Modelled Process
    /// @param[in] f_processId Assigned Id to the Modelled processed (type int16_t)
    /// @returns false if an error occured
    bool AppendProcessWithId(const utils::PmrString& f_processArPath, const exm::AppInstId f_processId) noexcept override;

    /// @traceid{SWS_EM_EXT_100105}@tracestatus{draft}
    /// @brief Adds a new mapping FunctionGroupState with ID to the database
    /// @param[in] f_funcGroupStateArPath  Absolute AUTOSAR Path from the FunctionGroupState
    /// @param[in] f_funcGroupStateId Assigned Id to the FunctionGroupState (type int16_t)
    /// @returns false if an error occured
    bool AppendFuncGroupStateWithId(const utils::PmrString& f_funcGroupStateArPath, const int16_t f_funcGroupStateId) noexcept override;

private:
    /// @brief Stores the mappings between ProcessId and the Process name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the Modelled Process name.
    utils::PmrMap<utils::PmrString, int16_t> m_ProcessToIdMappings;

    /// @brief Stores the mappings between FunctionGroupStateId and the FunctionGroupState name (as ARPATH)
    /// @details the AUTOSAR PATH is the concatenation of ShortNames from the root Ar-Package until the FunctionGroupState name.
    utils::PmrMap<utils::PmrString, int16_t> m_FunctionGroupStateToIdMappings;

    /// @brief Mapped pointer to the ProcessDataBase
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> m_ProcessDatabaseMap;
};

} // namespace pdbp
} // namespace exm

#endif
