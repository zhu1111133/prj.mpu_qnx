//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/hrecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_

#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/fio_cache.h"
#include "ucm/lib/swc/hrecord.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class HRecord final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__HRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__HRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__HRecord, Save);
#endif

public:
    explicit HRecord(Header& header) noexcept;
    explicit HRecord(Header& header, swc::HRecord&& record) noexcept(
        std::is_nothrow_move_constructible<swc::HRecord>::value);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    HRecord(HRecord&&)      = default;
    HRecord(HRecord const&) = default;

    HRecord& operator=(HRecord&&)      = delete;
    HRecord& operator=(HRecord const&) = delete;

    ~HRecord() = default;

    /// @brief Load the HRecord object from a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error load(lib::utl::FIO_Cache& file) noexcept;

    /// @brief Save the HRecord object to a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error save(lib::utl::PosixFIO& file) noexcept;

    /// @brief Return a reference to the HRecord object.
    swc::HRecord& record() & noexcept;

    /// @brief Return a HRecord object.
    swc::HRecord record() && noexcept;

    /// @brief Return a const reference to the HRecord object.
    const swc::HRecord& record() const& noexcept;

private:
    Header& header_;
    swc::HRecord record_{};
};

inline swc::HRecord& HRecord::record() & noexcept
{
    return record_;
}

inline swc::HRecord HRecord::record() && noexcept
{
    return std::move(record_);
}

inline const swc::HRecord& HRecord::record() const& noexcept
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

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_
