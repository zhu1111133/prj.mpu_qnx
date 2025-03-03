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
/// @file      common.hpp
/// @brief     EXM-PHM API common structures between ProcessDataBaseProvider and ProcessDataBaseClient
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================
#ifndef _PSC_COMMON_HPP_INCLUDED
#define _PSC_COMMON_HPP_INCLUDED

#include "ara/core/array.h"
#include "utils/PrimaryConfig.hpp"
#include <stdint.h>

namespace exm
{
namespace psc
{

constexpr uint32_t MAX_AR_PATHS = 80U; // max number of ARPaths per processes and Function Group States
class ARPathStruct
{
public:
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> getArPath() const { return arpath; }

    int16_t getID() const { return id; }

    void setArPath(ara::core::Array<char, utils::MAX_LENGTH_OF_PATH>& array) { arpath = array; }

    void setID(int16_t newID) { id = newID; }

private:
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> arpath = {};
    int16_t id = -1;
};

class ProcessDatabase
{
public:
    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> getProcArray() const { return procArray; }

    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> getStateArray() const { return stateArray; }

    void setProcArray(ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS>& array) { procArray = array; }

    void setStateArray(ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS>& array) { stateArray = array; }

private:
    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> procArray = {};
    ara::core::Array<ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray = {};
};

}

}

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
}

}

#endif