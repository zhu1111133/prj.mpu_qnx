//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/object.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_

#include <array>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/span.h"
#include "ucm/lib/utl/update_counter.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/log/ref_logger.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Object final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test_ucm_lib_upd_Object;
    FRIEND_TEST(Test_ucm_lib_upd_Object, CTor);
    FRIEND_TEST(Test_ucm_lib_upd_Object, CTor2);
    FRIEND_TEST(Test_ucm_lib_upd_Object, CTor3);
    FRIEND_TEST(Test_ucm_lib_upd_Object, CTor4);
    FRIEND_TEST(Test_ucm_lib_upd_Object, FileOp);
    FRIEND_TEST(Test_ucm_lib_upd_Object, file_create);
    FRIEND_TEST(Test_ucm_lib_upd_Object, sync);
    FRIEND_TEST(Test_ucm_lib_upd_Object, write);
    FRIEND_TEST(Test_ucm_lib_upd_Object, write_offset);
    FRIEND_TEST(Test_ucm_lib_upd_Object, accessors);
    FRIEND_TEST(Test_ucm_lib_upd_Object, save_package_size);
    FRIEND_TEST(Test_ucm_lib_upd_Object, load_package_size);
#endif

public:
    using ObjectCounter = utl::CounterPair<usize_type>;

    enum class Method : unsigned
    {
        kUpload,
        kStream,
    };

    enum class FileId : uint8_t
    {
        kTotSize,
        kAtag,
        kBIT,
        kManifest,
        kData,
        kEnumMax
    };

    //explicit Object(const Method& method, size_t size) noexcept;

    explicit Object(const Method& method, size_t size,
                    fun::string&& filepath) noexcept;

    explicit Object(const Method& method, size_t size,
                    const fun::string& filepath) noexcept;

    explicit Object(size_t size, const fun::string& filepath) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Object(Object&&)      = default;
    Object(Object const&) = delete;

    Object& operator=(Object&&)      = default;
    Object& operator=(Object const&) = delete;

    ~Object() = default;

    /// @brief Returns a reference to the file descriptor of the specified file ID.
    /// @param id The ID of the file.
    /// @return Returns a reference to the file descriptor.
    utl::PosixFIO& file(FileId id) & noexcept;

    /// @brief Returns a reference to the object counter.
    /// @return Returns a reference to the object counter.
    ObjectCounter& counters() & noexcept;

    /// @brief Returns the write method of the object.
    /// @return Returns the write method of the object.
    const Method& method() const& noexcept;

    /// @brief Returns a constant reference to the object counter.
    /// @return Returns a constant reference to the object counter.
    const ObjectCounter& counters() const& noexcept;

    /// @brief Returns the file path of the specified file ID.
    /// @param id The ID of the file.
    /// @return Returns the file path.
    const fun::string& filepath(FileId id) const& noexcept;

    /// @brief Opens the file with the specified ID.
    /// @param id The ID of the file.
    /// @param is_write A boolean indicating whether the file should be opened for writing.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error open(FileId id, bool is_write) noexcept;

    /// @brief Closes the file with the specified ID.
    /// @param id The ID of the file.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error close(FileId id) noexcept;

    /// @brief Synchronizes the file with the specified ID.
    /// @param id The ID of the file.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error sync(FileId id) noexcept;

    /// @brief Writes a buffer to the file with the specified ID.
    /// @param id The ID of the file.
    /// @param buff The buffer to be written.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error write(FileId id, fun::ByteSpan buff) noexcept;

    /// @brief Writes a buffer to the file with the specified ID.
    /// @param id The ID of the file.
    /// @param buff The buffer to be written.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error write(FileId id, fun::ByteSpan buff, off_t offset) noexcept;

    /// @brief Creates a file with the specified ID and size.
    /// @param id The ID of the file.
    /// @param size The size of the file.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error file_create(FileId id, std::size_t size) noexcept;

    /// @brief Checks if a file with the specified ID exists.
    /// @param id The ID of the file.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error file_exists(FileId id) noexcept;

    /// @brief Returns the size of the file with the specified ID.
    /// @param id The ID of the file.
    /// @return Returns the size of the file.
    std::size_t file_size(FileId id) const noexcept;

    /// @brief Sets the write method of the object.
    /// @param mtd The write method to be set.
    void method(Method mtd) noexcept;

    /// @brief Saves the size of the package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error save_package_size() noexcept;

    /// @brief Loads the size of the package.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error load_package_size() noexcept;

private:
    explicit Object(const Method& method, size_t size, fun::string&& filepath,
                    bool sealed) noexcept;

    Method method_;
    ObjectCounter counters_;
    fun::string filepath_{};
    std::array<fun::string, static_cast<size_t>(FileId::kEnumMax)>
        file_paths_{};
    std::array<utl::PosixFIO, static_cast<size_t>(FileId::kEnumMax)>
        file_descriptors_;
    // RULECHECKER_comment(1, 2, check_union_object, "AZB-66714 - The object type is provided by the external library", false);
    std::array<struct stat, static_cast<size_t>(FileId::kEnumMax)>
        file_stats_{};
    std::array<bool, static_cast<size_t>(FileId::kEnumMax)> is_writable_{};
};

inline utl::PosixFIO& Object::file(FileId id) & noexcept
{
    return file_descriptors_[static_cast<size_t>(id)];
}

inline Object::ObjectCounter& Object::counters() & noexcept
{
    return counters_;
}

inline const Object::Method& Object::method() const& noexcept
{
    return method_;
}

inline const Object::ObjectCounter& Object::counters() const& noexcept
{
    return counters_;
}

inline const fun::string& Object::filepath(FileId id) const& noexcept
{
    return file_paths_[static_cast<size_t>(id)];
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_H_
