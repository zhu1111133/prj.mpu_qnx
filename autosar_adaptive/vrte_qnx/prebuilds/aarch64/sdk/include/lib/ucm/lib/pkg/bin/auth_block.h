// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/pkg/bin/auth_block.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       dsh8cob
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__AUTH_BLOCK_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__AUTH_BLOCK_H_

#include <cstddef>
#include <cstdint>

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/block.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

/// @class AuthBlock auth_block.h ucm/lib/pkg/bin/auth_block.h
/// @ingroup bosch_vrte_ucm_lib_pkg_bin
/// @brief A model of the basic authentication tag.
///
/// The basic authentication tag represents the preamble of the authentication
/// tag block. This preamble is defined by the specification that will never
/// change its structure with future versions of the SWP format - i.e. it will
/// stay the same. The AuthBlock::Fields structure defines its format.
///
class AuthBlock : public Block
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__CTor);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__Const);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__Ready);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__Verify);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__Create);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__Create2);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__VerifySelf);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__FixedVerify);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__FixedVerifySelf);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, TEST__SecUpdate);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__AuthBlock, check_mapmem);
#endif

    using Base = Block;

public:
    /// @struct AuthBlock::Fields auth_block.h ucm/lib/pkg/bin/auth_block.h
    /// @brief A packed structure representing the preamble of the
    /// authentication tag.
    ///
    // RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Fields
    {
        uint64_t swps_;  ///< total SWP size
        uint32_t cfmt_;  ///< container format version
        uint32_t tags_;  ///< Authentication tag size
        uint32_t vtag_;  ///< vendor tag
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    } __attribute__((packed));

    /// @brief Returns the size of the associated Fields.
    ///
    /// @return sizeof(Fields)
    ///
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static std::size_t fields_size() noexcept;

    /// @brief Recursively returns the size of the associated Fields.
    ///
    /// @return fields_size() + Base::fixed_size()
    ///
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static std::size_t fixed_size() noexcept;

    /// @brief Returns the size of the non-fixed length data.
    ///
    /// @return The method always returns '0'
    ///
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static std::size_t float_size() noexcept;

    /// @brief Returns the total size of the block.
    ///
    /// @return fixed_size() + float_size()
    ///
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static std::size_t total_size() noexcept;

    /// @brief Returns the total size of the block.
    ///
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    constexpr static std::size_t max_size() noexcept;

    /// @brief Create an authentication tag for vendor and format.
    ///
    /// @param[in] vendor The vendor tag field.
    /// @param[in] format The container format version.
    /// @returns A constructed authentication tag.
    ///
    static fun::Result<AuthBlock, err::Error>
    create(Buffer& tb, uint32_t vendor, uint32_t format) noexcept;

    /// @brief Create an authentication tag copying the fields
    ///
    static fun::Result<AuthBlock, err::Error>
    create(Buffer& tb, const Fields& fields) noexcept;

    /// @brief Create an authentication tag, without Fields initialization.
    ///
    static fun::Result<AuthBlock, err::Error>
    create(Buffer& tb, bool alloc) noexcept;

protected:
    /// @brief Construction as authentication tag copying the Fields.
    ///
    /// @param[in] buff Buffer to map the Fields on.
    /// @note The caller must ensure that pfields is not nullptr.
    ///
    explicit AuthBlock(Buffer& tb, Fields* pfields) noexcept;

public:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AuthBlock(AuthBlock&&)      = default;
    AuthBlock(AuthBlock const&) = delete;

    AuthBlock& operator=(AuthBlock&&)      = delete;
    AuthBlock& operator=(AuthBlock const&) = delete;

    virtual ~AuthBlock() = default;

    /// @brief Read accessor for Fields::swps_
    ///
    uint64_t field_swps() const noexcept;

    /// @brief Read accessor for Fields::tags_
    ///
    uint32_t field_tags() const noexcept;

    /// @brief Read accessor for Fields::vtag_
    ///
    uint32_t field_vtag() const noexcept;

    /// @brief Read accessor for Fields::cfmt
    ///
    uint32_t field_cfmt() const noexcept;

    /// @brief Write accessor for Fields::swps_
    ///
    void field_swps(uint64_t value) noexcept;

    /// @brief Write accessor for Fields::tags_
    ///
    void field_tags(uint32_t value) noexcept;

    /// @brief Write accessor for Fields::vtag_
    ///
    void field_vtag(uint32_t value) noexcept;

    /// @brief Write accessor for Fields::cfmt_
    ///
    void field_cfmt(uint32_t value) noexcept;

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
    bool ready() const noexcept override;

    /// @brief Verify the integrity of the buffer.
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::Ok.
    ///
    lib::err::Error verify() noexcept override;

    /// @brief Verify the integrity of the fixed part of the block
    /// (i.e. the header).
    ///
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::Ok.
    ///
    lib::err::Error fixed_verify() noexcept override;

    /// @brief Reset the block to an initial state.
    ///
    /// @param[in] alloc Re-allocate any structures mapped on the buffer.
    /// @returns The method returns an object of type Error, holding the
    /// effective error code and the source location which detected the error.
    /// On success the Error == ErrorValue::Ok.
    ///
    /// @note This class implementation merely resets the underlying buffer
    /// and returns Error{ErrorValue::Ok}.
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
    static Fields* mapmem(Buffer& tb) noexcept;
    static Fields* mapcur(Buffer& tb) noexcept;

    static void ntoh_fields(Fields& fields) noexcept;

private:
    Fields* fields_{nullptr};

    lib::err::Error verify_self() noexcept;

    lib::err::Error fixed_verify_self() noexcept;
};

inline constexpr std::size_t AuthBlock::fields_size() noexcept
{
    return sizeof(Fields);
}

inline constexpr std::size_t AuthBlock::fixed_size() noexcept
{
    return Base::fixed_size() + fields_size();
}

inline constexpr std::size_t AuthBlock::float_size() noexcept
{
    return 0U;
}

inline constexpr std::size_t AuthBlock::total_size() noexcept
{
    return fixed_size() + float_size();
}

inline constexpr std::size_t AuthBlock::max_size() noexcept
{
    return ops_buf_size;
}

inline uint64_t AuthBlock::field_swps() const noexcept
{
    return fun::ntoh(fields_->swps_);
}

inline uint32_t AuthBlock::field_vtag() const noexcept
{
    return fun::ntoh(fields_->vtag_);
}

inline uint32_t AuthBlock::field_tags() const noexcept
{
    return fun::ntoh(fields_->tags_);
}

inline uint32_t AuthBlock::field_cfmt() const noexcept
{
    return fun::ntoh(fields_->cfmt_);
}

inline void AuthBlock::field_swps(uint64_t value) noexcept
{
    fields_->swps_ = fun::hton(value);
}

inline void AuthBlock::field_tags(uint32_t value) noexcept
{
    fields_->tags_ = fun::hton(value);
}

inline void AuthBlock::field_vtag(uint32_t value) noexcept
{
    fields_->vtag_ = fun::hton(value);
}

inline void AuthBlock::field_cfmt(uint32_t value) noexcept
{
    fields_->cfmt_ = fun::hton(value);
}

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__AUTH_BLOCK_H_
