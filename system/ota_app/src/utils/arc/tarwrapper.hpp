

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

/// @file         src/lib/arc/tarwrapper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef TARWRAPPER_HPP
#define TARWRAPPER_HPP
#include "typesdefine.hpp"
//#include "wrapper.h"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
class TarWrapper final
{
public:
    using Ptr = std::unique_ptr<TarWrapper>;

    /// Explicit parameterized constructor
    explicit TarWrapper() noexcept = default;

    /// Copy Semantics
    TarWrapper(const TarWrapper&) = delete;
    /// Move Semantics
    TarWrapper(TarWrapper&& that) noexcept = delete;
    /// Copy Semantics
    TarWrapper& operator=(const TarWrapper& that) = delete;
    /// Move Semantics
    TarWrapper& operator=(TarWrapper&&) = delete;

    /// Virtual destructor
    ~TarWrapper() = default;

    struct Item
    {  /// File path
        String path;
        /// File size
        UInt64 size;
    };
    using List = Vector<Item>;

    static List list(const String& tarfile);

    static void extractGlob(const String& tarfile, const String& root, const String& glob);
};

}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //TARWRAPPER_HPP
