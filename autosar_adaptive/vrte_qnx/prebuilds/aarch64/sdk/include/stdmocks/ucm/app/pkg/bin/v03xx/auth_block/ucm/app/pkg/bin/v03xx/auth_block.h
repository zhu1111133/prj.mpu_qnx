//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v03xx/auth_block.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__AUTH_BLOCK_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__AUTH_BLOCK_H_

#include "ucm/lib/fun/cpputils.h"
#include "ucm/app/pkg/bin/context.h"
#include "ucm/lib/pkg/bin/auth_block.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class AuthBlock
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief AuthBlock implementation.

class AuthBlock final : public lib::pkg::bin::AuthBlock
{
    using Base = lib::pkg::bin::AuthBlock;

protected:
    constexpr static size_t consteval_sigsize       = 100U;
    constexpr static size_t consteval_crcsize       = 32U;
    constexpr static uint16_t consteval_certsize    = 618U;
    constexpr static uint16_t consteval_block_htype = 0x02FCU;
    constexpr static uint16_t consteval_block_ssize = 256U;
    constexpr static uint64_t consteval_sec_padding = 0U;
    constexpr static uint32_t consteval_vendor_tag  = 0U;
    constexpr static size_t consteval_maxhashsize   = 64U;

protected:
    using ErrorValue      = lib::pkg::bin::ErrorValue;
    using Context_Ptr     = std::shared_ptr<Context>;
    using hash_buff_t     = std::array<std::uint8_t, consteval_maxhashsize>;
    using hash_buff_crc_t = std::array<std::uint8_t, consteval_crcsize>;
    using hash_buff_sig_t = std::array<std::uint8_t, consteval_sigsize>;

public:
    struct secdata
    {
        uint8_t authsig[consteval_sigsize];
        uint8_t cert[consteval_certsize];
    } __attribute__((packed));

    /// @brief A packed structure representing the version specific part of the
    /// authentication tag without security data.
    struct Fields
    {
        uint16_t bht_;  ///< Block hash type
        uint16_t bss_;  ///< Block signature size
        uint32_t crc_;
        uint32_t pad_;
        uint64_t sdp_;                           ///< Security data padding
        uint8_t bithash[consteval_maxhashsize];  ///< Hash info
        secdata sec_;
    } __attribute__((packed));

    /// @brief Returns the size of the associated Fields.
    ///
    /// @return sizeof(Fields)
    ///
    constexpr static size_t fields_size() noexcept;

    /// @brief Recursively returns the size of the associated Fields.
    ///
    /// @return fields_size() + Base::fixed_size()
    ///
    constexpr static size_t fixed_size() noexcept;

    /// @brief Returns the size of the non-fixed length data.
    ///
    /// @return The method always returns '0'
    ///
    constexpr static size_t float_size() noexcept;

    /// @brief Returns the total size of the block.
    ///
    /// @return fixed_size() + float_size()
    ///
    constexpr static size_t total_size() noexcept;

    /// @brief Create an authentication tag for format.
    ///
    /// Construct an authentication tag for vendor=0x000 and format=0x01xx.
    ///
    /// @param[in] format The container format version.
    /// @returns A constructed authentication tag.
    /// @throws std::runtime_error if no mapping is possible.
    ///
    static lib::fun::Result<AuthBlock, lib::err::Error>
    create(Context_Ptr, Buffer&, uint32_t) noexcept
    {
        using Result = lib::fun::Result<AuthBlock, lib::err::Error>;
        return pop<Result&&>();
    }

    explicit AuthBlock(Context_Ptr, Buffer& tb, Base::Fields* bfields, Fields*,
                       uint32_t) noexcept
        : Base(tb, bfields)
    {}

    AuthBlock(AuthBlock&&)      = default;
    AuthBlock(AuthBlock const&) = delete;

    AuthBlock& operator=(AuthBlock&&)      = delete;
    AuthBlock& operator=(AuthBlock const&) = delete;

    virtual ~AuthBlock() = default;

    uint16_t field_htype() const noexcept { return pop<uint16_t>(); }
    uint16_t field_ssize() const noexcept { return pop<uint16_t>(); }
    uint64_t field_sdpad() const noexcept { return pop<uint64_t>(); }

    //**************************************************************************
    // The methods below are declared in the lib::pkg::bin::Block class
    //**************************************************************************

    /// @brief Check if the Block loading into the buffer is complete.
    ///
    /// @return true,  if the Block is logically complete.
    /// @return false, if there is not enough data in the Buffer, to form a
    /// logically complete block.
    ///
    /// @note This class implementation returns true only if the buffer current
    /// size is equal to the Fields::tags_ member.
    ///
    /// @test The metrue only if the buffer current
    /// size is equal to the Fields::tags_ member.
    ///
    bool ready() const noexcept override { return pop<bool>(); }

    /// @brief Verify the integrity of the buffer.
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::kSuccess.
    ///
    lib::err::Error verify() noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Verify the integrity of the fixed part of the block
    /// (i.e. the header).
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::kSuccess.
    ///
    lib::err::Error fixed_verify() noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Reset the block to an initial state.
    ///
    /// @param[in] alloc Re-allocate any structures mapped on the buffer.
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::kSuccess.
    ///
    /// @note This class implementation merely resets the underlying buffer
    /// and returns Error{ErrorValue::kSuccess}.
    ///
    virtual lib::err::Error reset(bool) noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Perform a network to host byte order conversion of the block.
    ///
    virtual void ntoh_virt() noexcept override {}

    /// @brief Perform a host to network byte order conversion of the block.
    ///
    virtual void hton_virt() noexcept override {}

    /// @brief Return the size of the block preamble.
    ///
    virtual std::size_t blk_fixed_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the maximum data size of the block.
    ///
    virtual std::size_t blk_float_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the maximum total size of the block.
    ///
    virtual std::size_t blk_total_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the computed data size of the block.
    ///
    virtual std::size_t fld_float_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the BIT hash from Auth block
    /// @returns OldError.
    /// @param[in] hash buffer reference.
    ///
    void fetch_BIT_hash(uint8_t*) {}

    //**************************************************************************
    // The methods above are declared in the lib::pkg::bin::Block class
    //**************************************************************************

protected:
    static Fields* mapcur(Buffer&) { return pop<Fields*>(); }
    static Fields* mapmem(Buffer&) { return pop<Fields*>(); }

    static void ntoh_fields(Fields&) noexcept {}

private:
    lib::err::Error hash_block(hash_buff_t&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error hash_block_crc(hash_buff_crc_t&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error hash_block_sig(hash_buff_sig_t&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error update_crc() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error update_sig() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error verify_self() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error verify_crc() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error verify_sig() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error fixed_verify_self() const noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error set_hashinfo() noexcept { return pop<lib::err::Error>(); }
};

inline constexpr size_t AuthBlock::fields_size() noexcept
{
    return sizeof(Fields);
}

inline constexpr size_t AuthBlock::fixed_size() noexcept
{
    return fields_size() + Base::fixed_size();
}

inline constexpr size_t AuthBlock::float_size() noexcept
{
    return 0;
}

inline constexpr size_t AuthBlock::total_size() noexcept
{
    return fixed_size() + float_size();
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__AUTH_BLOCK_H_
