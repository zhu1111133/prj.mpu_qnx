//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/vrte/rte/sec/cert_ident_factory/ucm/vrte/rte/sec/cert_ident_factory.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__CERT_IDENT_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__CERT_IDENT_FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/cert_ident_factory.h"

/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

/// @class Ident provider factory API
///
class CertIdentFactory : public lib::rte::sec::CertIdentFactory,
                         virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertIdentFactory, Simple);
#endif

public:
    explicit CertIdentFactory()               = default;
    CertIdentFactory(CertIdentFactory&&)      = default;
    CertIdentFactory(const CertIdentFactory&) = default;

    CertIdentFactory& operator=(CertIdentFactory&&)      = default;
    CertIdentFactory& operator=(const CertIdentFactory&) = default;

    virtual ~CertIdentFactory() = default;

    lib::rte::sec::CertIdent
    create_ident(lib::fun::string&&, lib::fun::string&&) noexcept override
    {
        return pop<lib::rte::sec::CertIdent>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__CERT_IDENT_FACTORY_H_
