//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/arteact.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg

#ifndef UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_
#define UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fsm/types.h"
#include "ucm/lib/pkg/types.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/utl/counter_pair.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {

/// @class ArtefactInfo artefact_info.h ucm/lib/pkg/artefact_info.h
/// @ingroup bosch_vrte_ucm_lib_pkg
/// @brief The class represents an Artefact, part of a software package.
///
class Artefact final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, arch_type);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, comp_type);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, file_type);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, root_path);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, swp_state);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, swpseqnum);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, infoseqno);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits4);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits5);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits6);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits7);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits8);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits9);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits10);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits11);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits12);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits13);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, set_limits14);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, wr_limits);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, rx_climits);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, rx_ulimits);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, swp_limits);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, off_limits1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, off_limits2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, off_limits3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_write1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_write2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_write3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_writep1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_writep2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_writep3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_writep4);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_write1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_write2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_write3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_writep1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_writep2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_writep3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_writep4);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_receive1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_receive2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_receive3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_receive4);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, may_receive5);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_receive1);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_receive2);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_receive3);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_receive4);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, did_receive5);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, rx_creceive);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, rx_ureceive);
    FRIEND_TEST(Test__ucm_lib_pkg__Artefact, swp_receive);
#endif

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

    /// @brief Get the Artefact type
    ArtefactType file_type() const noexcept;

    /// @brief Get the target root path for the Artefact.
    const fun::string& root_path() const noexcept;

    /// @brief Get the current SWP State for the Artefact.
    const fsm::SWPState& swp_state() const noexcept;

    /// @brief Get the sequence number of the Artefact in the package.
    swp_artseq_t swpseqnum() const noexcept;

    /// @brief Get the sequence number of the related InfoArtefact.
    swp_artseq_t infoseqno() const noexcept;

    /// @brief Access the write counters for the Artefact.
    const DataConters& wr_limits() const noexcept;

    /// @brief Access the compressed receive counters for the Artefact.
    const DataConters& rx_climits() const noexcept;

    /// @brief Access the uncompressed receive counters for the Artefact.
    const DataConters& rx_ulimits() const noexcept;

    /// @brief Access the SWP receive counters for the Artefact.
    const DataConters& swp_limits() const noexcept;

    /// @brief Access the the Artefact write offsets limits.
    const OfftLimits& off_limits() const noexcept;

    /// @brief Set the Artefact type
    void set_file_type(ArtefactType value) noexcept;

    /// @brief Set the sequence number of the artefact int he package
    void set_swpseqnum(swp_artseq_t value) noexcept;

    /// @brief Set the sequence number of the artefact int he package
    void set_infoseqno(swp_artseq_t value) noexcept;

    /// @brief Set the target root path for the Artefact.
    void set_root_path(fun::string&& rpath) noexcept;

    // clang-format off
    /// @brief Set the maximum values for the write counters.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_wr_limits(T bytes, U blocks) noexcept
    // clang-format on
    {
        return set_limits(wr_limits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Set the maximum values for the compressed receive counters.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_rx_climits(T bytes, U blocks) noexcept
    // clang-format on
    {
        return set_limits(rx_climits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Set the maximum values for the un-compressed receive counters.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_rx_ulimits(T bytes, U blocks) noexcept
    // clang-format on
    {
        return set_limits(rx_ulimits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Set the maximum values for the SWP receive counters.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_swp_limits(T bytes, U blocks) noexcept
    // clang-format on
    {
        return set_limits(swp_limits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Set the write offset limits.
    /// @note The values are sanitized and if incorrect might be adjusted.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool set_off_limits(T vmin, U  vmax) noexcept
    // clang-format on
    {
        if (not OfftLimits::is_sane(vmin, vmin, vmax)) {
            return false;
        }
        off_limits_.vmin(vmin);
        off_limits_.cval(vmin);
        off_limits_.vmax(vmax);
        return true;
    }

    // clang-format off
    /// @brief Check if this artefact may write data to target device.
    /// @note The check is done against wr_limits_
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool may_write(T octets) const noexcept
    // clang-format on
    {
        if (fun::lt(octets, 0)) {
            return false;
        }

        if (not wr_limits_.cur_bytes_pp_check(octets)) {
            return false;
        }

        return true;
    }

    // clang-format off
    /// @brief Check if this artefact may write data to target device.
    /// @note The check is done against wr_limits_ and off_limits_
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value , bool> = true>
    bool may_writep(T octets) const noexcept
    // clang-format on
    {
        if (fun::lt(octets, 0)) {
            return false;
        }

        if (not off_limits_.cval_pp_check(octets)) {
            return false;
        }

        if (not wr_limits_.cur_bytes_pp_check(octets)) {
            return false;
        }

        return true;
    }

    // clang-format off
    /// @brief Check if this artefact may write data to target device.
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool did_write(T octets) noexcept
    // clang-format on
    {
        if (fun::lt(octets, 0)) {
            return false;
        }

        return wr_limits_.cur_bytes_pp(octets);
    }

    // clang-format off
    /// @brief Check if this artefact may write data to target device.
    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    bool did_writep(T octets) noexcept
    // clang-format on
    {
        if (fun::lt(octets, 0)) {
            return false;
        }

        auto ocval{off_limits_.cval()};
        if (not off_limits_.cval_pp_safe(octets)) {
            return false;
        }

        if (not wr_limits_.cur_bytes_pp(octets)) {
            off_limits_.cval(ocval);
            return false;
        }

        return true;
    }

    // clang-format off
    /// @brief Check if this artefact may receive compressed data.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_rx_creceive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return may_receive(rx_climits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Update Artefact that it has received compressed data
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_rx_creceive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return did_receive(rx_climits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Check if this artefact may receive uncompressed data.
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_rx_ureceive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return may_receive(rx_ulimits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Update Artefact that it has received uncompressed data
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_rx_ureceive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return did_receive(rx_ulimits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Check if this artefact may receive data (TransferData).
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool may_swp_receive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return may_receive(swp_limits_, bytes, blocks);
    }

    // clang-format off
    /// @brief Update Artefact that it has received data (TransferData).
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    bool did_swp_receive(T bytes, U blocks) noexcept
    // clang-format on
    {
        return did_receive(swp_limits_, bytes, blocks);
    }

private:
    /// @brief Absolute root path on the target for the contents.
    /// The value is taken from the mnf::Manifest during the manifest
    /// processing.
    fun::string root_path_{};

    /// @brief The SWP state for this artefact.
    /// The value is determined during the Update process workflow.
    fsm::SWPState swp_state_{};

    /// @brief The sequence number of the artefact in the package.
    /// The value show the sequence number of the Artefact in the SWPackage. It
    /// is set during the SWPackage processing, usually taken from BITable.
    swp_artseq_t swpseqnum_{swp_artseq_invalid};

    /// @brief The sequence number of the associated INFO artefact.
    /// The value show the sequence number of the associated INFO Artefact.
    /// It is taken from the mnf::Manifest during the manifest processing.
    swp_artseq_t infoseqno_{swp_artseq_invalid};

    /// @brief Write counters for the Artefact.
    /// The value holds counters about the writing of the Artefact content
    /// on the target. The limits for the values are taken from the
    // mnf::Manifest during the manifest processing. The current values are
    /// updated during the package processing.
    DataConters wr_limits_{0, 0, 0};

    /// @brief Receive counters for the Artefact (compressed).
    /// The counter holds information about the receiving/reading of the
    /// compressed Artefact. The limits for the values are taken from the
    /// mnf::Manifest during the manifest processing. The current values are
    /// updated during the package processing.
    DataConters rx_climits_{0, 0, 0};

    /// @brief Receive counters for the Artefact (uncompressed).
    /// The counter holds information about the receiving/reading of the
    /// uncompressed Artefact. The limits for the values are taken from the
    /// mnf::Manifest during the manifest processing. The current values are
    /// updated during the package processing.
    DataConters rx_ulimits_{0, 0, 0};

    /// @brief Receive counters for the Artefact (SWP perspective).
    /// The counter holds information about the receiving/reading of the
    /// Artefact as seen in the SWP, i.e. with the associated metadata.
    /// The limits for the values are taken from the BITable of SWP during the
    /// SWPackage processing. The current values are updated during the SWP
    /// package processing.
    DataConters swp_limits_{0, 0, 0};

    /// @brief Write location limits.
    /// The counter holds information about the location of the data written so
    /// far to the target. The limits for the values are set before the target
    /// writing (i.e. processing) starts. The current values are updated during
    /// the target writing (i.e. processing).
    OfftLimits off_limits_{0, 0, 0};

    /// @brief File type of the Artefact.
    /// The value is taken from the mnf::Manifest during the manifest
    /// processing and is used the package processing.
    ArtefactType file_type_{ArtefactType::kInvalid};

private:
    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    // clang-format on
    static bool set_limits(DataConters& dc, T bytes, U blocks) noexcept
    {
        if (fun::lt(bytes, 0) or fun::lt(blocks, 0)) {
            return false;
        }

        bool may_bytes{dc.max_bytes_check(bytes)};
        bool may_blocks{dc.max_blocks_check(blocks)};

        if (not may_bytes or not may_blocks) {
            return false;
        }

        static_cast<void>(dc.max_bytes(bytes));
        static_cast<void>(dc.max_blocks(blocks));

        return true;
    }

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    static bool may_receive(DataConters& dc, T bytes, U blocks) noexcept
    // clang-format on
    {
        if (fun::lt(bytes, 0) or fun::lt(blocks, 0)) {
            return false;
        }

        if (not dc.cur_bytes_pp_check(bytes)) {
            return false;
        }

        if (not dc.cur_blocks_pp_check(blocks)) {
            return false;
        }

        return true;
    }

    // clang-format off
    template<typename T, typename U,
        std::enable_if_t<std::is_integral<T>::value &&
                         std::is_integral<U>::value, bool> = true>
    static bool did_receive(DataConters& dc, T bytes, U blocks) noexcept
    // clang-format on
    {
        if (fun::lt(bytes, 0) or fun::lt(blocks, 0)) {
            return false;
        }

        auto cbytes{dc.cur_bytes()};
        if (not dc.cur_bytes_pp(bytes)) {
            return false;
        }

        if (not dc.cur_blocks_pp(blocks)) {
            static_cast<void>(dc.cur_bytes(cbytes));
            return false;
        }

        return true;
    }
};

inline ArtefactType Artefact::file_type() const noexcept
{
    return file_type_;
}

inline const fun::string& Artefact::root_path() const noexcept
{
    return root_path_;
}

inline const fsm::SWPState& Artefact::swp_state() const noexcept
{
    return swp_state_;
}

inline swp_artseq_t Artefact::swpseqnum() const noexcept
{
    return swpseqnum_;
}

inline swp_artseq_t Artefact::infoseqno() const noexcept
{
    return infoseqno_;
}

inline const Artefact::DataConters& Artefact::wr_limits() const noexcept
{
    return wr_limits_;
}

inline const Artefact::DataConters& Artefact::rx_climits() const noexcept
{
    return rx_climits_;
}

inline const Artefact::DataConters& Artefact::rx_ulimits() const noexcept
{
    return rx_ulimits_;
}

inline const Artefact::DataConters& Artefact::swp_limits() const noexcept
{
    return swp_limits_;
}

inline const Artefact::OfftLimits& Artefact::off_limits() const noexcept
{
    return off_limits_;
}

inline void Artefact::set_file_type(ArtefactType value) noexcept
{
    file_type_ = value;
}

inline void Artefact::set_swpseqnum(swp_artseq_t value) noexcept
{
    swpseqnum_ = value;
}

inline void Artefact::set_infoseqno(swp_artseq_t value) noexcept
{
    infoseqno_ = value;
}

inline void Artefact::set_root_path(fun::string&& rpath) noexcept
{
    root_path_ = std::move(rpath);
}

}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PKG__ARTEFACT_H_
