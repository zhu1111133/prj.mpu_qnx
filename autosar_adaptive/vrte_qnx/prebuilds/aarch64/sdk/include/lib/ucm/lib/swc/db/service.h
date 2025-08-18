//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_

#include <mutex>
#include "ucm/lib/fun/vector.h"
#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/service.h"
#include "ucm/lib/swc/db/backend.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, Setup);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, Backend);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, Startoff);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, Shutdown);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, WrTransaction);
    FRIEND_TEST(Test_ucm_lib_swc_db__Service, RdTransaction);
#endif

public:
    explicit Service(rte::sec::Service& secsrv) noexcept;

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() noexcept = default;

    /// @brief Get a Transaction object to write to backend.
    /// @return A Transaction object with write lock enabled.
    Transaction wr_transaction() noexcept(
        std::is_nothrow_constructible<Transaction>::value);

    /// @brief Get a Transaction object to read from backend.
    /// @return A Transaction object without write lock enabled.
    Transaction rd_transaction() noexcept(
        std::is_nothrow_constructible<Transaction>::value);

    /// @brief Add a backend to the service.
    /// @param[in] A unique pointer to backend.
    void backend(std::unique_ptr<Backend>&& backend) noexcept;

protected:
    /// @brief Method to call after the state of service is set to setup.
    /// @return true if setup_nolock is successful, false otherwise.
    bool setup_nolock() noexcept override;

    /// @brief Method to call after the state of service is set to startoff.
    /// @return true if setup_nolock is successful, false otherwise.
    bool startoff_nolock() noexcept override;

    /// @brief Method to call after the state of service is set to shutdown.
    /// @return true if setup_nolock is successful, false otherwise.
    bool shutdown_nolock() noexcept override;

private:
    fun::vector<std::unique_ptr<Backend>> backends_{};
    lib::rte::sec::Service& secsrv_;
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_
