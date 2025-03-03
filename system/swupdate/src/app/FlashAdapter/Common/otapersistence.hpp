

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

/// @file         src/app/Ucm/Common/otapersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef OTAPERSISTENCE_HPP
#define OTAPERSISTENCE_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"
#include <sstream>

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::per::Persistence;

class OtaPersistence
{
public:
    static UInt16 getLogLevel(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String HOST{"LogLevelField"};
        return per->GetValue(HOST, defaultValue);
    }

    static void setHasParameterPkg(const Persistence::Ptr& per, const Bool& value)
    {
        const String FLAG{"HasParameterPkgField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getHasParameterPkg(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"HasParameterPkgField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //OTAPERSISTENCE_HPP
