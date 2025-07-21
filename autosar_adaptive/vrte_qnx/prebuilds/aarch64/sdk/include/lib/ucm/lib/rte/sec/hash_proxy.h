//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sec/hash_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_PROXY_H_

#include "ucm/lib/fun/result.h"
#include "ara/core/vector.h"

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"
/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @brief Security provider API
///
class HashProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, init);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, start);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, process);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, end);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, digest);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, fini);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashProxy, digest_string);
#endif

protected:
    using size_type  = size_t;
    using value_type = ::ara::core::Byte;

public:
    using Digest = ::ara::core::Vector<value_type>;

    HashProxy(HashProxy&&)      = delete;
    HashProxy(HashProxy const&) = delete;

    HashProxy& operator=(HashProxy&&)      = delete;
    HashProxy& operator=(HashProxy const&) = delete;

    virtual ~HashProxy() = default;

    /// @brief Returns the HashIdent object.
    const HashIdent& ident() const& noexcept;

    /// @brief Initialize the HashProxy.
    lib::err::Error init() noexcept;

    /// @brief Start calculating Hash.
    lib::err::Error start() noexcept;

    /// @brief Update data to hash in the HashProxy.
    /// @param [in] data : Pointer of the data to process.
    /// @param [in] size : Size of the data (in bytes) to process.
    lib::err::Error process(const void* data, std::size_t size) noexcept;

    /// @brief End calculating Hash.
    lib::err::Error end() noexcept;

    /// @brief Finish calculating Hash.
    lib::err::Error fini() noexcept;

    /// @brief Returns the hash digest.
    lib::fun::Result<Digest, lib::err::Error> digest() noexcept;

    /// @brief Returns the hash digest.
    size_t digest_size() noexcept;

    /// @brief Returns the hash digest.
    lib::fun::Result<fun::string, lib::err::Error> digest_string() noexcept;

    explicit HashProxy(lib::rte::sec::HashIdent&& ident) noexcept;

protected:
    enum class State
    {
        uninitialized,
        initialized,
        started,
        processing,
        ended,
        digest
    };

    // implementation interface
    virtual lib::err::Error _init() noexcept  = 0;
    virtual lib::err::Error _start() noexcept = 0;
    virtual lib::err::Error
    _process(const void* data, std::size_t length) noexcept = 0;
    virtual lib::err::Error _end() noexcept                 = 0;
    virtual lib::err::Error _digest() noexcept              = 0;
    virtual lib::err::Error _fini() noexcept                = 0;
    virtual size_type _digest_size() noexcept               = 0;

    HashIdent ident_;
    State state_{State::uninitialized};
    Digest digest_{};
};

inline const HashIdent& HashProxy::ident() const& noexcept
{
    return ident_;
}

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_PROXY_H_
