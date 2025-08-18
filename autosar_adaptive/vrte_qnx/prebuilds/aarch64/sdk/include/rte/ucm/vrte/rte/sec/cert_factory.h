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

/// @file         ucm/vrte/rte/sec/cert_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sec

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_FACTORY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_factory.h"
#include "ucm/vrte/rte/sec/cert_proxy.h"
#include "ucm/lib/fun/string.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

/// @class Security provider factory API
///
class CertFactory final : public lib::rte::sec::CertFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertFactory, CTor);
#endif
    using Base = lib::rte::sec::CertFactory;

public:
    explicit CertFactory() = default;

    CertFactory(CertFactory&&)      = default;
    CertFactory(const CertFactory&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    CertFactory& operator=(CertFactory&&)      = default;
    CertFactory& operator=(const CertFactory&) = default;

    ~CertFactory() = default;

    bool is_supported(const lib::rte::sec::CertIdent&) noexcept override;

    std::unique_ptr<lib::rte::sec::CertProxy>
    create(const lib::rte::sec::CertIdent& ident) noexcept override;

    std::unique_ptr<lib::rte::sec::CertProxy>
    create(const lib::rte::sec::CertIdent& ident, const void* data,
           std::size_t size) noexcept override;
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_FACTORY_H_
