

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

/// @file         src/lib/arc/archivefactoryimpl.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ARCHIVEFACTORYIMPL_HPP
#define ARCHIVEFACTORYIMPL_HPP

#include "typesdefine.hpp"
#include "archivefactory.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
class ArchiveFactoryImpl final : public ArchiveFactory
{
public:
    using Ptr = std::unique_ptr<ArchiveFactoryImpl>;

    /// Explicit parameterized constructor
    explicit ArchiveFactoryImpl() noexcept = default;

    /// Copy Semantics
    ArchiveFactoryImpl(const ArchiveFactoryImpl&) = delete;
    /// Move Semantics
    ArchiveFactoryImpl(ArchiveFactoryImpl&& that) noexcept = delete;
    /// Copy Semantics
    ArchiveFactoryImpl& operator=(const ArchiveFactoryImpl& that) = delete;
    /// Move Semantics
    ArchiveFactoryImpl& operator=(ArchiveFactoryImpl&&) = delete;

    /// Virtual destructor
    ~ArchiveFactoryImpl() override = default; /*PRQA S 0204, 2656 EOF*/

    bool isSupported(const String& type) noexcept override;
    std::unique_ptr<Archive> archive(const String& type) override;
};

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ARCHIVEFACTORYIMPL_HPP
