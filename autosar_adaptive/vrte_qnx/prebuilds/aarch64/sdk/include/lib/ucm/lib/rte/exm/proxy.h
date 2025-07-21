//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/exm/proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_rte_exm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_EXM__PROXY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_EXM__PROXY_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/exm/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace exm {

class Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_exm__Proxy, CTor);
#endif

public:
    virtual ~Proxy() = default;

    virtual bool startoff() noexcept = 0;

    virtual bool shutdown() noexcept = 0;

    virtual bool app_action(AppAction, VerifyState verify_state,
                            const fun::string&) noexcept = 0;

    virtual bool notify_startoff() noexcept = 0;

    virtual bool notify_shutdown() noexcept = 0;

    virtual bool notify_running() noexcept = 0;

protected:
    explicit Proxy() = default;

    Proxy(Proxy&&)      = default;
    Proxy(const Proxy&) = default;

    Proxy& operator=(Proxy&&)      = default;
    Proxy& operator=(Proxy const&) = default;
};

}  // namespace exm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_EXM__PROXY_H_
