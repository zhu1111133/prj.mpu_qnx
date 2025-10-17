//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: IPPC
//  Target systems: cross platform
//       Compilers: ISO C compliant or higher
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Balazs Bellon
//  Department: XC-AS/EPS1
//=============================================================================
/// @file  ippc_hw.h
//=============================================================================

#ifndef IPPC_HW_H
#define IPPC_HW_H

#include <stddef.h>
#include <stdint.h>

//use a 64bit uint as a cross arch ptr
typedef uint64_t IPPC_XARCH_PTR;

#define CAST_XAPTR_TO_PTR(type_t, value) ((type_t)((size_t)(value)))
#define CAST_PTR_TO_XAPTR(value) ((IPPC_XARCH_PTR)((size_t)(value)))

//cache line size is 32 bytes for the Cortex R5 and 64 bytes for the Cortex A72
//the larger cache line size needs to be chosen, so define this as 64 bytes
#define IPPC_CACHELINE_SIZE (64U)

// #if defined(__x86_64__) || defined(__i386__)
// #warning "__QNX__ is defined kyv5kor"
// X86_64 is strongly ordered / caching is not supported from the library
// static inline void IPPC_MEMORY_BARRIER(void)                           { }
// static inline void IPPC_SYNC_BARRIER(void)                             { }
// static inline void IPPC_CACHE_CLEAN(const void* const f_ptr, const size_t f_size)    { (void)f_ptr; (void)f_size; }
// static inline void IPPC_CACHE_CLEANINV(const void* const f_ptr, const size_t f_size) { (void)f_ptr; (void)f_size; }
// static inline void IPPC_CACHE_INV(void* const f_ptr, const size_t f_size)      { (void)f_ptr; (void)f_size; }
// #else
// #warning "__QNX__ is defined kyv5kor1"
extern void ippc_DCacheCleanByAddrPoC(const void* const f_ptr, const size_t f_size);
extern void ippc_DCacheCleanInvByAddrPoC(const void* const f_ptr, const size_t f_size);
extern void ippc_DCacheInvByAddrPoC(void* const f_ptr, const size_t f_size);

// #ifdef __ghs__
// #include <arm_ghs.h>
// // #warning "__QNX__ is defined kyv5kor2"
// static inline void IPPC_MEMORY_BARRIER(void)                            { __DMB(); }
// static inline void IPPC_SYNC_BARRIER(void)                              { __DSB(); }
// #else
// #warning "__QNX__ is defined kyv5kor3"
static inline void IPPC_MEMORY_BARRIER(void)                            { asm volatile("dmb sy": : : "memory"); }
static inline void IPPC_SYNC_BARRIER(void)                              { asm volatile("dsb sy": : : "memory"); }
// #endif //__ghs__
static inline void IPPC_CACHE_CLEAN(const void* const f_ptr, const size_t f_size)     { ippc_DCacheCleanByAddrPoC   (f_ptr, f_size); }
static inline void IPPC_CACHE_CLEANINV(const void* const f_ptr, const size_t f_size)  { ippc_DCacheCleanInvByAddrPoC(f_ptr, f_size); }
static inline void IPPC_CACHE_INV(void* const f_ptr, const size_t f_size)       { ippc_DCacheInvByAddrPoC     (f_ptr, f_size); }
// #endif //defined(__x86_64__) || defined(__i386__)

#endif //IPPC_HW_H
