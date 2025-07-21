//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/model/artefact.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Artefact
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models Artefact manifest table
class Artefact
{

public:
    using UpdateType       = UPDFlatBuffer::UpdateTypeEnum;
    using ArtefactTypeEnum = UPDFlatBuffer::ArtefactTypeEnum;

    explicit Artefact(const UPDFlatBuffer::Artefact& art) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Artefact(Artefact&&)      = default;
    Artefact(const Artefact&) = delete;

    Artefact& operator=(Artefact&&)      = delete;
    Artefact& operator=(const Artefact&) = delete;

    ~Artefact() = default;

    /// @brief Artefact name
    /// @return name string
    fun::string_view name() const noexcept;

    /// @brief Artefact installation root path
    /// @return root path string
    fun::string_view root_path() const noexcept;

    /// @brief Artefact compressed size
    /// @return size
    std::size_t compressed_size() const noexcept;

    /// @brief Artefact uncompressed size
    /// @return size
    std::size_t uncompressed_size() const noexcept;

    /// @brief Get the UID of the root path
    /// @return UID of the root path
    uint32_t rootPathUID() const noexcept;

    /// @brief Get the GID of the root path
    /// @return GID of the root path
    uint32_t rootPathGID() const noexcept;

    ArtefactTypeEnum artefact_type() const noexcept;

    bool is_checksum_artefact() const noexcept;

    lib::err::Error parse() const noexcept;

    lib::fun::string get_params(bool is_streaming) const noexcept;

private:
    const UPDFlatBuffer::Artefact& art_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_
