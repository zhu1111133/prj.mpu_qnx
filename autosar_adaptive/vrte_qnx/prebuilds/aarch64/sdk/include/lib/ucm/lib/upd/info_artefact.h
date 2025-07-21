//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/info_artefact.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/swc/fs/types.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief
class InfoArtefact final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__InfoArtefact, parse_line);
    FRIEND_TEST(Test__ucm_lib_upd__InfoArtefact, find_infoline1);
    FRIEND_TEST(Test__ucm_lib_upd__InfoArtefact, count_callback);
#endif

public:
    struct Line
    {
        off_t s_offset_{off_t(-1)};
        off_t e_offset_{off_t(-1)};
        bool hash_valid_{false};
        fun::string hash_type_{};
        fun::string filename_{};
        fun::string hash_value_{};
    };

    using callback_type =
        std::function<ucm::lib::err::Error(const Line&)>;

    explicit InfoArtefact(fun::string filename) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 -The members initialization is not required with default constructor.", false);
    InfoArtefact(InfoArtefact&&)      = default;
    InfoArtefact(const InfoArtefact&) = delete;

    InfoArtefact& operator=(InfoArtefact&&)      = delete;
    InfoArtefact& operator=(const InfoArtefact&) = delete;

    ~InfoArtefact() = default;

    /// @brief Get the file name
    /// @return the file name string
    inline const fun::string& file() noexcept;

    /// @brief Checks the checksum file for validity.
    /// @return If it's a valid checksum file
    bool verify() noexcept;

    /// @brief Counts the number of lines in the checksum file
    /// @return Number of lines in the checksum file
    std::size_t count() noexcept;

    /// @brief Iterates over the checksum file and calls the callback for each line.
    /// @param cb Callback function to be called for each line.
    /// @return Error code
    ucm::lib::err::Error iterate(callback_type& cb) noexcept;

    /// @brief Find an artefact info file in the list \ref plist for \ref file.
    /// @param[in] plist PathList with artefact info files.
    /// @param[in] file The name of the file possibly contained in an info file.
    /// @returns Pointer to an element in the PathList argument, or nullptr.
    /// Since the returned reference is part of the PathList method argument,
    /// one must assure that the life time of the returned object does not
    /// exceed the lifetime of the PathList itself.
    /// @note The fist occurrence is returned.
    /// @note By info file we mean Artefact Information file.
    static InfoArtefact::Line find_infoline(const swc::fs::PathList& plist,
                                            const swc::fs::Path& file) noexcept;

private:
    lib::fun::Result<InfoArtefact::Line, lib::err::Error>
    parse_line(char* buffer, size_t size) noexcept;

    lib::utl::PosixFIO posix_fio_;
    std::array<char, 512U> buffer_{};

    static err::Error
    count_callback(const InfoArtefact::Line&, std::size_t& counter) noexcept;
};

inline const fun::string& InfoArtefact::file() noexcept
{
    return posix_fio_.file();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_
