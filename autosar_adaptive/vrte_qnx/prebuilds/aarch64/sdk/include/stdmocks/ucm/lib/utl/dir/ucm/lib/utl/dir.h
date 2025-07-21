//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/dir.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_DIR_H_
#define UCM_AAP_LIBRARY_LIB_UTL_DIR_H_

#include <fcntl.h>
#include <sys/stat.h>

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class Dir final : virtual protected ucm::mock::Sequence
{

public:
    explicit Dir(mode_t, fun::string&&)
    {
        bool throw_exception{pop<bool>()};
        if (throw_exception) {
            throw std::runtime_error("");
        }
    }
    explicit Dir(mode_t, const fun::string&)
    {
        int throw_exception{pop<int>()};
        if (throw_exception == 1) {
            throw pop<std::runtime_error>();
        }
        if (throw_exception == 2) {
            throw pop<std::system_error>();
        }
    }

    Dir(const Dir&)            = delete;
    Dir& operator=(const Dir&) = delete;

    // move semantic
    Dir(Dir&&) noexcept(true)            = default;
    Dir& operator=(Dir&&) noexcept(true) = default;

    ~Dir() = default;

    const auto& path() const noexcept;
    const auto& oserror() const noexcept;

    std::size_t files_count(const fun::string&) { return pop<std::size_t>(); }

    fun::vector<fun::string> scan_files(const fun::string&)
    {
        return pop<fun::vector<fun::string>>();
    }

private:
    int oserror_{0};
    fun::string path_{};
    fun::vector<fun::string> files_{};

    void create(const fun::string&, mode_t mode);
};

inline const auto& Dir::path() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& Dir::oserror() const noexcept
{
    return pop<int&&>();
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_LIB_UTL_DIR_H_ */
