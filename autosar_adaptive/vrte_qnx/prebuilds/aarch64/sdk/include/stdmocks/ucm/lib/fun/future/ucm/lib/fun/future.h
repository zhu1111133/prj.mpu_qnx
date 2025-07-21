//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/time/ucm/lib/fun/future.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__FUTURE_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__FUTURE_H_

namespace ara {
namespace core {

enum class future_status
{
    ready,
    timeout
};

template <class T, typename E = ErrorCode>
struct Future
{
    using R  = Result<T, E>;
    Future() = default;

    template <class Rep, class Period>
    future_status
    wait_for(const std::chrono::duration<Rep, Period>&) const
    {
        return bosch::vrte::ucm::mock::Sequence::pop<future_status>();
    }

    T get() { return bosch::vrte::ucm::mock::Sequence::pop<T>(); }
};

template <typename E>
struct Future<void, E>
{
    using R  = Result<void, E>;
    Future() = default;

    template <class Rep, class Period>
    future_status
    wait_for(const std::chrono::duration<Rep, Period>&) const
    {
        return bosch::vrte::ucm::mock::Sequence::pop<future_status>();
    }
};

} // namespace core
} // namespace ara
namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

template<typename T>
using future = ::ara::core::Future<T>;

using future_status = ::ara::core::future_status;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__FUTURE_H_
