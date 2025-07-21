// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/pkg/bin/v03xx/hash_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/app/pkg/bin/v03xx/bit_process.h"

#include "ucm/mock/sequence.h"
/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class HashList hash_list.h ucm/app/pkg/bin/v03xx/hash_list.h
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief Block information table for vendor=0x00 and format=0x03xx
///
class HashList : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, record);
#endif

protected:
    constexpr static size_t consteval_maxhashsize{64U};

public:
    using HashResult =
        lib::fun::Result<std::array<uint8_t, consteval_maxhashsize>,
                         lib::err::Error>;

    HashList(lib::utl::PosixFIO&) noexcept {}

    HashList(HashList&&)      = default;
    HashList(HashList const&) = delete;

    HashList& operator=(HashList&&)      = default;
    HashList& operator=(HashList const&) = delete;

    virtual ~HashList() = default;

    lib::fun::Result<uint64_t, lib::err::Error>
    get_available_block(const uint64_t) const noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<uint64_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<uint64_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    HashResult get_hash(const uint32_t) const noexcept
    {
        return pop<HashResult>();
    }

    lib::err::Error load_hash_list(size_t, size_t, size_t, size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    size_t loaded_group() const noexcept { return pop<size_t>(); }
};

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_
