//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_

#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/frecord.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class FRecord final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FRecord, Save);
#endif

public:
    explicit FRecord(Header& header) noexcept;
    explicit FRecord(Header& header, swc::FRecord&& record) noexcept(
        std::is_nothrow_move_constructible<swc::FRecord>::value);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    FRecord(FRecord&&)      = default;
    FRecord(FRecord const&) = default;

    FRecord& operator=(FRecord&&)      = delete;
    FRecord& operator=(FRecord const&) = delete;

    ~FRecord() = default;

    /// @brief Load the FRecords from the file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error load(lib::utl::FIO_Cache& file) noexcept;

    /// @brief Save the FRecords to a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error save(lib::utl::PosixFIO& file) noexcept;

    /// @brief Return a reference to the FRecord object.
    swc::FRecord& record() & noexcept;

    /// @brief Return an FRecord object.
    swc::FRecord record() && noexcept;

    /// @brief Return a const reference to an FRecord object.
    const swc::FRecord& record() const& noexcept;

private:
    Header& header_;
    swc::FRecord record_{};
};

inline swc::FRecord& FRecord::record() & noexcept
{
    return record_;
}

inline swc::FRecord FRecord::record() && noexcept
{
    return std::move(record_);
}

inline const swc::FRecord& FRecord::record() const& noexcept
{
    return record_;
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_
