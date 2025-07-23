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

/// @file         ucm/app/pkg/bin/v03xx/auth_block.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__AUTH_BLOCK_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__AUTH_BLOCK_H_

#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/err/error.h"
#include "ucm/app/pkg/bin/context.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/cfg/model/security_settings.h"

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
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, Ready);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, Reset);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, Verify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, SecUpdate);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, FixedVerify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, VerifySelf);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, SecUpdate_2);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, FixedVerifySelf);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, SetHashInfo);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, FetchBITHash);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, SecUpdate);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__AuthBlock, check_mapmem);

#endif

    using Base = lib::pkg::bin::AuthBlock;

protected:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_sigsize{256U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_crcsize{32U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_maxhashsize{64U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint16_t consteval_certsize{949U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint16_t consteval_block_htype{0x02FCU};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint16_t consteval_block_ssize{256U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint64_t consteval_sec_padding{0U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint32_t consteval_vendor_tag{0U};

protected:
    using ErrorValue      = lib::pkg::bin::ErrorValue;
    using Context_Ptr     = std::shared_ptr<Context>;
    using hash_buff_crc_t = std::array<std::uint8_t, consteval_crcsize>;
    using hash_buff_sig_t = std::array<std::uint8_t, consteval_maxhashsize>;

public:
    // RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct secdata
    {
        uint8_t authsig[consteval_sigsize];
        uint8_t cert[consteval_certsize];
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    } __attribute__((packed));

    /// @brief A packed structure representing the version specific part of the
    /// authentication tag without security data.
    // RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Fields
    {
        uint16_t bht_;  ///< Block hash type
        uint16_t bss_;  ///< Block signature size
        uint32_t crc_;
        uint32_t pad_;
        uint64_t sdp_;                           ///< Security data padding
        uint8_t bithash[consteval_maxhashsize];  ///< Hash info
        // secdata sec_;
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

    /// @brief Create AuthBlock object, mapping the Fields onto Buffer.
    ///
    /// @param[in] ctx Contex for handling the AuthBlock
    /// @param[in] tb Buffer to map the fields on.
    /// @param[in] format Format for this SWP (0x10[2|4|6])
    /// @returns Result with either the AuthBlock or an Error.
    /// @note It is responsibility of the caller to pass non-NULL pointers.
    ///
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static lib::fun::Result<AuthBlock, lib::err::Error>
    create(Context_Ptr ctx, Buffer& tb, uint32_t format) noexcept;

    /// @brief Return the BIT hash from Auth block
    /// @param[in] hash buffer reference.
    ///
    void fetch_BIT_hash(uint8_t* hbuff) noexcept;

private:
    /// @brief Construct authentication tag, copying the Fields.
    ///
    /// @param[in] ctx Contex for handling the AuthBlock
    /// @param[in] tb Buffer to map the fields on.
    /// @param[in] bfields Pointer to the fields of the base class.
    /// @param[in] pfields Pointer to the fields of the derived(this) class.
    /// @param[in] format Format for this SWP (0x10[2|4|6])
    /// @note It is responsibility of the caller to pass non-NULL pointers.
    ///
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    explicit AuthBlock(Context_Ptr ctx, Buffer& tb, Base::Fields* bfields,
                       Fields* pfields, uint32_t format) noexcept;

public:
    virtual ~AuthBlock() = default;

    AuthBlock(AuthBlock const&) = delete;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AuthBlock(AuthBlock&&) = default;

    AuthBlock& operator=(AuthBlock const&) = delete;
    AuthBlock& operator=(AuthBlock&&)      = delete;

    uint16_t field_htype() const noexcept;
    uint16_t field_ssize() const noexcept;
    uint64_t field_sdpad() const noexcept;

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
    // RULECHECKER_comment(1, 3, check_inherited_member_function_hidden, "AZB-58869 - the static function is called with scope resolution and it is not hidden over the hierarchy", false);
    static Fields* mapcur(Buffer& tb);
    static Fields* mapmem(Buffer& tb);
    static void ntoh_fields(Fields& fields) noexcept;

private:
    Fields* fields_;
    Context_Ptr context_;
    uint32_t format_;
    lib::fun::string hash_type_{};
    size_t actualhashlength_{};
    lib::cfg::CryptoCertificateList cryp_cert_list_;
    lib::cfg::CryptoProviderList cryp_provider_list_;

    lib::err::Error hash_block_crc(hash_buff_crc_t& hbuff) noexcept;

    lib::err::Error hash_block_sig(hash_buff_sig_t& hbuff) noexcept;

    lib::err::Error verify_self() noexcept;

    lib::err::Error verify_crc() noexcept;

    lib::err::Error verify_sig() noexcept;

    lib::err::Error fixed_verify_self() const noexcept;

    lib::err::Error set_hashinfo() noexcept;
};

inline constexpr std::size_t AuthBlock::fields_size() noexcept
{
    return sizeof(Fields);
}

inline constexpr std::size_t AuthBlock::fixed_size() noexcept
{
    return fields_size() + Base::fixed_size();
}

inline constexpr std::size_t AuthBlock::float_size() noexcept
{
    return 0U;
}

inline constexpr std::size_t AuthBlock::total_size() noexcept
{
    return fixed_size() + float_size();
}

inline uint16_t AuthBlock::field_htype() const noexcept
{
    return lib::fun::ntoh(fields_->bht_);
}

inline uint16_t AuthBlock::field_ssize() const noexcept
{
    return lib::fun::ntoh(fields_->bss_);
}

inline uint64_t AuthBlock::field_sdpad() const noexcept
{
    return lib::fun::ntoh(fields_->sdp_);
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
