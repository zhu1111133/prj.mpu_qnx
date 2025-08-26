//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/stm/stm_watcher.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_

#include <cstdint>
#include <mutex>

#include "ucm/lib/ara/ara_types.h"
#include "ucm/vrte/rte/stm/aracom_includes.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_vrte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

class STMWatcher final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_vrte_stm__STMWatcher;
    FRIEND_TEST(Test__ucm_vrte_stm__STMWatcher, CTor);
    FRIEND_TEST(Test__ucm_vrte_stm__STMWatcher, Subscribe);
    FRIEND_TEST(Test__ucm_vrte_stm__STMWatcher, SubscribeOnce);
    FRIEND_TEST(Test__ucm_vrte_stm__STMWatcher, Unsubscribe);
    FRIEND_TEST(Test__ucm_vrte_stm__STMWatcher, Callback);
#endif

public:
    using proxy_t    = ::ara::sm::update_request::proxy::UpdateRequestProxy;
    using instance_t = ::ara::core::InstanceSpecifier;

    /// @brief Status of STM service.
    enum class STMStatus : uint8_t
    {
        kNotPresent,
        kPresent
    };

    /// @brief Constructor
    /// @param ara_instance
    explicit STMWatcher(instance_t& ara_instance) noexcept;

    STMWatcher(STMWatcher&&)      = delete;
    STMWatcher(STMWatcher const&) = delete;

    STMWatcher& operator=(STMWatcher&&)      = delete;
    STMWatcher& operator=(STMWatcher const&) = delete;

    /// @brief Destructor
    ~STMWatcher() noexcept;

    /// @brief Starts STM service discovery
    void subscribe() noexcept;

    /// @brief Starts STM service discovery once
    bool subscribe_once() noexcept;

    /// @brief Destroy STM proxy
    void unsubscribe() noexcept;

    /// @brief  Returns STM service current status
    /// @return current status
    STMStatus status() const noexcept;

    /// @brief Returns the pointer to the proxy instance
    /// @return STM proxy instance pointer
    proxy_t* proxy() const noexcept;

private:
    using svc_handles_t = ara::com::ServiceHandleContainer<proxy_t::HandleType>;
    using svc_lookup_t  = ara::com::FindServiceHandle;

    mutable std::mutex mutex_{};
    std::unique_ptr<proxy_t> proxy_{};

    STMStatus status_;
    instance_t& ara_instance_;
    bool svc_discovery_;
    bool subscribed_once_;

    svc_lookup_t svc_lookup_handle_{};

    /// @brief STM service found callback
    /// @param svc_handles
    /// @param svc_lookup_handle
    void on_service_found(STMWatcher::svc_handles_t& svc_handles,
                          STMWatcher::svc_lookup_t& svc_lookup_handle,
                          bool stop_lookup = true) noexcept;
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__STM_WATCHER_H_
