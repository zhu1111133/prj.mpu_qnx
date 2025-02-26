//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file SharedMemLayout.h
//==================================================================================

#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_

#include <cstddef>

#include "TsyncConfigTypes.h"

namespace ara {
namespace tsync {

constexpr std::size_t kSharedMemPageSize = 4096;
constexpr std::size_t kSharedMemTimebaseDataOffset = 0;
constexpr std::size_t kSharedMemTimebaseConfigOffset = 2048;
constexpr std::size_t kSharedMemTimebaseConsumerConfigOffset =
    kSharedMemTimebaseConfigOffset + (kSharedMemTimebaseConfigOffset % std::alignment_of<TsyncConsumerConfig>());
constexpr std::size_t kSharedMemTimebaseProviderConfigOffset =
    kSharedMemTimebaseConsumerConfigOffset + sizeof(TsyncConsumerConfig) +
    ((kSharedMemTimebaseConsumerConfigOffset + sizeof(TsyncConsumerConfig)) % std::alignment_of<TsyncProviderConfig>());

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_