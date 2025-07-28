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

/// @file      PipcMessageSTM.hpp
/// @brief     Pipc Message STM
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita

#ifndef UTILS_PIPC_MESSAGE_STM_HPP_INCLUDED
#define UTILS_PIPC_MESSAGE_STM_HPP_INCLUDED

#include "StdReturnType.hpp"
#include "utils/vector.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/SerializableExternalString.hpp"
#include "ara/core/array.h"
#include "bosch/vrte/exm/StateClientResult.hpp"
#include "fga/FuncGroupName.hpp"
#include "ara/core/string.h"

namespace exm
{
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.

/// @brief Representation of data sent via pipc
struct alignas(8) PipcMessageSTM
{
    enum class MessageType : uint8_t
    {
        SET_STATE = 1U,                    //!< SET_STATE
        GET_STATE = 2U,                    //!< GET_STATE
        SET_STATE_RESPONSE = 3U,           //!< SET_STATE_RESPONSE
        GET_STATE_RESPONSE = 4U,           //!< GET_STATE_RESPONSE
        GET_EXECUTION_ERROR = 5U,          //!< GET_EXECUTION_ERROR
        GET_EXECUTION_ERROR_RESPONSE = 6U, //!< GET_EXECUTION_ERROR_RESPONSE
        INVALID = 0xFFU                    //!< INVALID
    };

    uint16_t transactionId;                                                     ///< transaction ID
    MessageType msgType;                                                        ///< message type
    ::bosch::vrte::exm::StateClientResult setResult;                            ///< Set state result
    char funcGroupName[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1U];      ///< maximum FGS size of 128+1 (nullptr)
    char funcGroupStateName[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1U]; ///< maximum FGS size of 128+1 (nullptr)
    int16_t funcGroupId;                                                        ///< function group ID
    int16_t funcGroupStateId;                                                   ///< function group state ID

    uint16_t nrOfRequests; ///< Counter for nr of Group/State pairs in the requsts

    /// @brief Constructor with transaction ID and message type parameters
    PipcMessageSTM(uint16_t transactionId_, const PipcMessageSTM::MessageType msgType_)
            : transactionId(transactionId_),
              msgType(msgType_),
              setResult(),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(),
              funcGroupStateId(),
              nrOfRequests(){};

    /// @brief Constructor with transaction ID, message type and function group name parameters
    PipcMessageSTM(uint16_t transactionId_, const PipcMessageSTM::MessageType msgType_, const char* funcGroupName_)
            : transactionId(transactionId_),
              msgType(msgType_),
              setResult(),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(),
              funcGroupStateId(),
              nrOfRequests()
    {
        strncpy(funcGroupName, funcGroupName_, sizeof(funcGroupName) - 1U);
        funcGroupName[sizeof(funcGroupName) - 1U] = '\0';
    };

    /// @brief Constructor with transaction ID, message type, function group name and function group state name parameters
    /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
    PipcMessageSTM(
            uint16_t transactionId_,
            const PipcMessageSTM::MessageType msgType_,
            const char* funcGroupName_,
            const char* funcGroupStateName_)
            : transactionId(transactionId_),
              msgType(msgType_),
              setResult(),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(),
              funcGroupStateId(),
              nrOfRequests()
    {
        strncpy(funcGroupName, funcGroupName_, sizeof(funcGroupName) - 1U);
        funcGroupName[sizeof(funcGroupName) - 1U] = '\0';
        strncpy(funcGroupStateName, funcGroupStateName_, sizeof(funcGroupStateName) - 1U);
        funcGroupStateName[sizeof(funcGroupStateName) - 1U] = '\0';
    };

    /// @brief Constructor with transaction ID, message type, result, function group name and function group state name parameters
    /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
    PipcMessageSTM(
            const uint16_t transactionId_,
            PipcMessageSTM::MessageType msgType_,
            ::bosch::vrte::exm::StateClientResult setResult_,
            const char* funcGroupName_,
            const char* funcGroupStateName_)
            : transactionId(transactionId_),
              msgType(msgType_),
              setResult(setResult_),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(),
              funcGroupStateId(),
              nrOfRequests()
    {
        strncpy(funcGroupName, funcGroupName_, sizeof(funcGroupName) - 1U);
        funcGroupName[sizeof(funcGroupName) - 1U] = '\0';
        strncpy(funcGroupStateName, funcGroupStateName_, sizeof(funcGroupStateName) - 1U);
        funcGroupStateName[sizeof(funcGroupStateName) - 1U] = '\0';
    };

    /// @brief Constructor with function group ID and function group state ID parameters
    PipcMessageSTM(const int16_t& funcGroupId_, const int16_t& funcGroupStateId_)
            : transactionId(),
              msgType(),
              setResult(::bosch::vrte::exm::StateClientResult::OK),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(funcGroupId_),
              funcGroupStateId(funcGroupStateId_),
              nrOfRequests(){};

    /// @brief Constructor with function group ID, function group state ID and result parameters
    PipcMessageSTM(const int16_t& funcGroupId_, const int16_t& funcGroupStateId_, ::bosch::vrte::exm::StateClientResult setResult_)
            : transactionId(),
              msgType(),
              setResult(setResult_),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(funcGroupId_),
              funcGroupStateId(funcGroupStateId_),
              nrOfRequests(){};

    /// @brief Default constructor
    PipcMessageSTM()
            : transactionId(0),
              msgType(PipcMessageSTM::MessageType::INVALID),
              setResult(),
              funcGroupName(),
              funcGroupStateName(),
              funcGroupId(),
              funcGroupStateId(),
              nrOfRequests(){};
};

} /* namespace exm */

#endif // end UTILS_PIPC_MESSAGE_HPP_INCLUDED
