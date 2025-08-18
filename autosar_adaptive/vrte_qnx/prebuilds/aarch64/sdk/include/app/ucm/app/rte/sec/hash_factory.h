// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         src/ucm/app/rte/sec/hash_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY_APP_RTE_SEC_HASH_FACTORY_IMPL_H_
#define UCM_AAP_LIBRARY_APP_RTE_SEC_HASH_FACTORY_IMPL_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/hash_factory.h"

/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @class HashFactory
/// @ingroup bosch_vrte_ucm_app_sec
/// @brief Hash factory implementation.
///

class HashFactory final : public lib::rte::sec::HashFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_rte_sec_HashFactoryImpl, CTor);
    FRIEND_TEST(Test_ucm_app_rte_sec_HashFactoryImpl, CreateHash);
#endif

public:
    using HashIdent = ucm::lib::rte::sec::HashIdent;
    using HashProxy = ucm::lib::rte::sec::HashProxy;

    explicit HashFactory() = default;

    HashFactory(HashFactory&&)      = default;
    HashFactory(const HashFactory&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    HashFactory& operator=(HashFactory&&)      = default;
    HashFactory& operator=(const HashFactory&) = default;

    ~HashFactory() = default;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    bool is_supported(const char* type) const noexcept override;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    bool
    is_supported(const ucm::lib::fun::string& type) const noexcept override;

    /// @brief Returns if a type of hash is supported or not.
    /// @return "true" if supported, "false" if not.
    bool is_supported(const HashIdent& ident) const noexcept override;

    /// @brief Method to create a Hash Proxy using the identity of the hash.
    /// @param [in] ident A HashIdent object with a type and size of Hash.
    /// @return A unique pointer if a valid HashIdent object is passed.
    std::unique_ptr<HashProxy>
    create_proxy(const HashIdent& ident) noexcept override;

private:
    static const char* normalize(const char* type) noexcept;
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY_APP_SEC_HASH_FACTORY_IMPL_H_
