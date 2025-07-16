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

/// @file         ucm/lib/swc/db/handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/mutex.h"
#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/result.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Handle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Handle, CTor);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    struct Tuple final
    {
        explicit Tuple(
            fun::string&& name, fun::string&& specs,
            lib::rte::sec::Service& sec_service, bool irecord, bool hrecord,
            bool frecord,
            bool srecord) noexcept(std::is_nothrow_constructible<bool>::value &&
                                   std::is_nothrow_move_constructible<
                                       fun::string>::value);

        // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
        Tuple(Tuple&&)      = default;
        Tuple(Tuple const&) = default;

        Tuple& operator=(Tuple&&)      = delete;
        Tuple& operator=(Tuple const&) = delete;

        ~Tuple() = default;

        fun::string name_;
        fun::string specs_;
        lib::rte::sec::Service& sec_service_;
        bool irecord_enable_;
        bool hrecord_enable_;
        bool frecord_enable_;
        bool srecord_enable_;
    };

    explicit Handle(bool wlock, Mutex& mutex, const Tuple& tuple) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    Handle(Handle&&)      = default;
    Handle(Handle const&) = delete;

    Handle& operator=(Handle&&)      = delete;
    Handle& operator=(Handle const&) = delete;

    virtual ~Handle();

    /// @brief Get Handle name.
    const fun::string& name() const noexcept;

    /// @brief Get Handle specs.
    const fun::string& specs() const noexcept;

    /// @brief Get if Backend can store IRecords.
    bool has_irecord() const noexcept;

    /// @brief Get if Backend can store HRecords.
    bool has_hrecord() const noexcept;

    /// @brief Get if Backend can store FRecords.
    bool has_frecord() const noexcept;

    /// @brief Get if Backend can store SRecords.
    bool has_srecord() const noexcept;

    /// @brief Get the sec::Service reference.
    inline lib::rte::sec::Service& sec_service() noexcept;

    /// @brief Abort transactions executed using the handle from
    ///        previous commit.
    virtual lib::err::Error abort() noexcept = 0;

    /// @brief Commit the transactions to the backend
    ///        executed using the handle from previous commit.
    virtual lib::err::Error commit() noexcept = 0;

    /// @brief Execute the query using the handle.
    /// @param[in] query Query with conditions to match the records.
    /// @return A result object with all the records matching the query.
    virtual UCMSResult<Result> do_query(Query&&) noexcept(
        std::is_nothrow_move_constructible<Query>::value) = 0;

protected:
    bool wlock_{false};
    Mutex& mutex_;
    const Tuple& tuple_;
};

inline lib::rte::sec::Service& Handle::sec_service() noexcept
{
    return tuple_.sec_service_;
}
inline const fun::string& Handle::name() const noexcept
{
    return tuple_.name_;
}

inline const fun::string& Handle::specs() const noexcept
{
    return tuple_.specs_;
}

inline bool Handle::has_irecord() const noexcept
{
    return tuple_.irecord_enable_;
}

inline bool Handle::has_hrecord() const noexcept
{
    return tuple_.hrecord_enable_;
}

inline bool Handle::has_frecord() const noexcept
{
    return tuple_.frecord_enable_;
}

inline bool Handle::has_srecord() const noexcept
{
    return tuple_.srecord_enable_;
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_
