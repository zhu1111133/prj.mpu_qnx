//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_PROXY_H_

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

#include "ucm/mock/sequence.h"

#include "ucm/lib/rte/sec/cert_ident.h"
#include "ucm/lib/rte/sec/cert_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

class CertProxy final
    : public lib::rte::sec::CertProxy
    , virtual protected ucm::mock::Sequence
{
private:
    using Base = lib::rte::sec::CertProxy;

    explicit CertProxy(lib::rte::sec::CertIdent&& ident) noexcept
        : Base(std::move(ident))
    {}

    explicit CertProxy(lib::rte::sec::CertIdent&& ident, const void* data,
                       std::size_t size) noexcept
        : Base(std::move(ident), data, size)
    {}

public:
    using cert_proxy_result_t =
        lib::fun::Result<std::unique_ptr<CertProxy>, lib::err::Error>;

    static cert_proxy_result_t create(lib::rte::sec::CertIdent&& ident) noexcept
    {
        bool ret_value{pop<bool>()};
        if (ret_value) {
            return cert_proxy_result_t::FromValue(
                new CertProxy(std::move(ident)));
        }
        return cert_proxy_result_t::FromError(
            lib::err::Error{lib::err::UCMCode::kFailure});
    }
    static cert_proxy_result_t
    create(lib::rte::sec::CertIdent&& ident, const void* data,
           std::size_t size) noexcept
    {
        bool ret_value{pop<bool>()};
        if (ret_value) {
            return cert_proxy_result_t::FromValue(
                new CertProxy(std::move(ident), data, size));
        }
        return cert_proxy_result_t::FromError(
            lib::err::Error{lib::err::UCMCode::kFailure});
    }

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    virtual ~CertProxy() = default;

    bool init() noexcept override { return pop<bool>(); }

    bool fini() noexcept override { return pop<bool>(); }

    bool update(const void*, std::size_t) noexcept override
    {
        return pop<bool>();
    }

    digest_type digest() const noexcept override { return pop<digest_type>(); }

    bool verify(const digest_type&) noexcept override { return pop<bool>(); }

    bool verify(const void*, size_t, const void*, size_t) noexcept override
    {
        return pop<bool>();
    }

    bool load_verifier() noexcept { return pop<bool>(); }

    bool hash_verify(const void*, size_t, const void*, size_t) noexcept override
    {
        return pop<bool>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_LIB_RTE_SEC__CERT_PROXY_H_
