//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/sh/include/bosch/vrte/stm/sh/isupervisionhandler.hpp
/// @brief     Abstract interface of class CSupervisionHandler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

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
    ~CISupervisionHandler() override = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CISupervisionHandler);
    /// @brief The alive supervision reports a heartbeat
    virtual void reportAliveSupervisionHeartbeat() = 0;

protected:
    CISupervisionHandler() = default;
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
