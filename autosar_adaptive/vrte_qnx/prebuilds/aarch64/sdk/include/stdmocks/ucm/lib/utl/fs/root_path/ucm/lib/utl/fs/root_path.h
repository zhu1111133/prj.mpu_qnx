//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/ppl/fs/root_path/ucm/lib/ppl/fs/root_path.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl_fs

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_

#include <array>
#include <cstddef>
#include <utility>
#include <climits>
#include <functional>

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/fs/posix_path.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

class RootPath : public PosixPath, virtual protected ucm::mock::Sequence
{
public:
    explicit RootPath() noexcept {}

    explicit RootPath(const char*) noexcept {}

    RootPath(RootPath&&)      = default;
    RootPath(const RootPath&) = default;

    RootPath& operator=(RootPath&&)      = default;
    RootPath& operator=(const RootPath&) = default;

    ~RootPath() = default;

    bool del_node() noexcept override
    { return pop<bool>(); }

    void set_root() noexcept {}

    void rst_path() noexcept {}

    RootPath get_root() const noexcept
    { return pop<RootPath>(); }

    const char* get_relpath() const noexcept
    { return pop<const char*>(); }
};

inline RootPath operator/(RootPath, const char*) noexcept
{
    return ucm::mock::Sequence::pop<RootPath>();
}

inline RootPath operator/(RootPath, const RootPath&) noexcept
{
    return ucm::mock::Sequence::pop<RootPath>();
}

inline RootPath operator+(RootPath, const char*) noexcept
{
    return ucm::mock::Sequence::pop<RootPath>();
}

inline RootPath operator+(RootPath, const RootPath&) noexcept
{
    return ucm::mock::Sequence::pop<RootPath>();
}


}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_
