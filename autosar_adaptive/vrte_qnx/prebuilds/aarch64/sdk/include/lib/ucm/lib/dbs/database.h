//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmBH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dbs/database.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_

#include <memory>
#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/lock_file.h"

#include "ucm/lib/dbs/file_pair.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class Database database.h ucm/lib/dbs/database.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief
///
class Database final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dbs__Database, remove_locks);
    FRIEND_TEST(Test__ucm_lib_dbs__Database, make_directory);
    FRIEND_TEST(Test__ucm_lib_dbs__Database, open);
    FRIEND_TEST(Test__ucm_lib_dbs__Database, seqno_parse);
    FRIEND_TEST(Test__ucm_lib_dbs__Database, scan_snapshots);
    FRIEND_TEST(Test__ucm_lib_dbs__Database, lock_filepair);
#endif

private:
    static lib::err::Error make_directory(const char* path) noexcept;

public:
    struct Config
    {
        fun::string name_{};
        fun::string path_{};
    };
    
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t invalid_seqno{std::numeric_limits<std::size_t>::max()};

protected:
    explicit Database(Config&& config, utl::LockFile&& lockfile) noexcept;

public:
    static void remove_locks(const fun::string& path) noexcept;

    /// @brief Try to open existing or create a new database.
    static fun::Result<std::unique_ptr<Database>, lib::err::Error>
    open(Config&& config) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    Database(Database&&)      = default;
    Database(Database const&) = delete;

    Database& operator=(Database&&)      = delete;
    Database& operator=(Database const&) = delete;

    ~Database() = default;

    /// @brief Scan the databases directory.
    /// The method scans the databases directory, cleanups inconsistent
    /// databases and calculates the seqno for the most recent valid database.
    lib::err::Error scan_snapshots() noexcept;

    /// @brief Open the database.
    /// @param[in] name Base name for the file pair
    fun::Result<std::unique_ptr<FilePair>, lib::err::Error>
    lock_filepair(const fun::string& name) noexcept;

private:
    Config config_;
    std::size_t seqno_{invalid_seqno};
    utl::LockFile lockfile_;

    fun::Result<std::size_t, lib::err::Error>
    seqno_parse(const char* file) noexcept;
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_
