//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/swpackage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg

#ifndef UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_
#define UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/types.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/pkg/artefact.h"
#include "ucm/lib/utl/fs/root_path.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {

/// @class SwPackage swpackage_info.h ucm/lib/pkg/swpackage_info.h
/// @ingroup bosch_vrte_ucm_lib_pkg
/// @brief The class represents a SwPackage
///
class SwPackage final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, ctor);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, artefact);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, const_artefact);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_artefact_ko1);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_artefact_ko2);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_artefact_ok);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_manifest_ko1);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_manifest_ko2);
    FRIEND_TEST(Test__ucm_lib_pkg__SwPackage, process_manifest_ok);
#endif

public:
    using ArtefactsList = fun::vector<Artefact>;

    explicit SwPackage() = default;

    SwPackage(SwPackage&&)      = delete;
    SwPackage(const SwPackage&) = delete;

    SwPackage& operator=(SwPackage&&)      = delete;
    SwPackage& operator=(const SwPackage&) = delete;

    ~SwPackage() = default;

    /// @brief Get the path to the binary SWP file.
    const fun::string& swp_file() const noexcept;

    /// @brief Set the path of the binary SWP file.
    void set_swp_file(fun::string&& file) noexcept;

    /// @brief Get the associated with the package manifest.
    const mnf::Manifest& manifest() const noexcept;

    /// @brief Set the associated with the package manifest.
    void set_manifest(mnf::Manifest&& manifest) noexcept;

    /// @brief Get the number of artefacts in this package
    swp_artseq_t art_number() const noexcept;

    /// @brief Get the Artefact archiving type
    ActivationType act_method() const noexcept;

    Artefact* artefact(swp_artseq_t seq) & noexcept;

    const Artefact* artefact(swp_artseq_t seq) const & noexcept;

    lib::err::Error process_manifest() noexcept;

private:
    fun::string swp_file_{};
    swp_artseq_t art_number_{swp_artseq_invalid};
    mnf::Manifest manifest_{};
    ArtefactsList art_list_{};
    ActivationType act_method_{ActivationType::kInvalid};

private:
    lib::err::Error
    process_artefact(const pkg::mnf::Artefact& artefact) noexcept;
};

inline const fun::string& SwPackage::swp_file() const noexcept
{
    return swp_file_;
}

inline void SwPackage::set_swp_file(fun::string&& file) noexcept
{
    swp_file_ = std::move(file);
}

inline const mnf::Manifest& SwPackage::manifest() const noexcept
{
    return manifest_;
}

inline void SwPackage::set_manifest(mnf::Manifest&& manifest) noexcept
{
    manifest_ = std::move(manifest);
}

inline swp_artseq_t SwPackage::art_number() const noexcept
{
    return art_number_;
}

inline ActivationType SwPackage::act_method() const noexcept
{
    return act_method_;
}

}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_
