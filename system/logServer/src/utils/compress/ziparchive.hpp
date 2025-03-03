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

/// @file         src/utils/compress/ziparchive.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#ifndef ZIPARCHIVE_HPP
#define ZIPARCHIVE_HPP

#include "archive.hpp"

struct zip_t;

namespace bosch
{
namespace bsw
{
class ZipArchive : public Archive
{
public:
    using Ptr = std::unique_ptr<ZipArchive>;

    /// Explicit parameterized constructor
    explicit ZipArchive() noexcept = default;

    /// Copy Semantics
    ZipArchive(const ZipArchive&) = delete;
    /// Move Semantics
    ZipArchive(ZipArchive&& that) noexcept = delete;
    /// Copy Semantics
    ZipArchive& operator=(const ZipArchive& that) = delete;
    /// Move Semantics
    ZipArchive& operator=(ZipArchive&&) = delete;

    /// Virtual destructor
    virtual ~ZipArchive() = default;

    virtual bool open(const String& file_path, const Char& mode);
    virtual void close();
    virtual bool add_folder_to_archive(const String& folder_path);

private:
    zip_t* m_archive{nullptr};
};
}  // namespace bsw
}  // namespace bosch

#endif  //ZIPARCHIVE_HPP
