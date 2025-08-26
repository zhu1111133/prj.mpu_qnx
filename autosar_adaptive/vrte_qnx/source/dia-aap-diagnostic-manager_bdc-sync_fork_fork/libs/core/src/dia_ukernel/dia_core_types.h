/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_UCORE_CORE_TYPES_H_INCLUDED
#define DIA_UCORE_CORE_TYPES_H_INCLUDED
// project headers
#include <dia_core_macros.h>
#include <dia_types.h>

// C++ standard library headers
#include <iostream>
#include <memory>
#include <string>



namespace dia {

// default thread priority and scheduling policy
#if defined ( __QNX__ )
   #if defined( DEFINE_DEFAULT_QNX_THREAD_PRIORITY )
      DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_QNX_THREAD_PRIORITY is defined" )
      constexpr int32_t DIA_DEFAULT_THREAD_PRIORITY { DEFINE_DEFAULT_QNX_THREAD_PRIORITY };
   #else // defined( DEFINE_DEFAULT_QNX_THREAD_PRIORITY )
      DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_QNX_THREAD_PRIORITY is not defined --> using 10" )
      constexpr int32_t DIA_DEFAULT_THREAD_PRIORITY { 10 };
   #endif // defined( DEFINE_DEFAULT_QNX_THREAD_PRIORITY )

   #if defined( DEFINE_DEFAULT_QNX_THREAD_SCHEDULER )
      DIA_PRAGMA_MESSAGE( "DIA_DEFAULT_THREAD_SCHEDULER is defined" )
      constexpr int32_t DIA_DEFAULT_THREAD_SCHEDULER { DEFINE_DEFAULT_QNX_THREAD_SCHEDULER };
   #else // defined( DEFINE_DEFAULT_QNX_THREAD_SCHEDULER )
      DIA_PRAGMA_MESSAGE( "DIA_DEFAULT_THREAD_SCHEDULER is not defined --> using SCHED_RR" )
      constexpr int32_t DIA_DEFAULT_THREAD_SCHEDULER { SCHED_RR };
   #endif // defined( DEFINE_DEFAULT_QNX_THREAD_SCHEDULER )
#else // defined ( __QNX__ )
   #if defined( DEFINE_DEFAULT_LINUX_THREAD_PRIORITY )
      DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_LINUX_THREAD_PRIORITY is defined" )
      constexpr int32_t DIA_DEFAULT_THREAD_PRIORITY { DEFINE_DEFAULT_LINUX_THREAD_PRIORITY };
   #else // defined( DEFINE_DEFAULT_LINUX_THREAD_PRIORITY )
      DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_LINUX_THREAD_PRIORITY is not defined --> using 0" )
      constexpr int32_t DIA_DEFAULT_THREAD_PRIORITY { 0 };
   #endif // defined( DEFINE_DEFAULT_LINUX_THREAD_PRIORITY )

   #if defined( DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER )
      DIA_PRAGMA_MESSAGE( "DIA_DEFAULT_THREAD_SCHEDULER is defined" )
      constexpr int32_t DIA_DEFAULT_THREAD_SCHEDULER { DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER };
   #else // defined( DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER )
      DIA_PRAGMA_MESSAGE( "DIA_DEFAULT_THREAD_SCHEDULER is not defined --> using SCHED_OTHER" )
      constexpr int32_t DIA_DEFAULT_THREAD_SCHEDULER { SCHED_OTHER };
   #endif // defined( DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER )
#endif // defined ( __QNX__ )

// not in namespace ukernel intended
enum dia_enProtocol : uint8_t
{
   DIA_EN_PROTOCOL_UNKNOWN = 0U,
   DIA_EN_PROTOCOL_UDS,
   DIA_EN_PROTOCOL_COUNT
};

constexpr uint8_t DIA_C_U8_UDS_SERVICE_SUPPORTED { 0x00U };
constexpr uint8_t DIA_C_U8_UDS_SERVICE_PARTLY_SUPPORTED { 0x01U };
constexpr uint8_t DIA_C_U8_UDS_SERVICE_NOT_SUPPORTED { 0x02U };
constexpr uint8_t DIA_C_U8_UDS_SERVICE_SUPPORTED_SELECTIVELY { 0x03U };

constexpr uint8_t DIA_C_U8_MAX_SESSIONS { 10U };
constexpr uint8_t DIA_C_U8_MAX_ARGS { 5U };

//! \ TODO: Currently not use and after implementation the comments have to be adjusted.
constexpr uint8_t DIA_C_U8_RUNLEVEL_1 { 0x01U }; // app has passed bOnInit()
constexpr uint8_t DIA_C_U8_RUNLEVEL_2 { 0x02U }; // app has reached NORMAL
constexpr uint8_t DIA_C_U8_RUNLEVEL_3 { 0x03U };


// \TODO clarify if the reinterpret_cast is correct or should it be a static_cast
template<typename T> T* UnsafeVoidCast( tCookieType& v )
{
   return reinterpret_cast<T*>( v );
}

template<typename T> T VoidCast( tArgsType& v )
{
   return static_cast<T>( v );
}

template<typename T> T VoidCast( tArgsType const& v )
{
   return static_cast<T>( v );
}

template< > inline uint32_t VoidCast( tArgsType& v )
{
   return static_cast<uint32_t>( v & 0xffffffffU );
}

template< > inline uint32_t VoidCast( tArgsType const& v )
{
   return static_cast<uint32_t>( v & 0xffffffffU );
}

template< > inline uint16_t VoidCast( tArgsType& v )
{
   return static_cast<uint16_t>( v & 0xffffU );
}

template< > inline uint16_t VoidCast( tArgsType const& v )
{
   return static_cast<uint16_t>( v & 0xffffU );
}

template< > inline uint8_t VoidCast( tArgsType& v )
{
   return static_cast<uint8_t>( v & 0xffU );
}

template< > inline uint8_t VoidCast( tArgsType const& v )
{
   return static_cast<uint8_t>( v & 0xffU );
}

inline bool isArgEmpty( tArgsType a )
{
   return( 0 == a );
}

inline bool isCookieEmpty( tCookieType c )
{
   return( 0 == c );
}

//! Helper structure
struct UDSMsgLengthInfo_t
{
   int32_t     baseType_size { 0 };                 //!< Size of the base type
   int32_t     maxNumberOfElements { 0 };           //!< maximum number of elements
   int32_t     arraySizeSemantics { 0 };            //!< 0: fixed size, 1: variable size
   int32_t     bitOffset { 0 };                     //!< Bit Offset from begin to this parameter
   const char* shortName { nullptr };               //!< Short name

   bool        baseType_size_valid { false };       //!<
   bool        maxNumberOfElements_valid { false }; //!<
   bool        arraySizeSemantics_valid { false };  //!<
   bool        bitOffset_valid { false };           //!<
   bool        shortName_valid { false };           //!<
   uint32_t    minMessagePayloadLength { 0U };
   uint32_t    maxMessagePayloadLength { 0U };
};

namespace ukernel {

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CORE_TYPES_H_INCLUDED
