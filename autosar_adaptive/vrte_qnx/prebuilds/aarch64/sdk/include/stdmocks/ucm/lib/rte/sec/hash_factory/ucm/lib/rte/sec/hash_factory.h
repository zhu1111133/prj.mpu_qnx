//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/lib/rte/sec/hash_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_
#define UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_

#include <memory>
#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/rte/sec/hash_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class HashFactory : virtual protected ucm::mock::Sequence
{
public:
    constexpr static std::size_t max_hash_binsize() noexcept { return 64U; }

    constexpr static std::size_t max_hash_txtsize() noexcept { return 128U; }

    HashFactory()                              = default;
    HashFactory(HashFactory const&)            = default;
    HashFactory(HashFactory&&) noexcept        = default;
    HashFactory& operator=(HashFactory const&) = default;
    HashFactory& operator=(HashFactory&&)      = default;
    virtual ~HashFactory()                     = default;

    virtual bool is_supported(const char*) const noexcept
    {
        return pop<bool>();
    }

    virtual bool is_supported(const fun::string&) const noexcept
    {
        return pop<bool>();
    }

    virtual bool is_supported(const HashIdent&) const noexcept
    {
        return pop<bool>();
    }

    virtual HashIdent create_ident(const char*) const noexcept
    {
        return pop<HashIdent>();
    }

    virtual std::unique_ptr<HashProxy> create_proxy(const HashIdent&) noexcept
    {
        return pop<std::unique_ptr<HashProxy>>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_
