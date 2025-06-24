//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_FACTORY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_FACTORY_H_

#include <memory>

#include "ucm/lib/rte/sec/cert_factory.h"
#include "ucm/mock/sequence.h"
#include "ucm/vrte/rte/sec/cert_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

class CertFactory final : public lib::rte::sec::CertFactory,
                          virtual protected ucm::mock::Sequence
{
    using Base = lib::rte::sec::CertFactory;

public:
    explicit CertFactory()                     = default;

    CertFactory(CertFactory&&)                 = default;
    CertFactory(const CertFactory&)            = default;

    CertFactory& operator=(CertFactory&&)      = default;
    CertFactory& operator=(const CertFactory&) = default;

    ~CertFactory()                             = default;

    bool is_supported(const lib::rte::sec::CertIdent&) noexcept override
    {
        return pop<bool>();
    }

    std::unique_ptr<lib::rte::sec::CertProxy> create(
        const lib::rte::sec::CertIdent&) noexcept override
    {
        return pop<std::unique_ptr<lib::rte::sec::CertProxy>>();
    }

    std::unique_ptr<lib::rte::sec::CertProxy> create(
        const lib::rte::sec::CertIdent&, const void*,
        std::size_t) noexcept override
    {
        return pop<std::unique_ptr<lib::rte::sec::CertProxy>>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_APP_RTE_SEC__CERT_FACTORY_H_
