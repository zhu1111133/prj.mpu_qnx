//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      MFE_Data.hpp
/// @brief     Declaration/Definition of MFE_Data
/// @author    baetz
//=============================================================================
#ifndef MFE_DATA_HPP_
#define MFE_DATA_HPP_

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "log/Debug.hpp"
#include "fgclt/FuncGroupClient.hpp"

namespace exm
{

namespace testing
{

exm::AppInstId appWithId_1 = static_cast<exm::AppInstId>(1);     ///< AppInstId with an Id of 1
exm::AppInstId appWithId_3 = static_cast<exm::AppInstId>(3);     ///< AppInstId with an Id of 3
exm::AppInstId appWithId_7 = static_cast<exm::AppInstId>(7);     ///< AppInstId with an Id of 7
exm::AppInstId appWithId_9 = static_cast<exm::AppInstId>(9);     ///< AppInstId with an Id of 9
exm::AppInstId appWithId_255 = static_cast<exm::AppInstId>(255); ///< AppInstId with an Id of 255

FuncGroupId group1_Id
    = static_cast<FuncGroupId>(1); ///< Definition of a FG ID for testing purposes.
FuncGroupId group213_Id
    = static_cast<FuncGroupId>(213); ///< Definition of a FG ID for testing purposes.

static constexpr const char* GROUP1_NAME
    = "FuncGroup1"; ///< Definition of a FG Name for testing purposes.
static constexpr const char* GROUP213_NAME
    = "FuncGroupTwoHundredAndThirteeen"; ///< Definition of a FG Name for testing purposes.

FuncGroupStateId state3_Id
    = static_cast<FuncGroupStateId>(3); ///< Definition of a FG State ID for testing purposes.
FuncGroupStateId state50_Id
    = static_cast<FuncGroupStateId>(50); ///< Definition of a FG State ID for testing purposes.

static constexpr const char* state3_Name
    = "FuncGroupState3"; ///< Definition of a FG State Name for testing purposes.
static constexpr const char* state50_Name
    = "FuncGroupState/With/Identifier/Fifty/And/A/Longer/Name/That/Looks/Like/A/Path"; ///< Definition
                                                                                       ///< of a FG
                                                                                       ///< State
                                                                                       ///< Name for
                                                                                       ///< testing
                                                                                       ///< purposes.

} // namespace testing

} // namespace exm

struct MFE_Data
{
};

#endif // MFE_DATA_HPP_
