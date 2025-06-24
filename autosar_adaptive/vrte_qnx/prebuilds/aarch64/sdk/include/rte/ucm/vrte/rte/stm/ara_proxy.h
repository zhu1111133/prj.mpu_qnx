// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/rte/stm/ara_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_stm

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARA_PROXY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARA_PROXY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include <chrono>
#include <memory>
#include <mutex>
#include <tuple>
#include <utility>

#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/fun/future.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/rte/stm/fg_ident.h"
#include "ucm/lib/rte/stm/fg_state.h"
#include "ucm/lib/utl/clock_monotonic.h"
#include "ucm/vrte/rte/stm/araconv.h"
#include "ucm/vrte/rte/stm/stm_watcher.h"

/// @addtogroup bosch_vrte_ucm_vrte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace stm {

namespace upd_req = ::ara::sm::update_request;

/// @brief Adaptor class for calling STM API.
class AraProxy final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, CTor);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, Subscribe);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, ResetMachine);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, UpdateSession);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, StopUpdateSession);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, PrepareUpdate);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, VerifyUpdate);
    FRIEND_TEST(Test__ucm_vrte_stm__AraProxy, PrepareRollback);
#endif

    /// @brief Default ara::com/stm timeout
    // coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
    constexpr static std::chrono::seconds timeout() noexcept
    {
        return std::chrono::seconds(30);
    }

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose data
    constexpr static unsigned long com_usrelax{10U * 1000U};

    /// @brief Default ARA::COM POSIX MQ name
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The variable is used outside of an assignment
    constexpr static const char* ara_mq_app_name{
        "/UpdateConfigurationManagement"};

    using runtime_type = ::ara::Runtime;

public:
    using instance_type = ::ara::core::InstanceSpecifier;
    using prepare_rollback_future =
        lib::fun::future<upd_req::OutputPrepareRollback>;
    using verify_update_future = lib::fun::future<upd_req::OutputVerifyUpdate>;
    using prepare_update_future =
        lib::fun::future<upd_req::OutputPrepareUpdate>;
    using stop_update_future =
        lib::fun::future<upd_req::OutputStopUpdateSession>;
    using request_update_future =
        lib::fun::future<upd_req::OutputRequestUpdateSession>;
    using reset_machine_future = lib::fun::future<upd_req::OutputResetMachine>;

    /// @brief Construct the adaptor object and
    /// initialize the ARA::COM instance.
    explicit AraProxy(lib::cfg::Service& cfg_svc);

    AraProxy(AraProxy&&)      = delete;
    AraProxy(AraProxy const&) = delete;

    AraProxy& operator=(AraProxy&&)      = delete;
    AraProxy& operator=(AraProxy const&) = delete;

    ~AraProxy() = default;

    /// @brief Provide subscription status
    /// @param [IN]  None
    /// @param [OUT] None
    /// @return Subscription status TRUE or FALSE
    bool subscribed() const noexcept;

    /// @brief Subscribe to the STM service.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Void
    void SubscribeService() noexcept;

    /// @brief Subscribe to the STM service once.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Subscription status
    bool SubscribeServiceOnce() noexcept;

    /// @brief Unsubscribe to the STM service.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Void
    void UnsubscribeService() noexcept;

    /// @brief Request STM to reset the machine.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error ResetMachine();

#ifdef ARA_VERSION_20_11
    /// @brief Request STM to leave update state.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return void
    void StopUpdateSession();

    /// @brief Request STM to enter update state.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error StartUpdateSession();
#else
    /// @brief Request STM to leave update state.
    /// @param [IN] None
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error StopUpdateSession();

    /// @brief Request STM to enter update state.
    /// @param [IN] ] FG list
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error RequestUpdateSession();
#endif

    /// @brief Request STM to prepare the given FGs for update.
    /// @param [IN] ] FG list
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error
    PrepareUpdate(const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list);

    /// @brief Request STM to verify the update of the given FGs.
    /// @param [IN] FG list
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error
    VerifyUpdate(const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list);

    /// @brief Request STM to prepare the given FGs for rollback.
    /// @param [IN] FG list
    /// @param [OUT] None
    /// @return Application Errors
    lib::err::Error
    PrepareRollback(const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list);

private:
    /// @brief Convert the internal UCM function group list to STM compatible.
    static ::ara::sm::FunctionGroupList convert_clusters_to_ara(
        const lib::fun::vector<lib::rte::stm::FG_Ident>& fg_list);

    lib::cfg::General cfg_;
    runtime_type& ara_runtime_;
    instance_type ara_instance_;
    mutable std::mutex mutex_{};
    STMWatcher watcher_;
    uint32_t prepare_update_timeout_;
    uint32_t verify_update_timeout_;
    uint32_t prepare_rollback_timeout_;
    uint32_t prepare_update_retry_n_;
    uint32_t verify_update_retry_n_;
    uint32_t prepare_rollback_retry_n_;
    uint32_t stop_update_timeout_{30U};
    uint32_t stop_update_retry_n_{0U};
    uint32_t request_update_timeout_{30U};
    uint32_t request_update_retry_n_{0U};
    uint32_t reset_machine_timeout_{30U};
    uint32_t reset_machine_retry_n_{0U};

    template <typename T>
    std::pair<lib::utl::ClockMonotonic::duration, lib::fun::future_status>
    expired(const lib::utl::ClockMonotonic::duration& timeout,
            const lib::fun::future<T>& future) const
    {
        using clock_t         = lib::utl::ClockMonotonic;
        using future_status_t = lib::fun::future_status;
        auto start{clock_t::now()};
        future_status_t future_status{future.wait_for(timeout)};
        auto stop{clock_t::now()};
        auto stop_tp{clock_t::timespec_to_timepoint(stop)};
        auto start_tp{clock_t::timespec_to_timepoint(start)};
        clock_t::duration elapsed{stop_tp - start_tp};
        clock_t::duration remaining{timeout - elapsed};
        if (remaining <= std::chrono::seconds(0)) {
            remaining = std::chrono::seconds(0);
        }
        if (future_status ==
            future_status_t::timeout) {
            remaining = std::chrono::seconds(0);
        }

        return std::make_pair(remaining, future_status);
    }

    template <typename T>
    lib::err::Error
    call_retry(const lib::utl::ClockMonotonic::duration& timeout,
               std::function<lib::fun::future<T>()>&& fn_call, size_t n_retry)
    {
        lib::err::Error err{lib::err::ARACode::Ok};
        size_t retry{0U};
        do {
            using duration_t      = lib::utl::ClockMonotonic::duration;
            using future_status_t = lib::fun::future_status;
            lib::fun::future<T> future{fn_call()};
            duration_t duration;
            future_status_t future_status{};

            if (retry > 0U) {
                log_debug()
                    << "STM call retry attempt " << retry << "/" << n_retry;
            }

            std::tie(duration, future_status) = expired(timeout, future);

            if (future_status == future_status_t::ready) {
                T retval = future.get();
                log_debug() << "STM call retval: "
                            << Araconv::status_cstr(retval.stmerror);

                err = Araconv::translate(retval.stmerror);
                if (static_cast<StmValueType>(retval.stmerror) !=
                    StmValueType::kRejected)
                {
                    break;
                }
                if (n_retry > 0U && retry < n_retry) {
                    log_debug() << "STM call waiting "
                                << std::chrono::duration_cast<
                                       std::chrono::milliseconds>(duration)
                                       .count()
                                << " ms before retry";
                    std::this_thread::sleep_for(duration);
                }
            }
            else {
                log_error() << "STM call timeout or error";
                err = Araconv::translate(StmErrorType::kTimeout);
                std::this_thread::sleep_for(
                    std::chrono::microseconds(com_usrelax));
            }
            ++retry;
        } while (retry <= n_retry);
        return err;
    }
};

}  // namespace stm
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_STM__ARA_PROXY_H_
