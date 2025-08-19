// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/rte/sec/cert_ident.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include <ostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @brief Identity of a security related item
///
class CertIdent final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertIdent, Simple);
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertIdent, Overloads);
#endif

private:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Node
    {
        fun::string name_;
        fun::string path_;
    };

public:
    using CryptoProvider  = Node;
    using Certificate     = Node;
    using CertificateList = fun::vector<Certificate>;

    /// @brief Construct the Certificate Identity object.
    /// @param [in] name		: Name of the certificate type.
    /// @param [in] path	 	: Path to the certificate file location.
    CertIdent(fun::string&& crypto_prov_name, fun::string&& crypto_prov_path);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    CertIdent(CertIdent&&)      = default;
    CertIdent(CertIdent const&) = default;

    CertIdent& operator=(CertIdent&&)      = delete;
    CertIdent& operator=(CertIdent const&) = delete;

    ~CertIdent() = default;

    void push_certificate(fun::string&& crypto_cert_name,
                          fun::string&& crypto_cert_path) noexcept;

    const CertificateList& certificates() const noexcept;

    const CryptoProvider& crypto_provider() const noexcept;

private:
    CryptoProvider crypto_prov_;
    CertificateList cert_list_{};
};

inline const CertIdent::CertificateList&
CertIdent::certificates() const noexcept
{
    return cert_list_;
}

inline const CertIdent::CryptoProvider&
CertIdent::crypto_provider() const noexcept
{
    return crypto_prov_;
}

std::ostream& operator<<(std::ostream& os, const CertIdent& ident) noexcept;

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_H_
