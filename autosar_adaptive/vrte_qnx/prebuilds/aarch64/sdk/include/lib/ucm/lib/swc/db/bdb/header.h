// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/swc/db/bdb/header.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_

#include <arpa/inet.h>

#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/swc/db/types.h"
#include "ucm/lib/utl/fio_cache.h"
#include "ucm/lib/swc/db/sec_proxy.h"

#include "ara/core/vector.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class Header final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, Load);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, Save);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, PLoad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, PSave);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOLoad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOLoad1);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOLoad2);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOLoad3);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOSave1);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOSave2);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOPLoad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOPSave);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IORZeroPad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOWZeroPad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IORZeroPPad);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__Header, IOWZeroPPad);
#endif
    // RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t defalign{sizeof(uint64_t)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static uint32_t magic_ucm{static_cast<uint32_t>(0x88311911)};

public:
    using datasz_type = std::uint64_t;

    /// @brief Load the file to a string.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] string String object to which the file should be loaded.
    /// @param[in] pad Number of additional bytes to be read after loading the file content to string.
    static lib::err::Error
    io_load(utl::PosixFIO& file, fun::string& string) noexcept;

    /// @brief Load the file to a string.
    /// @param[in] file FIO_Cache object of the file.
    /// @param[in] string String object to which the file should be loaded.
    /// @param[in] pad Number of additional bytes to be read after loading the file content to string.
    static lib::err::Error
    io_load(utl::FIO_Cache& file, fun::string& string) noexcept;

    /// @brief Save the string to a file.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] string String object to which the file should be loaded.
    /// @param[in] pad Number of additional bytes to be written to file after saving the string to a file.
    static lib::err::Error
    io_save(utl::PosixFIO& file, const fun::string& string) noexcept;

    /// @brief Load the string to a file.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] buff Pointer to memory location to where data should be loaded from the file.
    /// @param[in] bsize Size of the buffer.
    static lib::err::Error
    io_load(utl::PosixFIO& file, void* buff, size_t bsize) noexcept;

    /// @brief Load the string to a file.
    /// @param[in] file FIO_Cache object of the file.
    /// @param[in] buff Pointer to memory location to where data should be loaded from the file.
    /// @param[in] pad Number of additional bytes to be written to file after saving the string to a file.
    static lib::err::Error
    io_load(utl::FIO_Cache& file, void* buff, size_t bsize) noexcept;

    /// @brief Save the string to a file.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] buff Pointer to memory location from where data should be saved to the file.
    /// @param[in] pad Number of additional bytes to be written to file after saving the string to a file.
    static lib::err::Error
    io_save(utl::PosixFIO& file, const void* buff, size_t bsize) noexcept;

    /// @brief Load the string to a file.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] offset Offset location from where data to be read from file.
    /// @param[in] buff Pointer to memory location to where data should be loaded from the file.
    /// @param[in] pad Number of additional bytes to be written to file after saving the string to a file.
    static lib::err::Error io_pload(utl::PosixFIO& file, off_t offset,
                                    void* const buff, size_t bsize) noexcept;

    /// @brief Save the string to a file.
    /// @param[in] file PosixFIO object of the file.
    /// @param[in] offset Offset location from where data to be written to file.
    /// @param[in] buff Pointer to memory location from where data should be saved to the file.
    /// @param[in] pad Number of additional bytes to be written to file after saving the string to a file.
    static lib::err::Error io_psave(utl::PosixFIO& file, off_t offset,
                                    const void* buff, size_t bsize) noexcept;

    struct Fields final
    {
        uint32_t magic_;       // Magic number
        unique_type count_;    // Number of records
        unique_type unique_;   // First available unique
        tstamp_type created_;  // When the history file was created
        tstamp_type updated_;  // When the history file was updated
        uint32_t checksum_;    // Checksum of the file.
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    } __attribute__((packed));

    /// @brief Size of the Fields object.
    constexpr static std::size_t fields_size() noexcept;

    /// @brief Size of the Fields object with aligned bytes.
    constexpr static std::size_t fields_write_size() noexcept;

    /// @brief Size of alignment bytes in the Fields object.
    constexpr static std::size_t fields_zeropad_size() noexcept;

    explicit Header() noexcept;

    explicit Header(const Fields& fields) noexcept;

    Header(Header&&)      = default;
    Header(Header const&) = default;

    Header& operator=(Header&&)      = default;
    Header& operator=(Header const&) = default;

    ~Header() = default;

    /// @brief Load the Fields object from the file.
    /// @param[in] PosixFIO object of the file.
    lib::err::Error load(lib::utl::PosixFIO& file) noexcept;

    /// @brief Save the Fields object to file.
    /// @param[in] PosixFIO object of the file.
    lib::err::Error save(lib::utl::PosixFIO& file) noexcept;

    /// @brief Load the Fields object from the file.
    /// @param[in] PosixFIO object of the file.
    lib::err::Error pload(lib::utl::PosixFIO& file) noexcept;

    /// @brief Save the Fields object to file.
    /// @param[in] PosixFIO object of the file.
    lib::err::Error psave(lib::utl::PosixFIO& file) noexcept;

    /// @brief Return a reference to the Fields object.
    Fields& fields() & noexcept;

    /// @brief Return a Fields object.
    Fields fields() && noexcept;

    /// @brief Return a const reference to the Fields object.
    const Fields& fields() const& noexcept;

    void set_checksum(uint32_t checksum) noexcept;

    uint32_t get_checksum() noexcept;

    lib::err::Error
    update_checksum(lib::utl::PosixFIO& file, uint32_t checksum) noexcept;

private:
    Fields fields_{};

    /// @brief Update the timestamp in the fields object.
    void clock_update() noexcept;
};

inline void Header::set_checksum(uint32_t checksum) noexcept
{
    fields_.checksum_ = checksum;
}

inline uint32_t Header::get_checksum() noexcept
{
    return fields_.checksum_;
}

inline Header::Fields& Header::fields() & noexcept
{
    return fields_;
}

inline Header::Fields Header::fields() && noexcept
{
    return fields_;
}

inline const Header::Fields& Header::fields() const& noexcept
{
    return fields_;
}

constexpr inline std::size_t Header::fields_size() noexcept
{
    return sizeof(Fields);
}

inline std::ostream&
operator<<(std::ostream& s, const Header::Fields& v) noexcept
{
    s << "Header::Fields["
      << "mgc(" << v.magic_ << "), "
      << "cnt(" << v.count_ << "), "
      << "unq(" << v.unique_ << "), "
      << "crtd(" << v.created_ << "), "
      << "updtd(" << v.updated_ << "), "
      << "cksm(" << v.checksum_
      << ")"
         "]";
    return s;
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_
