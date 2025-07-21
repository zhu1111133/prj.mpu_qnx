//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         src/ucm/lib/rte/sec/hash_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_
#define UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_

#include <memory>
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/rte/sec/hash_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class HashFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashFactory, ctor);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashFactory, bin_size);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashFactory, create_ident);
#endif

public:
    /// @brief Maximum length of the binary representation of a digest.
    /// @note Ideally it should be a CMake/build induced variable.
    constexpr static std::size_t max_hash_binsize() noexcept { return 64U; }

    /// @brief Maximum length of the binary representation of a digest.
    /// @note Ideally it should be a CMake/build induced variable.
    constexpr static std::size_t max_hash_txtsize() noexcept { return 128U; }

    virtual ~HashFactory() = default;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    virtual bool is_supported(const char* type) const noexcept = 0;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    virtual bool is_supported(const fun::string& type) const noexcept = 0;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    virtual bool
    is_supported(const lib::rte::sec::HashIdent& ident) const noexcept = 0;

    /// @brief Method to create a \ref HashIdent for the given type.
    /// @param [in] type They type of the hash for the ident.
    /// @return A unique pointer if a valid HashIdent object is passed.
    virtual HashIdent create_ident(const char* type) const noexcept;

    /// @brief Method to create a Hash Proxy using the identity of the hash.
    /// @param [in] ident A HashIdent object with a type and size of Hash.
    /// @return A unique pointer if a valid HashIdent object is passed.
    virtual std::unique_ptr<HashProxy>
    create_proxy(const HashIdent& ident) noexcept = 0;

protected:
    HashFactory()                              = default;
    HashFactory(HashFactory const&)            = default;
    HashFactory(HashFactory&&) noexcept        = default;
    HashFactory& operator=(HashFactory const&) = default;
    HashFactory& operator=(HashFactory&&)      = default;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_RTE_SEC_HASH_FACTORY_H_
