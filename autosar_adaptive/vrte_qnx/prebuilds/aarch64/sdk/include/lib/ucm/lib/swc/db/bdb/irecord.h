//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/irecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__IRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__IRECORD_H_

#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/irecord.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class IRecord final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__IRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__IRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__IRecord, Save);
#endif

public:
    explicit IRecord(const Header& header);
    explicit IRecord(const Header& header, swc::IRecord&& record);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    IRecord(IRecord&&)      = default;
    IRecord(IRecord const&) = default;

    IRecord& operator=(IRecord&&)      = delete;
    IRecord& operator=(IRecord const&) = delete;

    ~IRecord() = default;

    /// @brief Load the IRecord object from a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error load(lib::utl::FIO_Cache& file) noexcept;

    /// @brief Save the IRecord object to a file.
    /// @param[in] file PosixFIO object of the file.
    lib::err::Error save(lib::utl::PosixFIO& file) noexcept;

    /// @brief Return a reference to the IRecord object.
    swc::IRecord& record() & noexcept;

    /// @brief Return a IRecord object.
    swc::IRecord record() && noexcept;

    /// @brief Return a const reference to the IRecord object.
    const swc::IRecord& record() const& noexcept;

private:
    const Header& header_;
    swc::IRecord record_{};
};

inline swc::IRecord& IRecord::record() & noexcept
{
    return record_;
}

inline swc::IRecord IRecord::record() && noexcept
{
    return std::move(record_);
}

inline const swc::IRecord& IRecord::record() const& noexcept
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

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__IRECORD_H_
