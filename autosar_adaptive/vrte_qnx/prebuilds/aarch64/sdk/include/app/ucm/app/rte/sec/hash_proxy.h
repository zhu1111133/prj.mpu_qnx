//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/rte/sec/hash_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"
/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @brief Security provider API
///
class HashProxy final : public lib::rte::sec::HashProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sec__HashProxy, CTor);
#endif

public:
    using lib::rte::sec::HashProxy::HashProxy;

    HashProxy(HashProxy&&)      = delete;
    HashProxy(HashProxy const&) = delete;

    HashProxy& operator=(HashProxy&&)      = delete;
    HashProxy& operator=(HashProxy const&) = delete;

    virtual ~HashProxy() = default;

protected:
    // implementation interface
    lib::err::Error _init() noexcept override;
    lib::err::Error _start() noexcept override;
    lib::err::Error
    _process(const void* data, std::size_t length) noexcept override;
    lib::err::Error _end() noexcept override;
    lib::err::Error _digest() noexcept override;
    lib::err::Error _fini() noexcept override;
    size_type _digest_size() noexcept override;
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_
