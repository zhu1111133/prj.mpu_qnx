//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/observer_client.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_CLIENT_H_
#define UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_CLIENT_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T>
class ObserverClient
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_utl__ObserverClient, ctor);
#endif

public:
    using value_type = T;

    ObserverClient(ObserverClient&&)      = default;
    ObserverClient(ObserverClient const&) = default;

    ObserverClient& operator=(ObserverClient&&)      = default;
    ObserverClient& operator=(ObserverClient const&) = default;

    virtual ~ObserverClient() = default;

    virtual bool update(const T& object) noexcept = 0;

protected:
    explicit ObserverClient() = default;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_UCM_LIB_UTL__OBSERVER_CLIENT_H_ */
