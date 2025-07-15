//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/ipc_client/ucm/ipc/ipc_client.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_

#include "ucm/ipc/message.h"
#include "ucm/ipc/pipc.h"
#include "ucm/ipc/ipc_error.h"
#include "ucm/ipc/lib/fun/string.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief IPC client implementation
class IPC_Client : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_lib_ipc__IPC_Client;
#endif

public:
    /// @brief IPC client constructor
    /// @param[in] name name of the pipc socket
    explicit IPC_Client(const lib::fun::string&) {}

    IPC_Client(IPC_Client&&)                 = delete;
    IPC_Client(IPC_Client const&)            = delete;
    IPC_Client& operator=(IPC_Client&&)      = delete;
    IPC_Client& operator=(IPC_Client const&) = delete;

    /// @brief Destructor
    virtual ~IPC_Client()                    = default;

    IPC_ErrorCode request(const Message::Action, const Message::UpdateContext,
                          const lib::fun::string&) noexcept
    {
        return pop<IPC_ErrorCode>();
    }

    IPC_ErrorCode response(Message::Action&,
                           Message::UpdateContext& update_context,
                           Message::Result& result, lib::fun::string& swc) noexcept
    {
        result = pop<Message::Result>();
        swc    = pop<lib::fun::string>();
        return pop<IPC_ErrorCode>();
    }
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
