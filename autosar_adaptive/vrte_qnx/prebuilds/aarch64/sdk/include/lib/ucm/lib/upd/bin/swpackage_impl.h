//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/bin/swpackage_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/pkg/bin/service.h"
#include "ucm/lib/pkg/mnf/service.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"

/// @defgroup bosch_vrte_ucm_lib_upd_bin__SWPackageImpl Binary software package handling
/// @ingroup bosch_vrte_ucm_lib_upd_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
namespace bin {

class SWPackageImpl : public lib::upd::SWPackage
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd_bin__SWPackageImpl, CTor);
    FRIEND_TEST(Test__ucm_lib_upd_bin__SWPackageImpl, swp_verify);
    FRIEND_TEST(Test__ucm_lib_upd_bin__SWPackageImpl, swp_extract);
    FRIEND_TEST(Test__ucm_lib_upd_bin__SWPackageImpl, swp_reload);
#endif

public:
    explicit SWPackageImpl(id_type id, const fun::string& outpath,
                           PackageBlockFiles&& swpfiles, size_t pkg_sz,
                           pkg::bin::Service& pkg_bin_service,
                           pkg::mnf::Service& pkg_mnf_service) noexcept;

    SWPackageImpl(SWPackageImpl&&)      = delete;
    SWPackageImpl(SWPackageImpl const&) = delete;

    SWPackageImpl& operator=(SWPackageImpl&&)      = delete;
    SWPackageImpl& operator=(SWPackageImpl const&) = delete;

    ~SWPackageImpl() override = default;

    /// @brief Verifies the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error swp_verify() noexcept override;

    /// @brief Verifies a specific block in the software package.
    /// @param id The ID of the block to be verified.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error swp_verify_block(BlockId id) noexcept override;

    /// @brief Extracts the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error swp_extract() noexcept override;

    /// @brief Reloads an already processes the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error swp_reload() noexcept override;

    /// @brief Extracts a specific block from the software package.
    /// @param id The ID of the block to be extracted.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error swp_extract_block(BlockId id) noexcept override;

    /// @brief Creates a processor for the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error make_processor() noexcept override;

    lib::err::Error swp_get_artefacts() noexcept override;

    SWPackage::ManifestResult load_manifest() noexcept override;

private:
    pkg::bin::Service& pkg_bin_service_;
    pkg::mnf::Service& pkg_mnf_service_;
    id_type id_{};
};

}  // namespace bin
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_
