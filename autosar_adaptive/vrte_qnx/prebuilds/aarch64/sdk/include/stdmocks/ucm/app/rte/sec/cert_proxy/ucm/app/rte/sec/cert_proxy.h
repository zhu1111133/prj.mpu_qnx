//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/app/rte/sec/cert_proxy/ucm/app/rte/sec/cert_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/cert_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

class CertProxy final : public lib::rte::sec::CertProxy,
                        virtual protected ucm::mock::Sequence
{
    using Base = lib::rte::sec::CertProxy;

public:
    explicit CertProxy(lib::rte::sec::CertIdent&& ident) noexcept
        : Base(std::move(ident))
    {}

    explicit CertProxy(lib::rte::sec::CertIdent&& ident, const void* data,
                       std::size_t size) noexcept
        : Base(std::move(ident), data, size)
    {}

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    ~CertProxy() = default;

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

    bool hash_verify(const void*, size_t, const void*, size_t) noexcept override
    {
        return pop<bool>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_
