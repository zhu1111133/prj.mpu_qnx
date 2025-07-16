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

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sec/cert_proxy/ucm/lib/rte/sec/cert_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/rte/sec/cert_ident.h"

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
class CertProxy : virtual protected ucm::mock::Sequence
{
public:
    explicit CertProxy(CertIdent&&) noexcept {}

    explicit CertProxy(CertIdent&&, const void*, std::size_t) noexcept {}

public:
    using cert8_type  = fun::vector<std::uint8_t>;
    using digest_type = fun::vector<std::uint8_t>;

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    virtual ~CertProxy() = default;

    const CertIdent& ident() const& noexcept { return pop<const CertIdent&>(); }

    const cert8_type& cert8() const& noexcept
    {
        return pop<const cert8_type&>();
    }

    virtual bool init() noexcept                                           = 0;
    virtual bool fini() noexcept                                           = 0;
    virtual bool update(const void*, std::size_t) noexcept                 = 0;
    virtual digest_type digest() const noexcept                            = 0;
    virtual bool verify(const digest_type&) noexcept                       = 0;
    virtual bool verify(const void*, size_t, const void*, size_t) noexcept = 0;
    virtual bool
    hash_verify(const void*, size_t, const void*, size_t) noexcept = 0;
};
#else

class CertProxy
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class CertProxy_Mock{
    public:
        CertIdent ident_{"name", "path"};
        fun::vector<std::uint8_t> data_{};

        MOCK_METHOD((const CertIdent&), ident, (), (const, noexcept));
        MOCK_METHOD((const fun::vector<std::uint8_t>&), cert8, (), (const, noexcept));

        CertProxy_Mock(){
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, ident()).WillByDefault(ReturnRef(ident_));
            ON_CALL(*this, cert8()).WillByDefault(ReturnRef(data_));
        }
    };

#pragma GCC diagnostic pop

    using CertProxy_NiceMock = ::testing::NiceMock<CertProxy_Mock>;
    using CertProxy_MockPtr  = std::unique_ptr<CertProxy_NiceMock>;
    static CertProxy_MockPtr CertProxy_mock;

    static void make_mock()
    {
        if(not CertProxy_mock) {
            CertProxy_mock = std::make_unique<CertProxy_NiceMock>();
        }
    }

    static CertProxy_Mock& mock() { return *CertProxy_mock; }

public:
    explicit CertProxy(CertIdent&&) noexcept {
        make_mock();
    }

    explicit CertProxy(CertIdent&&, const void*, std::size_t) noexcept {
        make_mock();
    }

public:
    using cert8_type  = fun::vector<std::uint8_t>;
    using digest_type = fun::vector<std::uint8_t>;

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    virtual ~CertProxy() = default;

    const CertIdent& ident() const& noexcept { return mock().ident(); }

    const cert8_type& cert8() const& noexcept
    {
        return mock().cert8();
    }

    virtual bool init() noexcept                                           = 0;
    virtual bool fini() noexcept                                           = 0;
    virtual bool update(const void*, std::size_t) noexcept                 = 0;
    virtual digest_type digest() const noexcept                            = 0;
    virtual bool verify(const digest_type&) noexcept                       = 0;
    virtual bool verify(const void*, size_t, const void*, size_t) noexcept = 0;
    virtual bool
    hash_verify(const void*, size_t, const void*, size_t) noexcept = 0;
};
#endif

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_
