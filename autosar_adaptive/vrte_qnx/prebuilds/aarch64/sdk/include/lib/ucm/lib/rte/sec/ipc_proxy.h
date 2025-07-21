//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sec/ipc_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__PROXY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__PROXY_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class IPC_Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__IPC_Proxy, CTor);
#endif

public:
    virtual ~IPC_Proxy() = default;

    virtual bool startoff() noexcept = 0;

    virtual bool shutdown() noexcept = 0;

    virtual bool app_action(AppAction, VerifyState verify_state,
                            const fun::string&) noexcept = 0;

protected:
    explicit IPC_Proxy() = default;

    IPC_Proxy(IPC_Proxy&&)      = default;
    IPC_Proxy(const IPC_Proxy&) = default;

    IPC_Proxy& operator=(IPC_Proxy&&)      = default;
    IPC_Proxy& operator=(IPC_Proxy const&) = default;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__PROXY_H_
