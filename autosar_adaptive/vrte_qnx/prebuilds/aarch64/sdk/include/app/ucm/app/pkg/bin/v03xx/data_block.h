// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

// @file         ucm/app/pkg/bin/v03xx/data_block.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       vsa8cob
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_

#include <limits>
#include <array>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/buf/model.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"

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
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Write);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Ready);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Reset);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Verify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, FixedVerify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, VerifySelf);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, FixedVerifySelf);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Set_hashinfo);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Block_Hash_Handling);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__DataBlock, Sec_Update);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t sigsize_value{4U};
    // RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_sigsize{256U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_maxhashsize{64U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_crcsize{32U};

    using Base             = lib::pkg::bin::Block;
    using hash_buff_t      = std::array<std::uint8_t, sigsize_value>;
    using hash_buff_crc_t  = std::array<std::uint8_t, consteval_crcsize>;
    using hash_buff_hash_t = std::array<std::uint8_t, consteval_maxhashsize>;

protected:
    using Buffer        = lib::buf::Model;
    using ErrorValue    = lib::pkg::bin::ErrorValue;
    using Context_Ptr   = std::shared_ptr<Context>;
    using iofile_offset = lib::pkg::bin::iofile_offset;
    using memory_offset = lib::pkg::bin::memory_offset;

public:
    // RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Fields
    {
        uint64_t bsize_;  ///< Block total size
        uint32_t group_;  ///< Block group number
        uint32_t seqno_;  ///< Block sequence number
        uint32_t crc_;
        uint16_t cflag_;  ///< Compression flag
        uint16_t pad_;
        uint8_t hash[consteval_maxhashsize];
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    } __attribute__((packed));
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static size_t fields_size() noexcept;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static size_t fixed_size() noexcept;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static size_t float_size() noexcept;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static size_t total_size() noexcept;

    static lib::fun::Result<DataBlock, lib::err::Error>
    create(Context_Ptr ctx, Buffer& tb, const uint32_t format) noexcept;

    explicit DataBlock(Context_Ptr ctx, Buffer& buff, Fields* bfields,
                       const uint32_t format) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    DataBlock(DataBlock&&)      = default;
    DataBlock(DataBlock const&) = delete;

    DataBlock& operator=(DataBlock&&)      = delete;
    DataBlock& operator=(DataBlock const&) = delete;

    virtual ~DataBlock() = default;

    /// @brief Return the block total size.
    ///
    std::uint64_t field_bsize() const noexcept;

    /// @brief Return the block group number.
    ///
    std::uint32_t field_group() const noexcept;

    /// @brief Return the block sequence number.
    ///
    std::uint32_t field_seqno() const noexcept;

    /// @brief Return the block group number.
    ///
    std::uint32_t field_crc() const noexcept;

    /// @brief Return the block sequence number.
    ///
    std::uint16_t field_cflag() const noexcept;

    /// @brief Return the block sequence number.
    ///
    std::uint16_t field_pad() const noexcept;

    /// @brief Set the the block size value.
    ///
    void field_bsize(std::uint64_t value) noexcept;

    /// @brief Set the the block group number.
    ///
    void field_group(std::uint32_t value) noexcept;

    /// @brief Set the block sequence number.
    ///
    void field_seqno(std::uint32_t value) noexcept;

    /// @brief Set the the block group number.
    ///
    void field_crc(std::uint32_t value) noexcept;

    /// @brief Set the block sequence number.
    ///
    void field_cflag(std::uint16_t value) noexcept;

    /// @brief Set the block sequence number.
    ///
    void field_pad(std::uint16_t value) noexcept;

    /// @brief Update the hash of current block in local buffer.
    ///
    void update_curr_blk_hash(uint8_t* buff) noexcept;

    /// @brief Gets the next block hash from field table.
    ///
    void get_next_blk_hash(uint8_t* buff) noexcept;

    /// @brief Update block hash type based on auth block field.
    ///
    void update_block_hash_type(uint16_t val) noexcept;

    /// @brief Return the num_bit_entries.
    /// This is same as pad_ but it is only set in BIT Header.
    std::uint16_t field_num_bit_entries() const noexcept;

    /// @brief Return the num_bit_entries.
    /// This is same as pad_ but it is only set in BIT Header.
    void field_num_bit_entries(uint16_t num_bit_entries) noexcept;

    //**************************************************************************
    // The methods below are declared in the lib::pkg::bin::Block class
    //**************************************************************************

    /// @brief Write no more than size bytes to the underlying buffer.
    ///
    /// @param[in] data Pointer to the external data block.
    /// @param[in] size Size of the external data block.
    /// @retval Number of bytes actually written.
    ///
    std::size_t write(const void* data, std::size_t size) noexcept override;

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
    bool ready() const noexcept override;

    /// @brief Verify the integrity of the buffer.
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::kSuccess.
    ///
    lib::err::Error verify() noexcept override;

    /// @brief Verify the integrity of the fixed part of the block
    /// (i.e. the header).
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::kSuccess.
    ///
    lib::err::Error fixed_verify() noexcept override;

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
    lib::err::Error reset(bool alloc) noexcept override;

    /// @brief Perform a network to host byte order conversion of the block.
    ///
    void ntoh_virt() noexcept override;

    /// @brief Perform a host to network byte order conversion of the block.
    ///
    void hton_virt() noexcept override;

    /// @brief Return the size of the block preamble.
    ///
    std::size_t blk_fixed_size() const noexcept override;

    /// @brief Return the maximum data size of the block.
    ///
    std::size_t blk_float_size() const noexcept override;

    /// @brief Return the maximum total size of the block.
    ///
    std::size_t blk_total_size() const noexcept override;

    /// @brief Return the computed data size of the block.
    ///
    std::size_t fld_float_size() const noexcept override;

    //**************************************************************************
    // The methods above are declared in the lib::pkg::bin::Block class
    //**************************************************************************

protected:
    static Fields* mapcur(Buffer& tb);

private:
    Fields* fields_;
    Context_Ptr context_;
    uint32_t format_;
    uint16_t bht_{};
    uint8_t curblkhs[consteval_maxhashsize]{};
    lib::fun::string hash_type_{};
    size_t actualhashlength_{};
    void ntoh_self() noexcept;
    void hton_self() noexcept;

    static void ntoh_fields(Fields* fields) noexcept;
    static void hton_fields(Fields* fields) noexcept;

    lib::err::Error hash_block_crc(hash_buff_crc_t& hbuff) noexcept;
    lib::err::Error hash_block_hash(hash_buff_hash_t& hbuff) noexcept;

    lib::err::Error verify_self() noexcept;
    lib::err::Error verify_crc() noexcept;
    lib::err::Error verify_hash() noexcept;

    lib::err::Error fixed_verify_self() const noexcept;
    lib::err::Error set_hashinfo(uint16_t) noexcept;
};

inline constexpr size_t DataBlock::fields_size() noexcept
{
    return sizeof(Fields);
}

inline constexpr size_t DataBlock::fixed_size() noexcept
{
    return fields_size();
}

inline constexpr size_t DataBlock::float_size() noexcept
{
    return total_size() - fixed_size();
}

inline constexpr size_t DataBlock::total_size() noexcept
{
    return ops_buf_size;
}

inline std::uint64_t DataBlock::field_bsize() const noexcept
{
    return fields_->bsize_;
}

inline std::uint32_t DataBlock::field_group() const noexcept
{
    return fields_->group_;
}

inline std::uint32_t DataBlock::field_seqno() const noexcept
{
    return fields_->seqno_;
}

inline std::uint32_t DataBlock::field_crc() const noexcept
{
    return fields_->crc_;
}

inline std::uint16_t DataBlock::field_cflag() const noexcept
{
    return fields_->cflag_;
}

inline std::uint16_t DataBlock::field_pad() const noexcept
{
    return fields_->pad_;
}

inline void DataBlock::field_bsize(std::uint64_t value) noexcept
{
    fields_->bsize_ = value;
}

inline void DataBlock::field_group(std::uint32_t value) noexcept
{
    fields_->group_ = value;
}

inline void DataBlock::field_seqno(std::uint32_t value) noexcept
{
    fields_->seqno_ = value;
}

inline void DataBlock::field_crc(std::uint32_t value) noexcept
{
    fields_->crc_ = value;
}

inline void DataBlock::field_cflag(std::uint16_t value) noexcept
{
    fields_->cflag_ = value;
}

inline void DataBlock::field_pad(std::uint16_t value) noexcept
{
    fields_->pad_ = value;
}

inline void DataBlock::update_block_hash_type(uint16_t val) noexcept
{
    bht_ = val;
}

inline void DataBlock::update_curr_blk_hash(uint8_t* buff) noexcept
{
    std::memcpy(curblkhs, buff, consteval_maxhashsize);
}

inline void DataBlock::get_next_blk_hash(uint8_t* buff) noexcept
{
    std::memcpy(buff, fields_->hash, consteval_maxhashsize);
}

inline std::uint16_t DataBlock::field_num_bit_entries() const noexcept
{
    return field_pad();
}

inline void DataBlock::field_num_bit_entries(uint16_t num_bit_entries) noexcept
{
    field_pad(num_bit_entries);
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__DATA_BLOCK_H_
