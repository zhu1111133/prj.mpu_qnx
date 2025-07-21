//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH.  All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorised copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/pkg/bin/context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/buf/model.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/rte/sec/hash_proxy.h"
/// @addtogroup bosch_vrte_ucm_app_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

/// @class Context
/// @ingroup bosch_vrte_ucm_app_pkg_bin
/// @brief Context implementation.

class Context : public lib::utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin__context, TEST__Ctor);
    FRIEND_TEST(Test__ucm_app_pkg_bin__context, TEST__Getters);
#endif

public:
    using Buffer = lib::buf::Model;

    explicit Context(lib::rte::sec::Service& sec_service)
        : lib::utl::ObjectLocker{}, sec_service_{sec_service}
    {}

    Context(Context&&)      = delete;
    Context(Context const&) = delete;

    Context& operator=(Context&&)      = delete;
    Context& operator=(Context const&) = delete;

    virtual ~Context() = default;

    /// @brief Return a reference to the Block buffer.
    virtual Buffer& data_buffer() noexcept = 0;

    /// @brief Return a reference to the authentication tag buffer.
    virtual Buffer& auth_buffer() noexcept = 0;

    lib::rte::sec::Service& sec_service() noexcept;

    virtual void update_cert_proxy(lib::rte::sec::CertIdent&& ident,
                                   const void* data, std::size_t size) noexcept
    {
        auto factory{sec_service_.get_cert_factory(ident)};
        sec_cert_proxy_.reset(nullptr);
        sec_cert_proxy_ = factory->create(ident, data, size);
    }

    lib::rte::sec::CertProxy* get_cert_proxy() const noexcept
    {
        if (sec_cert_proxy_) {
            return sec_cert_proxy_.get();
        }
        return nullptr;
    }

    std::unique_ptr<lib::rte::sec::HashProxy>
    get_hash_proxy(lib::rte::sec::HashIdent& ident) noexcept
    {
        auto hfactory{sec_service_.get_hash_factory(ident)};
        if (hfactory) {
            return hfactory->create_proxy(ident);
        }
        return nullptr;
    }

protected:
    lib::rte::sec::Service& sec_service_;

private:
    std::unique_ptr<lib::rte::sec::CertProxy> sec_cert_proxy_{};
    std::unique_ptr<lib::rte::sec::HashProxy> sec_hash_proxy_{};
};

inline lib::rte::sec::Service& Context::sec_service() noexcept
{
    return sec_service_;
}
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_
