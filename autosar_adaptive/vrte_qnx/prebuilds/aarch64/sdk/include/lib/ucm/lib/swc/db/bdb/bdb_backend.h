//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/bin/bdb_backend.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_SWC_DB_BDB__BDB_BACKEND_H_
#define UCM_AAP_LIBRARY_LIB_SWC_DB_BDB__BDB_BACKEND_H_

#include "ucm/lib/fun/string.h"
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/handle.h"
#include "ucm/lib/swc/db/backend.h"

#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class BDB_Backend final : public Backend
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, Shutdown);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, Startoff);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, SelectHanle);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, UpdateHanle);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, ensure_directory);
#endif
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* backend_name{"SwC_BDB"};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const bool irecord_enable{true};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const bool hrecord_enable{true};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const bool frecord_enable{true};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const bool srecord_enable{true};

public:
    explicit BDB_Backend(fun::string&& path,
                         lib::rte::sec::Service& sec_service) noexcept;

    BDB_Backend(BDB_Backend&&)      = delete;
    BDB_Backend(BDB_Backend const&) = delete;

    BDB_Backend& operator=(BDB_Backend&&)      = delete;
    BDB_Backend& operator=(BDB_Backend const&) = delete;

    virtual ~BDB_Backend() noexcept;

    /// @brief Start the backend.
    lib::err::Error startoff() noexcept override;

    /// @brief Shutdown the backend.
    lib::err::Error shutdown() noexcept override;

    /// @brief Get the Handle object to read from the backend.
    std::unique_ptr<Handle> select_handle() noexcept override;

    /// @brief Get the Handle object to write to the backend.
    std::unique_ptr<Handle> update_handle() noexcept override;

private:
    /// @brief Create the directory if it is not already available.
    lib::err::Error ensure_directory() noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_SWC_DB_BDB__BDB_BACKEND_H_
