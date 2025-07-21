// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         src/ucm/vrte/arc/safe_tar.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Arthur Pichlkostner
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_arc

#ifndef UCM_AAP_PROCESSING__VRTE_UCM_VRTE_ARC__SAFE_TAR_H_
#define UCM_AAP_PROCESSING__VRTE_UCM_VRTE_ARC__SAFE_TAR_H_

#include "ucm/lib/arc/archive.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/tar/safe_tar.h"
#include "ucm/lib/utl/posix_fio.h"

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_vrte_arc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace arc {

/// @brief Archive service interface implementation
class SafeTar final : public lib::arc::Archive
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_Vrte_Arc_Tar, Simple);
#endif

public:
    ~SafeTar() override = default;
    SafeTar();

    SafeTar(SafeTar const&)            = delete;
    SafeTar(SafeTar&&) noexcept        = delete;
    SafeTar& operator=(SafeTar const&) = delete;
    SafeTar& operator=(SafeTar&&)      = delete;

    /// @brief Open archive
    /// @param [in] None.
    /// @return void.
    bool open(const ucm::lib::fun::string& path) override;

    /// @brief Loop over all items in the archive
    /// @param [in] cb Callback function to be called over all items
    /// @return If the operation was successfull
    bool loop_items(cb_loop_items_t cb) override;

    /// @brief Close archive
    /// @param[in] None.
    /// @return void.
    bool close() override;

    /// @brief Extract archive
    /// @param [in] glob of type ucm::lib::fun::string.
    /// @return void.
    bool extract(ucm::lib::fun::string const&) override;

    size_t size() override;

protected:
    struct tar::ConfPar conf_par_;
    std::unique_ptr<tar::SafeTAR> safe_tar_;
    lib::utl::PosixFIO file_;
    size_t tar_size_;
};

}  // namespace arc
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING__VRTE_UCM_VRTE_ARC__SAFE_TAR_H_
