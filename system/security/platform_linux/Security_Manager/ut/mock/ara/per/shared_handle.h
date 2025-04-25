// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

#ifndef ARA_PER_SHARED_HANDLE_H
#define ARA_PER_SHARED_HANDLE_H

// maybe this must be disabled in the future, is in AUTOSAR discussion

#ifndef SHARED_HANDLE_SUPPORT_STD
    #define SHARED_HANDLE_SUPPORT_STD
#endif

#ifdef SHARED_HANDLE_SUPPORT_STD
    #include <memory>
#endif

#include <atomic>
#include <iostream>
#include <mutex>

namespace ara
{
namespace per
{

/// @brief Handle to a File Storage or Key-Value Storage.
///
/// A SharedHandle is returned by the functions OpenFileStorage() and OpenKeyValueStorage() and can be passed between
/// threads as needed.
///
/// It provides the abstraction that is necessary to allow thread-safe implementation of OpenFileStorage() and
/// OpenKeyValueStorage().
///
/// @traceid{SWS_PER_00362}@tracestatus{valid}
/// @uptrace{RS_PER_00002}
/// @uptrace{RS_AP_00122}
template <typename T> using SharedHandle = std::shared_ptr<T>;

}  // namespace per
}  // namespace ara

#endif  // ARA_PER_SHARED_HANDLE_H
