

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/arc/archivefactory.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ARCHIVEFACTORY_HPP
#define ARCHIVEFACTORY_HPP

#include "typesdefine.hpp"
#include "archive.hpp"
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
class ArchiveFactory
{
public:
    using Ptr = std::unique_ptr<ArchiveFactory>;

    /// Explicit parameterized constructor
    explicit ArchiveFactory() noexcept = default;

    /// Copy Semantics
    ArchiveFactory(const ArchiveFactory&) = delete;
    /// Move Semantics
    ArchiveFactory(ArchiveFactory&& that) noexcept = delete;
    /// Copy Semantics
    ArchiveFactory& operator=(const ArchiveFactory& that) = delete;
    /// Move Semantics
    ArchiveFactory& operator=(ArchiveFactory&&) = delete;

    /// Virtual destructor
    virtual ~ArchiveFactory() = default;

    virtual bool isSupported(String const&) noexcept = 0;

    virtual std::unique_ptr<Archive> archive(String const&) = 0;
};

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ARCHIVEFACTORY_HPP
