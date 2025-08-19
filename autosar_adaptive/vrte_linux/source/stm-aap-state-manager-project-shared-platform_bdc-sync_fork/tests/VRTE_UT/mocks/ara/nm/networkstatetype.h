//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/nm/networkstatetype.h
/// @brief     Mock implementation of NetworkStateType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef NETWORKSTATETYPE_H_INCLUDED
#define NETWORKSTATETYPE_H_INCLUDED

#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara
{
namespace nm
{
/**********************************************
 * Component status interface types
 */
using NetworkStateType = enum class NetworkStateType : uint8_t {
    kNoCom = 0U,
    /**********************************************
     * /< component state change successfully completed
     */
    kFullCom = 1U,
    /**********************************************
     * /< error on interface
     */
};
}  // namespace nm
}  // namespace ara

#endif  // NETWORKSTATETYPE_H_INCLUDED
