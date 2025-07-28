//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v03xx/data_block.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       vsa8cob
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_

#include <limits>
#include <array>

#include "ucm/lib/buf/model.h"
#include "ucm/lib/utl/file_io.h"

#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/types.h"
#include "ucm/lib/pkg/bin/block.h"

#include "ucm/app/pkg/bin/context.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class DataBlock
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief DataBlock implementation.

class DataBlock : public lib::pkg::bin::Block
{

    constexpr static std::size_t sigsize_value    = 4U;
    constexpr static size_t consteval_sigsize     = 256U;
    constexpr static size_t consteval_crcsize     = 32U;
    constexpr static uint16_t consteval_certsize  = 949U;
    constexpr static size_t consteval_maxhashsize = 64U;

    using Base            = lib::pkg::bin::Block;
    using hash_buff_t     = std::array<std::uint8_t, sigsize_value>;
    using hash_buff_crc_t = std::array<std::uint8_t, consteval_crcsize>;
    using hash_buff_sig_t = std::array<std::uint8_t, consteval_sigsize>;

protected:
    using Buffer        = lib::buf::Model;
    using ErrorValue    = lib::pkg::bin::ErrorValue;
    using Context_Ptr   = std::shared_ptr<Context>;
    using iofile_offset = lib::pkg::bin::iofile_offset;
    using memory_offset = lib::pkg::bin::memory_offset;

public:
    struct secdata
    {
        uint8_t authsig[consteval_sigsize];
        uint8_t cert[consteval_certsize];
        uint8_t certsig[consteval_sigsize];
    } __attribute__((packed));

    struct Fields
    {
        std::uint64_t bsize_;  ///< Block total size
        std::uint32_t group_;  ///< Block group number
        std::uint32_t seqno_;  ///< Block sequence number
        uint32_t crc_;
        uint16_t cflag_;  ///< Compression flag
        uint16_t pad_;
        uint8_t hash[consteval_maxhashsize];
    } __attribute__((packed));

    constexpr static size_t fields_size() noexcept { return sizeof(Fields); }

    constexpr static size_t fixed_size() noexcept
    {
        return Base::fixed_size() + fields_size();
    }

    constexpr static size_t float_size() noexcept
    {
        return total_size() - fixed_size();
    }

    constexpr static size_t total_size() noexcept { return iob_size_max; }

    constexpr static size_t max_size() noexcept { return iob_size_max; }

    static lib::fun::Result<DataBlock, lib::err::Error>
    create(Context_Ptr, Buffer&, uint32_t) noexcept
    {
        return pop<lib::fun::Result<DataBlock, lib::err::Error>&&>();
    }

    explicit DataBlock(Context_Ptr, Buffer& buff, Fields*,
                       const uint32_t) noexcept
        : Base{buff}
    {}

    DataBlock(DataBlock&&)      = default;
    DataBlock(DataBlock const&) = delete;

    DataBlock& operator=(DataBlock&&)      = delete;
    DataBlock& operator=(DataBlock const&) = delete;

    ~DataBlock() = default;

    /// @brief Return the block total size.
    ///
    std::uint64_t field_bsize() const noexcept;

    /// @brief Return the block group number.
    ///
    std::uint32_t field_group() const noexcept;

    /// @brief Return the block sequence number.
    ///
    std::uint32_t field_seqno() const noexcept;

    /// @brief Return the block padding.
    ///
    std::uint16_t field_pad() const noexcept;

    /// @brief Return the block bit entries.
    ///
    std::uint16_t field_num_bit_entries() const noexcept;

    /// @brief Set the the block size value.
    ///
    void field_bsize(std::uint64_t) noexcept;

    /// @brief Set the the block group number.
    ///
    void field_group(std::uint32_t) noexcept;

    /// @brief Set the block sequence number.
    ///
    void field_seqno(std::uint32_t) noexcept;

    void update_curr_blk_hash(uint8_t* buff) noexcept;

    void get_next_blk_hash(uint8_t* buff) noexcept;

    void update_block_hash_type(uint16_t val) noexcept;

    //**************************************************************************
    // The methods below are declared in the lib::pkg::bin::Block class
    //**************************************************************************

    /// @brief Write no more than size bytes to the underlying buffer.
    ///
    /// @param[in] data Pointer to the external data block.
    /// @param[in] size Size of the external data block.
    /// @retval Number of bytes actually written.
    ///
    std::size_t write(const void*, std::size_t) noexcept override
    {
        return pop<size_t>();
    }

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
    lib::err::Error reset(bool) noexcept override
    {
        return pop<lib::err::Error>();
    }

    /// @brief Perform a network to host byte order conversion of the block.
    ///
    void ntoh_virt() noexcept override {}

    /// @brief Perform a host to network byte order conversion of the block.
    ///
    void hton_virt() noexcept override {}

    /// @brief Return the size of the block preamble.
    ///
    std::size_t blk_fixed_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the maximum data size of the block.
    ///
    std::size_t blk_float_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the maximum total size of the block.
    ///
    std::size_t blk_total_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    /// @brief Return the computed data size of the block.
    ///
    std::size_t fld_float_size() const noexcept override
    {
        return pop<std::size_t>();
    }

    //**************************************************************************
    // The methods above are declared in the lib::pkg::bin::Block class
    //**************************************************************************

protected:
    static Fields* mapcur(Buffer&) { return pop<Fields*>(); }
    static Fields* mapmem(Buffer&) { return pop<Fields*>(); }

private:
    void ntoh_self() noexcept {}
    void hton_self() noexcept {}

    lib::err::Error hash_block_crc(hash_buff_crc_t&) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error hash_block_sig(hash_buff_sig_t&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error verify_self() noexcept { return pop<lib::err::Error>(); }
    lib::err::Error verify_crc() noexcept { return pop<lib::err::Error>(); }
    lib::err::Error verify_sig() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error update_crc() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error fixed_verify_self() const noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error set_hashinfo(uint16_t) noexcept
    {
        return pop<lib::err::Error>();
    }
};

inline std::uint64_t DataBlock::field_bsize() const noexcept
{
    return pop<std::uint64_t>();
}

inline std::uint32_t DataBlock::field_group() const noexcept
{
    return pop<std::uint32_t>();
}

inline std::uint16_t DataBlock::field_pad() const noexcept
{
    return pop<std::uint16_t>();
}

inline std::uint16_t DataBlock::field_num_bit_entries() const noexcept
{
    return pop<std::uint16_t>();
}

inline std::uint32_t DataBlock::field_seqno() const noexcept
{
    return pop<std::uint32_t>();
}

inline void DataBlock::update_curr_blk_hash(uint8_t*) noexcept {}

inline void DataBlock::get_next_blk_hash(uint8_t*) noexcept {}

inline void DataBlock::update_block_hash_type(uint16_t) noexcept {}

inline void DataBlock::field_bsize(std::uint64_t) noexcept {}

inline void DataBlock::field_group(std::uint32_t) noexcept {}

inline void DataBlock::field_seqno(std::uint32_t) noexcept {}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_
