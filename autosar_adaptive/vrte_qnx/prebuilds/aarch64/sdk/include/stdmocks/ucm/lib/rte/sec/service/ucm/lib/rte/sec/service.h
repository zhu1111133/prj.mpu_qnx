//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sec/service/ucm/lib/rte/sec/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__SERVICE_H_

#include <array>
#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#include "ucm/mock/sequence.h"
#include "ucm/error.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/rte/sec/types.h"
#include "ucm/lib/rte/sec/ipc_proxy.h"
#include "ucm/lib/rte/sec/cert_factory.h"
#include "ucm/lib/rte/sec/cert_ident_factory.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/rte/sec/hash_factory.h"
#include "ucm/lib/cfg/model/security_settings.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class Service : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    explicit Service() : app::Service("sec::Service") {}

    Service(Service&&)      = default;
    Service(const Service&) = default;

    Service& operator=(Service&&)      = default;
    Service& operator=(Service const&) = default;

    ~Service() = default;

    OldError proxy_set(std::unique_ptr<IPC_Proxy>&&) noexcept
    {
        return pop<OldError>();
    }

    bool app_action(AppAction, VerifyState, const fun::string&) noexcept
    {
        return pop<bool>();
    }

    CertFactory* get_cert_factory(const CertIdent&) noexcept
    {
        return pop<CertFactory*>();
    }

    bool set_cert_factory(std::unique_ptr<CertFactory>&&) noexcept
    {
        return pop<bool>();
    }

    HashFactory* get_hash_factory(const HashIdent&) noexcept
    {
        return pop<HashFactory*>();
    }

    HashFactory* get_hash_factory(const char*) noexcept
    {
        return pop<HashFactory*>();
    }

    /// @brief Sets the Hash Factory in the service.
    bool set_hash_factory(std::unique_ptr<HashFactory>&&) noexcept
    {
        return pop<bool>();
    }

    static lib::cfg::SecuritySettings get_security_settings() noexcept
    {
        return pop<lib::cfg::SecuritySettings>();
    }

    CertIdentFactory* get_cert_ident_factory() noexcept
    {
        return pop<CertIdentFactory*>();
    }

    /// @brief Sets the CertIdentFactory in the service.
    bool set_cert_ident_factory(std::unique_ptr<CertIdentFactory>&&) noexcept
    {
        return pop<bool>();
    }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_
