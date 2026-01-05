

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

/// @file         src/lib/app/service.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SERVICE_HPP
#define SERVICE_HPP

#include <memory>
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace app
{
class Service
{
public:
    /// Explicit parameterized constructor
    explicit Service() noexcept = default;

    /// Copy Semantics
    Service(const Service&) = delete;
    /// Move Semantics
    Service(Service&& that) noexcept = delete;
    /// Copy Semantics
    Service& operator=(const Service& that) = delete;
    /// Move Semantics
    Service& operator=(Service&&) = delete;

    /// Virtual destructor
    virtual ~Service() = default;

    virtual void start() = 0;
    virtual void stop() = 0;
};

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //SERVICE_HPP
