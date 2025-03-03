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

/// @file         src/utils/compress/archive.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#ifndef ARCHIVE_HPP
#define ARCHIVE_HPP
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{

class Archive
{
public:
    using Ptr = std::unique_ptr<Archive>;

    /// Explicit parameterized constructor
    explicit Archive() noexcept = default;

    /// Copy Semantics
    Archive(const Archive&) = delete;
    /// Move Semantics
    Archive(Archive&& that) noexcept = delete;
    /// Copy Semantics
    Archive& operator=(const Archive& that) = delete;
    /// Move Semantics
    Archive& operator=(Archive&&) = delete;

    /// Virtual destructor
    virtual ~Archive() = default;

    virtual bool open(const String& file_path, const Char& mode) = 0;
    virtual void close() = 0;
    virtual bool add_folder_to_archive(const String& folder_path) = 0;
};

}  // namespace bsw
}  // namespace bosch

#endif  //ARCHIVE_HPP
