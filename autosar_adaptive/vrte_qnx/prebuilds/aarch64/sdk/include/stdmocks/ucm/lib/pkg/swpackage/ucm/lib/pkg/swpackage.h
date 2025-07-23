//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/swpackage/ucm/lib/pkg/swpackage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg

#ifndef UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_
#define UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/types.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/pkg/artefact.h"
#include "ucm/lib/utl/fs/root_path.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {

class SwPackage final : virtual protected ucm::mock::Sequence
{
public:
    using ArtefactsList = fun::vector<Artefact>;

    explicit SwPackage() = default;

    SwPackage(SwPackage&&)      = delete;
    SwPackage(const SwPackage&) = delete;

    SwPackage& operator=(SwPackage&&)      = delete;
    SwPackage& operator=(const SwPackage&) = delete;

    ~SwPackage() = default;

    const fun::string& swp_file() const noexcept
    { return pop<const fun::string&>(); }

    void set_swp_file(fun::string&&) noexcept {}

    const mnf::Manifest& manifest() const noexcept
    { return pop<const mnf::Manifest&>(); }

    void set_manifest(mnf::Manifest&&) noexcept {}

    swp_artseq_t art_number() const noexcept
    { return pop<swp_artseq_t>(); }

    ActivationType act_method() const noexcept
    { return pop<ActivationType>(); }

    Artefact* artefact(swp_artseq_t) & noexcept
    { return pop<Artefact*>(); }

    const Artefact* artefact(swp_artseq_t) const & noexcept
    { return pop<const Artefact*>(); }

    lib::err::Error process_manifest() noexcept
    { return pop<lib::err::Error>(); }
};

}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PKG__SWPACKAGE_H_
