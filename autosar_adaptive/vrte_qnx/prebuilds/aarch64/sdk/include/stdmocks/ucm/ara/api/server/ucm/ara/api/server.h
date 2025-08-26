//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/ara/api/server.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_
#define UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_

#include <memory>
#include <functional>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ucm/ara/api/package_manager_ara.h"
#include "ucm/ara/api/package_manager_ar-21-11.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

class Server final : virtual protected ucm::mock::Sequence
{
public:
    explicit Server(const ucm::lib::cfg::Table&, ucm::lib::swc::db::Service&,
                    ucm::lib::rte::stm::UCM_State&,
                    ucm::lib::rte::stm::Service&,
                    ucm::lib::fsm::Service&,
                    ucm::lib::upd::TransactionsManager&) noexcept
    {}

    Server(const Server&)            = delete;
    Server& operator=(const Server&) = delete;
    Server(Server&&)                 = delete;
    Server& operator=(Server&&)      = delete;
    ~Server()                        = default;

    void startoff_services() { pop<void>(); }

    void shutdown_services() { pop<void>(); }
};

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_
