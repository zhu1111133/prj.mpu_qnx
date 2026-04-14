//
// Created by xqu7sgh on 7/20/24.
//

#ifndef ARAERRORCODE_HPP
#define ARAERRORCODE_HPP
/* coverity[include_recursion] Circular include guarded by header guards; required for type definitions. */
#include "typesdefine.hpp"
#include "errorcode.hpp"
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{

//// which is needed by Promise::SetError()
constexpr ara::core::ErrorCode MakeErrorCode(bosch::bsw::swupdate::com::ErrorCode code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), ara::core::GetCoreErrorDomain(), data);
}

}
}
}
}
#endif  //ARAERRORCODE_HPP
