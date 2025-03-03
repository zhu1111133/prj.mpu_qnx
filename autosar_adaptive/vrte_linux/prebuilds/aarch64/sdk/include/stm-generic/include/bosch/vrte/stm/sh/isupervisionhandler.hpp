//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/sh/include/bosch/vrte/stm/sh/isupervisionhandler.hpp
/// @brief     Abstract interface of class CSupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

class CISupervisionHandler : public CIEventAcceptor
{
public:
    /// @brief The alive supervision reports a heartbeat
    virtual void reportAliveSupervisionHeartbeat() = 0;
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
