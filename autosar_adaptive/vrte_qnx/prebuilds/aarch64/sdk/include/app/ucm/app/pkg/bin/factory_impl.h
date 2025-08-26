//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/factory_impl.h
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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/buf/array.h"
#include "ucm/app/pkg/bin/types.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/pkg/bin/factory.h"
#include "ucm/app/pkg/bin/ctx_cache.h"
#include "ucm/app/pkg/bin/v03xx/bitable.h"
/// @addtogroup bosch_vrte_ucm_app_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

/// @class FactoryImpl
/// @ingroup bosch_vrte_ucm_app_pkg_bin
/// @brief Factory implementation.

class FactoryImpl final : public lib::pkg::bin::Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_pkg_bin_factory_impl, CTor);
    FRIEND_TEST(Test_ucm_app_pkg_bin_factory_impl, is_supported);
    FRIEND_TEST(Test_ucm_app_pkg_bin_factory_impl, swp_process);
    FRIEND_TEST(Test_ucm_app_pkg_bin_factory_impl, swp_process_2);
#endif

    using Buffer = lib::buf::Model;
    using Handle = lib::pkg::bin::Handle;

public:
    explicit FactoryImpl(lib::rte::sec::Service& sec_service) noexcept;

    FactoryImpl(FactoryImpl&&)      = delete;
    FactoryImpl(FactoryImpl const&) = delete;

    FactoryImpl& operator=(FactoryImpl&&)      = delete;
    FactoryImpl& operator=(FactoryImpl const&) = delete;

    ~FactoryImpl() = default;

    /// @brief Check if the Factory supports given vendor and format.
    ///
    /// @param[in] vendor The vendor tag for the SWP format.
    /// @param[in] format The container format version of the SWP.
    /// @retval true if the vendor/format pair is supported.
    /// @retval false if the vendor/format pair is <b>NOT</b> supported.
    ///
    /// @remark Currently supported vendor/format are: vendor(0x00000000)/
    ///
    bool is_supported(uint32_t vendor, uint32_t format) const noexcept override;

    /// @brief Create a SWP processor for given base AuthTag.
    std::unique_ptr<lib::pkg::bin::SWP_Process> swp_process(
        id_type id, const lib::pkg::bin::AuthBlock& ablock,
        const ucm::lib::fun::string& outdir,
        lib::upd::SWPackage::PackageBlockFiles&& swpfiles) noexcept override;

private:
    CtxCache ctx_cache_;

    std::unique_ptr<lib::pkg::bin::SWP_Process>
    swp_process_0306(id_type id, const lib::pkg::bin::AuthBlock&,
                     const ucm::lib::fun::string& outdir,
                     lib::upd::SWPackage::PackageBlockFiles&& swpfiles);
};

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__FACTORY_IMPL_H_
