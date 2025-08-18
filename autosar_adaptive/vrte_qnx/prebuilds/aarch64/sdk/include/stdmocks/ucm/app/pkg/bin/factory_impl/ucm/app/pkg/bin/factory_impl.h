//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/app/pkg/bin/factory_impl/ucm/app/pkg/bin/factory_impl.h
/// @brief        Implementation of factory for SWP process/compose objects.
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__FACTORY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__FACTORY_IMPL_H_

#include <array>
#include <algorithm>

#include "ucm/lib/buf/array.h"
#include "ucm/app/pkg/bin/types.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/pkg/bin/factory.h"
#include "ucm/app/pkg/bin/ctx_cache.h"
#include "ucm/app/pkg/bin/v03xx/bitable.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

class FactoryImpl final : public lib::pkg::bin::Factory
{
    using Buffer = lib::buf::Model;
    using Handle = lib::pkg::bin::Handle;

public:
    explicit FactoryImpl(lib::rte::sec::Service& sec_service)
        : lib::pkg::bin::Factory(sec_service)
    {}

    FactoryImpl(FactoryImpl&&)      = delete;
    FactoryImpl(FactoryImpl const&) = delete;

    FactoryImpl& operator=(FactoryImpl&&)      = delete;
    FactoryImpl& operator=(FactoryImpl const&) = delete;

    ~FactoryImpl() override = default;

    bool is_supported(uint32_t, uint32_t) const noexcept override
    {
        return pop<bool>();
    }

    std::unique_ptr<lib::pkg::bin::SWP_Process>
    swp_process(id_type, const lib::pkg::bin::AuthBlock&,
                const lib::fun::string&,
                lib::pkg::bin::SWP_Process::PackageBlockFiles&&) override
    {
        return pop<std::unique_ptr<lib::pkg::bin::SWP_Process>&&>();
    }
};

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__FACTORY_IMPL_H_
