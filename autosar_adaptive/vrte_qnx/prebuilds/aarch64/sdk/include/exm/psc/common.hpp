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
/// @file      common.hpp
/// @brief     EXM-PHM API common structures between ProcessDataBaseProvider and ProcessDataBaseClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================
#ifndef _PSC_COMMON_HPP_INCLUDED
#define _PSC_COMMON_HPP_INCLUDED

#include "ara/core/array.h"
#include "utils/PrimaryConfig.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"

namespace exm
{
namespace psc
{
/* RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Not used in this repository, but is used throughout the project.", true); */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
constexpr unsigned long PIPC_MAXPAYLOAD = 48UL; ///< pipc_sa::Socket max payload size
/* RULECHECKER_comment(6, 1, check_single_use_pod_variable, "Not used in this repository, but is used throughout the project.", true); */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
// The pipc queue size must be a power of 2 by the pipc specification.
// Originally, the number needed is 800, but it is rounded up to 1024.
// (PROCESS_MAX number (200) * Transition pattern (4, INITIALIZING/RUNNING/TERMINATING/TERMINATED)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
constexpr unsigned long PIPC_QUEUE_SIZE = 1024UL; // pipc_sa::Socket queue size

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
constexpr uint32_t PROCESS_MAX = utils::PROCESS_MAX; ///< max number of processes
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
constexpr uint32_t FUNCTION_GROUP_STATE_MAX =
        (utils::MAX_FUNC_GROUP * utils::MAX_FUNC_GROUP_STATE_PER_FG); //< max number of Function Group States

/// @brief Class defining the ARPath structure
class ARPathStruct
{
public:
    /// @brief Returns the private data member arpath
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> getArPath() const
    {
        return arpath;
    }

    /// @brief Returns the private data member id
    int16_t getID() const
    {
        return id;
    }

    /// @brief Sets the private data member arpath
    void setArPath(ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U>& array)
    {
        arpath = array;
    }

    /// @brief Sets the private data member id
    void setID(int16_t newID)
    {
        id = newID;
    }

private:
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> arpath = {}; ///< ARPath
    int16_t id = -1;                                               ///< id
};

/// @brief Class defining the Process Database
/// @details The class stores two arrays as data members:
/// an array of type ARPathStruct for processes and
/// an array of type ARPathStruct for process states
class ProcessDatabase
{
public:
    /// @brief Destructor
    virtual ~ProcessDatabase() = default;
    
    /// @brief Retrieve process information by index.
    /// @details This function retrieves process information stored in the internal array
    /// based on the provided index.
    /// @param index The index of the process to retrieve
    /// @param p_proc Pointer to an ARPathStruct object to store the retrieved process information
    /// @return true if the process information was successfully retrieved, false otherwise
    bool getProc(uint32_t index, ARPathStruct* p_proc) const
    {
        if ((index < exm::psc::PROCESS_MAX) && (p_proc != nullptr))
        {
            *p_proc = procArray[index];
            return true;
        }
        else
        {
            return false;
        }
    }

    /// @brief Get process state at the specified index
    /// @details Retrieves the state information at the specified index
    /// from the internal stateArray
    /// @param index The index of the state to retrieve
    /// @param p_state A pointer to the ARPathStruct where the retrieved state
    ///               information will be stored
    /// @return true if the index is within the valid range and the state
    ///         is successfully retrieved, false otherwise
    bool getState(uint32_t index, ARPathStruct* p_state) const
    {
        if ((index < exm::psc::FUNCTION_GROUP_STATE_MAX) && (p_state != nullptr))
        {
            *p_state = stateArray[index];
            return true;
        }
        else
        {
            return false;
        }
    }

    /// @brief Set a process as ARPathStruct in the process array
    /// @details This function sets the process at the specified index in the process array
    /// @param index The index at which to set the process
    /// @param proc A reference to the ARPathStruct object representing the process
    /// @return Returns true if the process was successfully set, false if the index is out of range
    virtual bool setProc(uint32_t index, ARPathStruct& proc)
    {
        if (index < exm::psc::PROCESS_MAX)
        {
            procArray[index] = proc;
            return true;
        }
        else
        {
            return false;
        }
    }

    /// @brief Set the process state at the specified index
    /// @details This function sets the state at the specified index in the stateArray
    /// @param index The index at which to set the state
    /// @param state The ARPathStruct representing the state to be set
    /// @return true if the state is successfully set, false if the index is out of range
    virtual bool setState(uint32_t index, ARPathStruct& state)
    {
        if (index < exm::psc::FUNCTION_GROUP_STATE_MAX)
        {
            stateArray[index] = state;
            return true;
        }
        else
        {
            return false;
        }
    }

private:
    ara::core::Array<ARPathStruct, exm::psc::PROCESS_MAX> procArray = {};               ///<  array for processes
    ara::core::Array<ARPathStruct, exm::psc::FUNCTION_GROUP_STATE_MAX> stateArray = {}; ///< array for process states
};

/// @brief This class serves as a simple container for managing Unrecoverable State
class UnrecoverableState
{
public:

    /// @brief Getter for the private data member m_unrecoverableState
    /// returns an error status from the enum ProcessStateClientErrc
    exm::psc::ProcessStateClientErrc GetUnrecoverableState() const
    {
        return m_unrecoverableState;
    }

    /// @brief Returns the private data member m_inUnrecoverableState
    bool InState() const
    {
        return m_inUnrecoverableState;
    }

    /// @brief Sets the private data member m_unrecoverableState to state
    /// sets the private data member m_inUnrecoverableState to true
    void SetUnrecoverableState(exm::psc::ProcessStateClientErrc& state)
    {
        m_unrecoverableState = state;
        m_inUnrecoverableState = true;
    }

private:
    exm::psc::ProcessStateClientErrc m_unrecoverableState{
            static_cast<exm::psc::ProcessStateClientErrc>(-1)}; ///< Keeps Process State Client error code
    bool m_inUnrecoverableState{false}; ///< Flag that determines whether the object is in unrecoverable state or not
};

} // namespace psc

} // namespace exm

namespace exm
{

namespace apl
{

/// @brief State of an ApplicationInstance.
enum class State : uint8_t
{
    IDLE = 0,     ///< ApplicationInstance is idle (not started).
    STARTING,     ///< ApplicationInstance is starting (not yet spawned).
    INITIALIZING, ///< ApplicationInstance is initializing (spawned, still didn't report
                  ///< running).
    RUNNING,      ///< ApplicationInstance is running (spawned, reported running).
    TERMINATING,  ///< ApplicationInstance is terminating (spawned, SIGTERM sent by Execution Management).
    TERMINATED    ///< ApplicationInstance is terminated (stopped).
};
} // namespace apl

} // namespace exm

#endif