//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/com/proxy_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_rte_com

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__PROXY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__PROXY_IMPL_H_

#include <memory>
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/com/proxy.h"
#include "ucm/vrte/rte/com/runtime.h"

/// @addtogroup bosch_vrte_ucm_vrte_com
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace com {

/// @brief COM proxy implementation.
///

class ProxyImpl final : public lib::rte::com::Proxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_com__ProxyImpl, CTor);
#endif

public:
    explicit ProxyImpl() = default;

    ProxyImpl(ProxyImpl&&)      = delete;
    ProxyImpl(ProxyImpl const&) = delete;

    ProxyImpl& operator=(ProxyImpl&&)      = delete;
    ProxyImpl& operator=(ProxyImpl const&) = delete;

    virtual ~ProxyImpl() = default;

    /// @brief Start the service.
    /// @param [IN] None
    /// @return Return TRUE
    bool startoff() noexcept override;

    /// @brief Stop the service.
    /// @param [IN] None
    /// @return Return TRUE
    bool shutdown() noexcept override;

private:
    Runtime instance_{};
};

}  // namespace com
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_COM__PROXY_IMPL_H_
