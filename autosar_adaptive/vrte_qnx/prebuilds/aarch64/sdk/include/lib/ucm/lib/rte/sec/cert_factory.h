//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sec/cert_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_ident.h"
#include "ucm/lib/rte/sec/cert_proxy.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @class Security provider factory API
///
class CertFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertFactory, Simple);
#endif

protected:
    explicit CertFactory() = default;

public:
    CertFactory(CertFactory&&)      = default;
    CertFactory(const CertFactory&) = default;

    CertFactory& operator=(CertFactory&&)      = default;
    CertFactory& operator=(const CertFactory&) = default;

    virtual ~CertFactory() = default;

    /// @brief Returns if a type of certificate is supported or not.
    /// @return "true" if supported, "false" if not.
    virtual bool is_supported(const CertIdent& ident) noexcept = 0;

    /// @brief Method to create a Certificate Proxy using the identity of the certificate.
    /// @param [in] ident : A CertIdent object with a name.
    /// @return A unique pointer if a valid CertIdent object is passed.
    virtual std::unique_ptr<CertProxy>
    create(const CertIdent& ident) noexcept = 0;

    /// @brief Method to create a Certificate Proxy using the identity of the certificate.
    /// @param [in] ident : CertIdent object containing name and path to root certificate.
    /// @param [in] data : Reference to array containing user certificate.
    /// @param [in] size : Size of user certificate array.
    /// @return A unique pointer if a valid CertIdent object is passed.
    virtual std::unique_ptr<CertProxy>
    create(const CertIdent& ident, const void* data,
           std::size_t size) noexcept = 0;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_
