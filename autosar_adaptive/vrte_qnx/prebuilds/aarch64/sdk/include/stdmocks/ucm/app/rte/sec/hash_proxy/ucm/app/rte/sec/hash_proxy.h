//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/app/rte/sec/hash_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

class HashProxy final : public lib::rte::sec::HashProxy,
                        virtual protected ucm::mock::Sequence
{

public:
    using size_type  = size_t;
    using value_type = ::ara::core::Byte;
    using Digest     = ::ara::core::Vector<value_type>;

    HashProxy(HashProxy&&)      = delete;
    HashProxy(HashProxy const&) = delete;

    HashProxy& operator=(HashProxy&&)      = delete;
    HashProxy& operator=(HashProxy const&) = delete;

    virtual ~HashProxy() {}

    explicit HashProxy(lib::rte::sec::HashIdent&& hash_ident) noexcept
        : lib::rte::sec::HashProxy(std::move(hash_ident))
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
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_H_
