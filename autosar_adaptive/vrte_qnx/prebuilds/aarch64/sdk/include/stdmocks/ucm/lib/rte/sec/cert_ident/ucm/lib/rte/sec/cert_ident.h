//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/lib/rte/sec/cert_ident/ucm/lib/rte/sec/cert_ident.h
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

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {
#ifndef UCMS_GMOCK_TESTING
class CertIdent final : virtual protected ucm::mock::Sequence
{

private:
    struct Node
    {
        fun::string name_;
        fun::string path_;
    };

public:
    using CryptoProvider  = Node;
    using Certificate     = Node;
    using CertificateList = fun::vector<Certificate>;

    CertIdent(fun::string&&, fun::string&&) {}

    CertIdent(CertIdent&&)      = default;
    CertIdent(CertIdent const&) = default;

    CertIdent& operator=(CertIdent&&)      = delete;
    CertIdent& operator=(CertIdent const&) = delete;

    ~CertIdent() = default;

    void push_certificate(fun::string&&, fun::string&&) noexcept {}

    const CertificateList& certificates() const noexcept;

    const CryptoProvider& crypto_provider() const noexcept;
};

inline const CertIdent::CertificateList&
CertIdent::certificates() const noexcept
{
    return pop<CertificateList&>();
}

inline const CertIdent::CryptoProvider&
CertIdent::crypto_provider() const noexcept
{
    return pop<CryptoProvider&>();
}

inline std::ostream& operator<<(std::ostream& os, const CertIdent&) noexcept
{
    return os;
}
#else

class CertIdent final
{

private:
    struct Node
    {
        fun::string name_;
        fun::string path_;
    };

public:

    using CryptoProvider  = Node;
    using Certificate     = Node;
    using CertificateList = fun::vector<Certificate>;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class CertIdent_Mock
    {
    public:
        CryptoProvider crypto_provider_{"Name","Path"};
        CertificateList cert_list_{};
        MOCK_METHOD(const CryptoProvider&, crypto_provider,(), (const noexcept));
        MOCK_METHOD(const CertificateList&, certificates, (), (const, noexcept));
        CertIdent_Mock(){
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, crypto_provider).WillByDefault(ReturnRef(crypto_provider_));
            ON_CALL(*this, certificates).WillByDefault(ReturnRef(cert_list_));
        }
    };

#pragma GCC diagnostic pop

    using CertIdent_NiceMock = ::testing::NiceMock<CertIdent_Mock>;
    using CertIdent_MockPtr  = std::unique_ptr<CertIdent_NiceMock>;
    static CertIdent_MockPtr CertIdent_mock;

    static void make_mock()
    {
        if(not CertIdent_mock) {
            CertIdent_mock = std::make_unique<CertIdent_NiceMock>();
        }
    }

    static CertIdent_Mock& mock() { return *CertIdent_mock; }

public:


    CertIdent(fun::string&&, fun::string&&) {
        make_mock();
    }

    CertIdent(CertIdent&&)      = default;
    CertIdent(CertIdent const&) = default;

    CertIdent& operator=(CertIdent&&)      = delete;
    CertIdent& operator=(CertIdent const&) = delete;

    ~CertIdent() = default;

    void push_certificate(fun::string&& n, fun::string&& p) noexcept {
        mock().cert_list_.push_back(Certificate{std::move(n), std::move(p)});
    }

    const CertificateList& certificates() const noexcept {
        return mock().certificates();
    }

    const CryptoProvider& crypto_provider() const noexcept{
        return mock().crypto_provider();
    }

};

#endif

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_IDENT_H_
