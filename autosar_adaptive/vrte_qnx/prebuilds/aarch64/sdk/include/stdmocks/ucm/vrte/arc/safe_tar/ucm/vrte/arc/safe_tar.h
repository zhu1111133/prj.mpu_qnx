//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/arc/safe_tar/ucm/vrte/arc/safe_tar.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_SAFE_TAR_H_
#define UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_SAFE_TAR_H_

#include "ucm/lib/arc/archive.h"

#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace arc {

class SafeTar final : public lib::arc::Archive, protected virtual mock::Sequence
{
public:
    ~SafeTar() override{};
    SafeTar() = default;

    SafeTar(SafeTar const&)            = delete;
    SafeTar(SafeTar&&) noexcept        = delete;
    SafeTar& operator=(SafeTar const&) = delete;
    SafeTar& operator=(SafeTar&&)      = delete;

    /// @brief Open archive
    /// @param [in] None.
    /// @return void.
    bool open(const ucm::lib::fun::string&) override { return pop<bool>(); }

    /// @brief Loop over all items in the archive
    /// @param [in] cb Callback function to be called over all items
    /// @return If the operation was successfull
    bool loop_items(cb_loop_items_t) override { return pop<bool>(); }

    /// @brief Close archive
    /// @param[in] None.
    /// @return void.
    bool close() override { return pop<bool>(); }

    /// @brief Extract archive
    /// @param [in] glob of type ucm::lib::fun::string.
    /// @return void.
    bool extract(ucm::lib::fun::string const&) override { return pop<bool>(); }

    size_t size() override { return 0; }
};

}  // namespace arc
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_SAFE_TAR_H_
