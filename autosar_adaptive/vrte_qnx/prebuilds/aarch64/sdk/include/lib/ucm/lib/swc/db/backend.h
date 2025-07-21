//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/backend.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_

#include <memory>
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/handle.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Backend
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Backend, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, Shutdown);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__BDB_Backend, Startoff);
#endif

public:
    // RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct CTorFlags
    {
        bool irecord;
        bool hrecord;
        bool frecord;
        bool srecord;
    };
    // RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct CTorArgs
    {
        fun::string name;
        fun::string specs;
        rte::sec::Service& service;
    };

    Backend(Backend&&)      = delete;
    Backend(Backend const&) = delete;

    Backend& operator=(Backend&&)      = delete;
    Backend& operator=(Backend const&) = delete;

    virtual ~Backend() = default;

    /// @brief Get Backend name.
    const fun::string& name() const noexcept;
    /// @brief Get Backend specs.
    const fun::string& specs() const noexcept;

    /// @brief Get if Backend can store IRecords.
    const bool& has_irecord() const noexcept;

    /// @brief Get if Backend can store HRecords.
    const bool& has_hrecord() const noexcept;

    /// @brief Get if Backend can store FRecords.
    const bool& has_frecord() const noexcept;

    /// @brief Get if Backend can store SRecords.
    const bool& has_srecord() const noexcept;

    /// @brief Start the Backend.
    virtual lib::err::Error startoff() noexcept = 0;

    /// @brief Shutdown the Backend.
    virtual lib::err::Error shutdown() noexcept = 0;

    /// @brief Return the select handle to read from the backend.
    virtual std::unique_ptr<Handle> select_handle() noexcept = 0;

    /// @brief Return the update handle to write to the backend.
    virtual std::unique_ptr<Handle> update_handle() noexcept = 0;

protected:
    explicit Backend(CTorArgs&& args, CTorFlags&& flags) noexcept;

    rte::sec::Service& sec_service() noexcept;

protected:
    bool started_{false};
    Handle::Tuple tuple_;
    mutable Mutex mutex_{};
};

inline rte::sec::Service& Backend::sec_service() noexcept
{
    return tuple_.sec_service_;
}

inline const fun::string& Backend::name() const noexcept
{
    return tuple_.name_;
}

inline const fun::string& Backend::specs() const noexcept
{
    return tuple_.specs_;
}

inline const bool& Backend::has_irecord() const noexcept
{
    return tuple_.irecord_enable_;
}

inline const bool& Backend::has_hrecord() const noexcept
{
    return tuple_.hrecord_enable_;
}

inline const bool& Backend::has_frecord() const noexcept
{
    return tuple_.hrecord_enable_;
}

inline const bool& Backend::has_srecord() const noexcept
{
    return tuple_.srecord_enable_;
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_
