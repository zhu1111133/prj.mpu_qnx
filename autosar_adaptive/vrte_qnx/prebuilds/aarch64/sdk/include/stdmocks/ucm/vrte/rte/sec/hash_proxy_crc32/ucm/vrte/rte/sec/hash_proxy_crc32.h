//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/vrte/rte/sec/hash_proxy_crc32.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

class HashProxyCRC32 final : public lib::rte::sec::HashProxy,
                             virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxyCRC32, CTor);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxyCRC32, Change);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxyCRC32, Operator);
#endif

    constexpr static std::size_t hsize = 4;

public:
    using size_type  = size_t;
    using value_type = ::ara::core::Byte;
    using Digest     = ::ara::core::Vector<value_type>;

    HashProxyCRC32(HashProxyCRC32&&)      = delete;
    HashProxyCRC32(HashProxyCRC32 const&) = delete;

    HashProxyCRC32& operator=(HashProxyCRC32&&)      = delete;
    HashProxyCRC32& operator=(HashProxyCRC32 const&) = delete;

    virtual ~HashProxyCRC32() {}

    explicit HashProxyCRC32(lib::rte::sec::HashIdent&& ident) noexcept
        : lib::rte::sec::HashProxy(std::move(ident))
    {}

protected:
    // implementation interface
    lib::err::Error _init() noexcept override { return pop<lib::err::Error>(); }
    lib::err::Error _start() noexcept override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error _process(const void*, std::size_t) noexcept override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error _end() noexcept override { return pop<lib::err::Error>(); }
    lib::err::Error _digest() noexcept override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error _fini() noexcept override { return pop<lib::err::Error>(); }
    size_type _digest_size() noexcept override { return pop<size_type>(); }
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_H_
