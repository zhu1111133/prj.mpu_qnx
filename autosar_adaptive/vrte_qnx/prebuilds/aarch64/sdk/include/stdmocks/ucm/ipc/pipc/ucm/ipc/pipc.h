//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/pipc.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__PIPC__H_
#define UCM_AAP_IPC__UCM_IPC__PIPC__H_

#include "ucm/mock/sequence.h"
#include <system_error>
#include "ucm/ipc/message.h"

// RULECHECKER_comment(1, 17, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#include "pipc_sa/pimp/Socket.hpp"
#pragma GCC diagnostic pop

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief pipc_sa::Socket max payload size
constexpr unsigned long PIPC_MAXPAYLOAD = sizeof(Message);
/// @brief pipc_sa::Socket queue size
constexpr unsigned long PIPC_QUEUE_SIZE = 8UL;

using PIPC_SOCKET = pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE, true>;

/// @brief Wrapper around the IPC client implementation
class Pipc : virtual protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    static bool pipc_server_connect(PIPC_SOCKET& ,
                                    const std::string& ) {
        return pop<bool>();
    }
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
