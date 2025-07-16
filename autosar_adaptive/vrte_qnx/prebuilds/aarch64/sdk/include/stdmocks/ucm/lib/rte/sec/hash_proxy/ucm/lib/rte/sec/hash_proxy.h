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
/// @author       Srinivas Pasupula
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

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class HashProxy : virtual protected ucm::mock::Sequence
{
public:
    using size_type  = size_t;
    using value_type = ::ara::core::Byte;
    using Digest     = ::ara::core::Vector<value_type>;

    explicit HashProxy(lib::rte::sec::HashIdent&& ident) noexcept
        : ident_(ident)
    {}

    HashProxy(HashProxy&&)      = delete;
    HashProxy(HashProxy const&) = delete;

    HashProxy& operator=(HashProxy&&)      = delete;
    HashProxy& operator=(HashProxy const&) = delete;

    virtual ~HashProxy() {}

    /// @brief Returns the HashIdent object.
    const HashIdent& ident() const& noexcept { return pop<const HashIdent&>(); }

    /// @brief Initialize the HashProxy.
    lib::err::Error init() noexcept { return pop<lib::err::Error>(); }

    /// @brief Start calculating Hash.
    lib::err::Error start() noexcept { return pop<lib::err::Error>(); }

    /// @brief Update data to hash in the HashProxy.
    lib::err::Error process(const void*, std::size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    /// @brief End calculating Hash.
    lib::err::Error end() noexcept { return pop<lib::err::Error>(); }

    /// @brief Finish calculating Hash.
    lib::err::Error fini() noexcept { return pop<lib::err::Error>(); }

    /// @brief Returns the hash digest.
    lib::fun::Result<Digest, lib::err::Error> digest() noexcept
    {
        using Result = lib::fun::Result<Digest, lib::err::Error>;
        return pop<Result&&>();
    }

    /// @brief Returns the hash digest.
    size_t digest_size() noexcept { return pop<size_t>(); }

    /// @brief Returns the hash digest.
    lib::fun::Result<fun::string, lib::err::Error> digest_string() noexcept
    {
        return pop<fun::string>();
    }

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
    virtual lib::err::Error _init() noexcept { return pop<lib::err::Error>(); }

    virtual lib::err::Error _start() noexcept { return pop<lib::err::Error>(); }

    virtual lib::err::Error _process(const void*, std::size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error _end() noexcept { return pop<lib::err::Error>(); }

    virtual lib::err::Error _digest() noexcept
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error _fini() noexcept { return pop<lib::err::Error>(); }

    virtual size_type _digest_size() noexcept { return pop<size_type>(); }

    HashIdent ident_;
    State state_{State::uninitialized};
    Digest digest_{};
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_PROXY_H_
