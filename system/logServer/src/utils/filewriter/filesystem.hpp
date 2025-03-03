/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/utils/filewriter/filesystem.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP

#include <memory>
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{

class FileSystem
{
public:
    using Ptr = std::unique_ptr<FileSystem>;
    /// Explicit parameterized constructor
    explicit FileSystem() noexcept = default;
    /// Copy Semantics
    FileSystem(const FileSystem&) = delete;
    /// Move Semantics
    FileSystem(FileSystem&& that) noexcept = delete;
    /// Copy Semantics
    FileSystem& operator=(const FileSystem& that) = delete;
    /// Move Semantics
    FileSystem& operator=(FileSystem&&) = delete;
    /// Virtual destructor
    virtual ~FileSystem() = default;

    static bool exists(const String& path);
    static bool is_file(const String& path);
    static bool is_directory(const String& path);
    static bool create_directory(const String& path);
    static bool remove_file(const String& path);
    static Vector<String> list_directory(const String& path);
    static bool read_file(const String& path, String& content);
    static bool write_file(const String& path, const String& content);
    static bool current_path(String& path);
};

}  // namespace bsw
}  // namespace bosch

#endif  //FILESYSTEM_HPP
