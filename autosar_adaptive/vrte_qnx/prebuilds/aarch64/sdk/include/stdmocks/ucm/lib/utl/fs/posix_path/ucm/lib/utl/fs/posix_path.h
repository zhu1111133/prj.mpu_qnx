//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/fs/posix_path/ucm/lib/ppl/fs/posix_path.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl_fs

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_

#include <array>
#include <cstddef>
#include <utility>
#include <climits>
#include <functional>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

class PosixPath : virtual protected ucm::mock::Sequence
{
public:
    explicit PosixPath() noexcept {}
    explicit PosixPath(const char*) noexcept {}

    PosixPath(PosixPath&&)      = default;
    PosixPath(const PosixPath&) = default;

    PosixPath& operator=(PosixPath&&)      = default;
    PosixPath& operator=(const PosixPath&) = default;

    virtual ~PosixPath() = default;

    bool empty() const noexcept
    { return pop<bool>(); }

    bool absolute() const noexcept
    { return pop<bool>(); }

    bool relative() const noexcept
    { return pop<bool>(); }

    std::size_t freespc() const noexcept
    { return pop<std::size_t>(); }

    std::size_t length() const noexcept
    { return pop<std::size_t>(); }

    virtual bool del_node() noexcept
    { return pop<bool>(); }

    bool add_node(const char*) noexcept
    { return pop<bool>(); }

    const char* c_str() const noexcept
    { return pop<const char*>(); }

    const char* extension() const noexcept
    { return pop<const char*>(); }

    const char* filename() const noexcept
    { return pop<const char*>(); }

    PosixPath parent() const noexcept
    { return pop<PosixPath>(); }

protected:
    std::size_t get_icurr() const noexcept
    { return pop<std::size_t>(); }

    void rst_icurr(std::size_t) const noexcept {}

    const char* c_str(std::size_t) const noexcept
    { return pop<const char*>(); }
};

inline PosixPath operator/(PosixPath, const char*) noexcept
{
    return ucm::mock::Sequence::pop<PosixPath>();
}

inline PosixPath operator/(PosixPath, const PosixPath&) noexcept
{
    return ucm::mock::Sequence::pop<PosixPath>();
}

inline PosixPath operator+(PosixPath, const char*) noexcept
{
    return ucm::mock::Sequence::pop<PosixPath>();
}

inline PosixPath operator+(PosixPath, const PosixPath&) noexcept
{
    return ucm::mock::Sequence::pop<PosixPath>();
}

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_
