//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/header_info.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Rocco Lamberto
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR__HEADER_INFO_H_
#define SAFE_TAR__UCM_TAR__HEADER_INFO_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/fun/string.h"
#include "ara/core/array.h"
#include "ucm/tar/err/error.h"
#include <sys/types.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief Definition of all type-flag values
enum class FileTypes : char
{
    kNormalFile     = '0',   //link-indicator value (pre-posix)
    kNormalFileNull = '\0',  //link-indicator value (pre-posix)
    kHardLink       = '1',   //link-indicator value (pre-posix)
    kSymbolicLink   = '2',   //link-indicator value (pre-posix)

    kCharacterSpecial     = '3',
    kBlockSpecial         = '4',
    kDirectory            = '5',
    kFIFO                 = '6',
    kContiguousFile       = '7',
    kGlobalExtHeader      = 'g',  //(POSIX.1-2001)
    kExtHeaderForNextFile = 'x',  //(POSIX.1-2001)

    kVendorSpecExt_A = 'A',  //POSIX.1-1988
    kVendorSpecExt_Z =
        'Z',  //POSIX.1-1988, VendorSpecExt includes values from 'A' to 'Z'
};

/// @brief Defines all the "header fields" initial positions
enum class Fields : uint16_t
{
    kFileName         = 0U,
    kFileMode         = 100U,
    kUserId           = 108U,
    kGroupId          = 116U,
    kFileSize         = 124U,
    kLastModTime      = 136U,
    kCksOfHeader      = 148U,
    kTypeflag         = 156U,
    kNameOfLinkedFile = 157U,
    kUStar            = 257U,
    kUStarVer         = 263U,
    kOwnerUserName    = 265U,
    kOwnerGroupName   = 297U,
    kDeviceMajorNo    = 329U,
    kDeviceMinorNo    = 337U,
    kFilenamePrefix   = 345U,
    kPadding          = 500U
};

/// @brief HeaderMng class
/// Contains all header archive info
class HeaderInfo final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar__header_info, test_class_methods);
    FRIEND_TEST(Test__ucm_tar__header_info, test_header_init);
    FRIEND_TEST(Test__ucm_tar__header_info, test_error_values);
#endif

public:
    HeaderInfo()                             = default;
    HeaderInfo(HeaderInfo&&)                 = default;
    HeaderInfo(HeaderInfo const&)            = delete;
    HeaderInfo& operator=(HeaderInfo const&) = delete;
    HeaderInfo& operator=(HeaderInfo&&)      = delete;
    ~HeaderInfo()                            = default;

    /// Init the object, so gets the archive header to be checked
    err::Error init(ara::core::Array<char, 512U>& block) noexcept;

    /// @brief Get file size in decimal
    /// The size is related to file described in current header
    size_t get_file_size() const noexcept
    {
        return static_cast<size_t>(file_size_);
    }

    /// @brief Get link indicator, from archive header
    /// @return corresponding char value
    FileTypes get_type_flag() const noexcept
    {
        return static_cast<FileTypes>(
            blk_[static_cast<uint16_t>(Fields::kTypeflag)]);
    }

    /// @brief check if header is Unix Standard TAR or pre-posix(that is V7 format)
    /// @return true if ustar format
    bool is_ustar_format() const noexcept { return is_ustar_; }

    /// @brief Get USTAR version, from archive header
    //coverity[exn_spec_violation]: these exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    fun::string get_ustar_ver() const noexcept { return ustar_ver_; }

    /// @brief Get file name, from archive header
    //coverity[exn_spec_violation]: these exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
	fun::string get_file_name() const noexcept { return file_name_; }

    /// @brief Get file-name prefix, from archive header
    //coverity[exn_spec_violation]: these exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
	fun::string get_file_name_prefix() const noexcept
    {
        return file_name_prefix_;
    }

    /// @brief verifies if the control value stored in header is equal to the one calculated
    /// @return true if checksum is correct
    bool checksum_calc() noexcept;

    /// @brief Returns if header has been read
    bool is_header_available() const noexcept { return is_header_read_; }

    /// @brief Header info clean up
    void cleanup() noexcept;

    /// @brief Verifies that file name or path name in input has valid characters
    /// @param is_path when true, it specifies if is analyzing a path name,
    /// otherwise it consider to analyze a file name
    /// @param len number of characters to analyze
    /// @param src pointer to a buffer of characters
    /// @return true, if the is in according to posix standard
    static bool
    is_valid_name(const char* src, uint16_t len, bool is_path = false) noexcept;

    /// @brief Gets the string from header
    static fun::string
    get_string(const char* buf, uint16_t max_len) noexcept;

    /// @brief Gets file mode in octal
    uint16_t get_file_mode() noexcept
    {
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose data
        return static_cast<uint16_t>(convert_oct_to_dec(file_mode_.data(), 8U));
    }

    /// @brief Gets the user ID
    uid_t get_owner() const noexcept
    {
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose data
        return static_cast<uid_t>(convert_oct_to_dec(user_id_.data(), 8U));
    }

    /// @brief Gets the group ID
    gid_t get_group() const noexcept
    {
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose data
        return static_cast<gid_t>(convert_oct_to_dec(group_id_.data(), 8U));
    }

    /// @brief Gets last modification time
    time_t get_mtime() const noexcept
    {
        return static_cast<time_t>(
            convert_oct_to_dec(last_mod_time_.data(), 12U));
    }

private:
    ara::core::Array<char, 512> blk_{};  ///< block containing the header

    bool is_header_read_ = false;  ///< specifies that header is read
    bool is_ustar_       = false;  ///< specifies if the header is ustar type
    bool is_ustar_ver_avail =
        false;  ///< specifies if the ustar ver. is available
    fun::string ustar_ver_{};         ///< ustar version
    fun::string file_name_{};         ///< file name
    fun::string file_name_prefix_{};  ///< file name prefix
    fun::string linked_file_name_{};  ///< linked file name
    fun::string owner_user_name_{};   ///< owner user name
    fun::string owner_group_name_{};  ///< owner group name

    ara::core::Array<char, 8> file_mode_{};        ///< file permissions
    ara::core::Array<char, 8> user_id_{};          ///< user identifier
    ara::core::Array<char, 8> group_id_{};         ///< group identifier
    ara::core::Array<char, 12> last_mod_time_{};   ///< last mode time
    ara::core::Array<char, 8> device_maj_no_{};    ///< device major number
    ara::core::Array<char, 8> device_minor_no_{};  ///< device minor number
    ssize_t file_size_ = 0;                        ///< file size

    /// @brief Evaluates whether the input character is an octal base digit
    /// @return true if octal base digit
    static bool is_octal(const char value) noexcept
    {
        return (value >= '0' && value <= '7') ? true: false;
    }

    /// @brief Converts octal value, codified in ASCII chars, into a decimal base number
    /// @param pnt_oct_val is pointer to ASCII chars with octal value
    /// @param num_digit number of chars with octal value
    /// @return decimal base number
    static ssize_t
    convert_oct_to_dec(const char* pnt_oct_val, size_t num_digit) noexcept;

    /// @brief Verifies that current input is in octal base
    static bool is_octal_val(const char* src, uint16_t len) noexcept;

    /// @brief Verifies the data reliability in current header
    err::Error
    internal_data_check(ara::core::Array<char, 512U>& block) noexcept;
};

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR__HEADER_INFO_H_
