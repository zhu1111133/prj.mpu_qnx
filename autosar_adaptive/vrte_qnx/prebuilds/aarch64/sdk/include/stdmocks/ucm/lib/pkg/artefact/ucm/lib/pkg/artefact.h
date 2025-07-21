//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/arteact/ucm/lib/pkg/arteact.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg

#ifndef UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_
#define UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/fsm/types.h"
#include "ucm/lib/pkg/types.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/utl/counter_pair.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {

class Artefact final : virtual protected ucm::mock::Sequence
{
public:
    using State       = fsm::SWPState;
    using OfftLimits  = utl::SafeValue<swp_offset_t>;
    using DataConters = utl::CounterPair<swp_offset_t>;

    explicit Artefact() = default;

    Artefact(Artefact&&) noexcept = default;
    Artefact(const Artefact&)     = delete;

    Artefact& operator=(Artefact&&)      = delete;
    Artefact& operator=(const Artefact&) = delete;

    ~Artefact() = default;

    ArtefactType file_type() const noexcept { return pop<ArtefactType>(); }

    const fun::string& root_path() const noexcept
    {
        return pop<const fun::string&>();
    }

    const fsm::SWPState& swp_state() const noexcept
    {
        return pop<const fsm::SWPState&>();
    }

    swp_artseq_t swpseqnum() const noexcept { return pop<swp_artseq_t>(); }

    swp_artseq_t infoseqno() const noexcept { return pop<swp_artseq_t>(); }

    const DataConters& wr_limits() const noexcept
    {
        return pop<const DataConters&>();
    }

    const DataConters& rx_climits() const noexcept
    {
        return pop<const DataConters&>();
    }

    const DataConters& rx_ulimits() const noexcept
    {
        return pop<const DataConters&>();
    }

    const DataConters& swp_limits() const noexcept
    {
        return pop<const DataConters&>();
    }

    const DataConters& off_limits() const noexcept
    {
        return pop<const DataConters&>();
    }

    void set_file_type(ArtefactType) noexcept {}

    void set_swpseqnum(swp_artseq_t) noexcept {}

    void set_infoseqno(swp_artseq_t) noexcept {}

    void set_root_path(fun::string&&) noexcept {}

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_wr_limits(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_rx_climits(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_rx_ulimits(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_swp_limits(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_off_limits(T vmin, U  vmax) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool may_write(T octets) const noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value , bool> = true>
    bool may_writep(T octets) const noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool did_write(T octets) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool did_writep(T octets) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_rx_creceive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_rx_creceive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_rx_ureceive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_rx_ureceive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_swp_receive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_swp_receive(T, U) noexcept
    { return pop<bool>(); }
    // clang-format on
};

}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_
