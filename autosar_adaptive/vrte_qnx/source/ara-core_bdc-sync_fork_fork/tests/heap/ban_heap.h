// ===========================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the
// communication of its contents to others without express authorization is
// prohibited. Offenders will be held liable for the payment of damages. All
// rights reserved in the event of the grant of a patent, utility model or
// design.
// ===========================================================================
//
/// @file ban_heap.h
/// @note Usage
///       
///       Ensure that LD_PRELOAD is set:
///             export LD_PRELOAD=/path/to/libban_heap.so   
///
///       The function ara::core::Initialize behaves normally, additionally 
///       calls of an allocation function lead to an abnormal program 
///       termination after the call.
///       The function ara::core::Deinitialize behaves normally, additionally 
///       the restrictions on allocations are lifted.
//=============================================================================

#ifndef BAN_HEAP_H_
#define BAN_HEAP_H_

namespace ara {
namespace core {
namespace heap {

/// @brief Causes the program to abort when a allocation function is executed.
/// @note Do not use. Use ara::core::Initialize instead. This function is  
///       present for tool qualification purposes only.
/// @param abort : abort the program or display a message instead. 
void BanHeap(bool abort = true);

/// @brief Removes the restriction imposed by BanHeap.
/// @note Do not use. Use ara::core::Deinitialize instead.
///       This function is present for tool
///       qualification purposes only.
void PermitHeap();

}  // namespace heap
}  // namespace core
}  // namespace ara

#endif /* BAN_HEAP_H_ */
