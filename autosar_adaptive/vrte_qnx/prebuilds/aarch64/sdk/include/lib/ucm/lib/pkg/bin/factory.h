//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/bin/factory.h
/// @brief        Base class for binary SWP process/compose factories.
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/pkg/bin/handle.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/upd/swpackage.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

/// @class Factory factory.h ucm/lib/pkg/bin/factory.h
/// @ingroup bosch_vrte_ucm_lib_pkg_bin
/// @brief Base class for constructing a SWP processor/composer.
///
class Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_pkg_bin__Factory, TEST__CTor);
#endif

public:
    explicit Factory(rte::sec::Service& sec_service) noexcept;

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Factory(Factory&&)      = default;
    Factory(Factory const&) = delete;

    Factory& operator=(Factory&&)      = delete;
    Factory& operator=(Factory const&) = delete;

    virtual ~Factory() = default;

    /// @brief Check if the Factory supports given vendor and format.
    ///
    /// @param[in] vendor The vendor tag for the SWP format.
    /// @param[in] format The container format version of the SWP.
    /// @retval true if the vendor/format pair is supported.
    /// @retval false if the vendor/format pair is <b>NOT</b> supported.
    ///
    virtual bool
    is_supported(uint32_t vendor, uint32_t format) const noexcept = 0;

    /// @brief Create a SWP processor for given base AuthTag.
    virtual std::unique_ptr<SWP_Process>
    swp_process(id_type id, const AuthBlock&, const fun::string&,
                SWP_Process::PackageBlockFiles&& swpfiles) noexcept = 0;

protected:
    rte::sec::Service& sec_service_;
};

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_
