// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2023-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_

#include <cstddef>

#include "TsyncConfigTypes.h"

namespace ara {
namespace tsync {

constexpr std::size_t kSharedMemPageSize = 4096u;
constexpr std::size_t kSharedMemTimebaseDataOffset = 0u;
constexpr std::size_t kSharedMemTimebaseConfigOffset = 2048u;

constexpr std::size_t kSharedMemTimebaseDomainConfigOffset = kSharedMemTimebaseConfigOffset;
constexpr std::size_t kSharedMemTimebaseConsumerConfigOffset = kSharedMemTimebaseDomainConfigOffset + 512;
constexpr std::size_t kSharedMemTimebaseProviderConfigOffset = kSharedMemTimebaseConsumerConfigOffset + 512;

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMLAYOUT_H_