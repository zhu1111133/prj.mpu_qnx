//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/rte/sec/hash_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY_APP_RTE_SEC_HASH_FACTORY_IMPL_H_
#define UCM_AAP_LIBRARY_APP_RTE_SEC_HASH_FACTORY_IMPL_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/hash_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

class HashFactory final : public lib::rte::sec::HashFactory,
                          virtual protected ucm::mock::Sequence
{

public:
    explicit HashFactory() = default;

    HashFactory(HashFactory&&)      = default;
    HashFactory(const HashFactory&) = default;

    HashFactory& operator=(HashFactory&&)      = default;
    HashFactory& operator=(const HashFactory&) = default;

    ~HashFactory() = default;

    bool is_supported(const char*) const noexcept override
    {
        return pop<bool>();
    }

    bool is_supported(const ucm::lib::fun::string&) const noexcept override
    {
        return pop<bool>();
    }

    bool is_supported(const lib::rte::sec::HashIdent&) const noexcept override
    {
        return pop<bool>();
    }

    std::unique_ptr<lib::rte::sec::HashProxy>
    create_proxy(const lib::rte::sec::HashIdent&) noexcept override
    {
        return pop<std::unique_ptr<lib::rte::sec::HashProxy>>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY_APP_SEC_HASH_FACTORY_IMPL_H_
