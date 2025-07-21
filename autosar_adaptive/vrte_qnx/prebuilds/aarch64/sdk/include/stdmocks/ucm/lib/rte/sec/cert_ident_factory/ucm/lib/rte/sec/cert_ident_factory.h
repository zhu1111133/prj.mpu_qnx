//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/rte/sec/cert_ident_factory/ucm/lib/rte/sec/cert_ident_factory.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_ident.h"
#include "ucm/lib/fun/string.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @class Ident provider factory API
///
class CertIdentFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertIdentFactory, Simple);
#endif

protected:
    explicit CertIdentFactory() = default;

public:
    CertIdentFactory(CertIdentFactory&&)      = default;
    CertIdentFactory(const CertIdentFactory&) = default;

    CertIdentFactory& operator=(CertIdentFactory&&)      = default;
    CertIdentFactory& operator=(const CertIdentFactory&) = default;

    virtual ~CertIdentFactory() = default;

    virtual CertIdent create_ident(fun::string&& crypto_prov_name,
                                   fun::string&& crypto_prov_path) noexcept = 0;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_FACTORY_H_
