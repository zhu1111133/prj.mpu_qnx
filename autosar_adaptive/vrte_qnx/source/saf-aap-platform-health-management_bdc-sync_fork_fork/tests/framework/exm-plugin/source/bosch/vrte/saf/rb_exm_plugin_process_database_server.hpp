//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef RB_EXM_PLUGIN_PROCESS_DATABASE_SERVER_HPP_INCLUDED
#define RB_EXM_PLUGIN_PROCESS_DATABASE_SERVER_HPP_INCLUDED

#include "pipc/shmem/MappedPtr.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

/// @brief Shared Memory representation for maintaining failure injection flags of ProcessDataBaseClient interface
struct ProcessDatabaseFailuresShmem
{
    bool initFailure{false};
    bool fgLookupInvalidIdFailure{false};
    bool fgLookupUnrecoverableFailure{false};
    bool processLookupInvalidIdFailure{false};
    bool processLookupUnrecoverableFailure{false};
    int errorCode{-1};
};

/// @brief The server of the IPC communication to PHM for ProcessDataBaseClient interface
/// This class creates and owns the shared memory that is used to communicate with PHM.
class ProcessDatabaseServer
{
public:
    /// @brief The name of the shared memory path
    static constexpr const char* const DatabaseServerShmemPath = "phm_exm_process_database_server_errors";

    /// @brief Creates the shared memory
    ProcessDatabaseServer();

    /// @brief Destroys the shared memory
    ~ProcessDatabaseServer();

    /// @brief Set the flag to trigger init failure
    /// @param[in] errorCode The error code for creating ara::core::Result
    void setInitFailure(int errorCode);

    /// @brief Set the flag to return invalid FG Id when GetFunctionGroupStateIdsByNames() is called
    void setGetFunctionGroupStateIdsByNamesInvalidId();

    /// @brief Set the flag to return an error when GetFunctionGroupStateIdsByNames() is called
    /// @param[in] f_errorCode The error code to return within ara::core::Result
    void setGetFunctionGroupStateIdsByNamesError(int f_errorCode);

    /// @brief Set the flag to return invalid process id when GetIdByProcess() is called
    void setGetIdByProcessInvalidId();

    /// @brief Set the flag to return an error when GetIdByProcess() is called
    /// @param[in] f_errorCode The error code to return within ara::core::Result
    void setGetIdByProcessError(int f_errorCode);

private:
    using ProcessDatabaseErrorIpc = pipc::shmem::MappedPtr<ProcessDatabaseFailuresShmem>;
    ProcessDatabaseErrorIpc databaseClientErrorIpc;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif