//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/pkg/bin/context/ucm/app/pkg/bin/context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v01xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_

#include "ucm/lib/buf/model.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/utl/object_locker.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

class Context : public lib::utl::ObjectLocker,
                virtual public ucm::mock::Sequence
{
public:
    using Buffer = lib::buf::Model;

    explicit Context(lib::rte::sec::Service&) {}

    Context(Context&&)      = default;
    Context(Context const&) = delete;

    Context& operator=(Context&&)      = default;
    Context& operator=(Context const&) = delete;

    virtual ~Context() = default;

    virtual Buffer& data_buffer() noexcept = 0;

    virtual Buffer& auth_buffer() noexcept = 0;

    lib::rte::sec::Service& sec_service() noexcept
    {
        return pop<lib::rte::sec::Service&>();
    }

    virtual void update_cert_proxy(lib::rte::sec::CertIdent&&, const void*,
                                   std::size_t) noexcept
    {}

    lib::rte::sec::CertProxy* get_cert_proxy() const noexcept
    {
        return pop<lib::rte::sec::CertProxy*>();
    }

    std::unique_ptr<lib::rte::sec::HashProxy>
    get_hash_proxy(lib::rte::sec::HashIdent&) noexcept
    {

        return pop<std::unique_ptr<lib::rte::sec::HashProxy>>();
    }
};

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CONTEXT_H_
