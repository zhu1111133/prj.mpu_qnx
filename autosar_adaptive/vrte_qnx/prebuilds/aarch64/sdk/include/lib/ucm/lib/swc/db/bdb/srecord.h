//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/srecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_

#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/srecord.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class SRecord final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__SRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__SRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__SRecord, Save);
#endif

public:
    explicit SRecord(Header& header) noexcept;
    explicit SRecord(Header& header, swc::SRecord&& record) noexcept(
        std::is_nothrow_move_constructible<swc::SRecord>::value);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    SRecord(SRecord&&)      = default;
    SRecord(SRecord const&) = default;

    SRecord& operator=(SRecord&&)      = delete;
    SRecord& operator=(SRecord const&) = delete;

    ~SRecord() = default;

    /// @brief Load the SRecord object from a file.
    /// @param[in] file PosixFIO object of the file.
    //lib::err::Error load(lib::utl::PosixFIO& file) noexcept;

    lib::err::Error load(lib::utl::FIO_Cache& file) noexcept;

    /// @brief Save the SRecord object to a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error save(lib::utl::PosixFIO& file) noexcept;

    /// @brief Return a reference to the SRecord object.
    swc::SRecord& record() & noexcept;

    /// @brief Return a SRecord object.
    swc::SRecord record() && noexcept;

    /// @brief Return a const reference to the SRecord object.
    const swc::SRecord& record() const& noexcept;

private:
    Header& header_;
    swc::SRecord record_{};
};

inline swc::SRecord& SRecord::record() & noexcept
{
    return record_;
}

inline swc::SRecord SRecord::record() && noexcept
{
    return std::move(record_);
}

inline const swc::SRecord& SRecord::record() const& noexcept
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

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_
