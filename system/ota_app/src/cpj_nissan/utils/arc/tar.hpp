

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

/// @file         src/lib/arc/tar.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef TAR_HPP
#define TAR_HPP

#include <memory>
#include "archive.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
class Tar : public Archive
{
public:
    using Ptr = std::unique_ptr<Tar>;

    /// Explicit parameterized constructor
    Tar() = default;
    /// Virtual destructor
    ~Tar() override;

protected:
    /// Copy Semantics
    Tar(const Tar&) = delete;
    /// Move Semantics
    Tar(Tar&& that) noexcept = delete;
    /// Copy Semantics
    Tar& operator=(const Tar& that) = delete;
    /// Move Semantics
    Tar& operator=(Tar&&) = delete;

protected:
    void openArchive() override;
    List listArchive() override;
    void closeArchive() override;
    void extractArchive(const String& glob) override;
};

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //TAR_HPP
