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

/// @file         ucm/app/rte/sec/cert_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_factory.h"
#include "ucm/app/rte/sec/cert_proxy.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @class Security provider factory API
///
class CertFactory final : public lib::rte::sec::CertFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertFactory, CTor);
#endif

public:
    explicit CertFactory()                     = default;

    CertFactory(CertFactory&&)                 = default;
    CertFactory(const CertFactory&)            = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    CertFactory& operator=(CertFactory&&)      = default;
    CertFactory& operator=(const CertFactory&) = default;

    ~CertFactory()                             = default;

    bool is_supported(const lib::rte::sec::CertIdent& ident) noexcept override;

    /**
	 * @brief Method to create a Certificate Proxy using the identity of the
	 * 				certificate.
	 * @param [in] CertIdent	: A CertIdent object with a name.
	 * @return A unique pointer if a valid CertIdent object is passed.
	 */
    std::unique_ptr<lib::rte::sec::CertProxy> create(
        const lib::rte::sec::CertIdent& ident) noexcept override;

    /**
	 * @brief Method to create a Certificate Proxy using the identity of the
	 * 				certificate.
	 * @param [in] CertIdent	: A CertIdent object that contains the name
	 * 								and path to the root certificate.
	 * @param [in] data		 	: Reference to array containing user certificate.
	 * @param [in] size 		: Size of user certificate array.
	 * @return A unique pointer if a valid CertIdent object is passed.
	 */
    std::unique_ptr<lib::rte::sec::CertProxy>
    create(const lib::rte::sec::CertIdent& ident, const void* data,
           std::size_t size) noexcept override;
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_FACTORY_H_
