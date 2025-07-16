/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file     typed_interface_serializer_util.h
 *
 * \\authors  This file was generated with VRTE typed interface API Generator.
 *
 * \\brief    Header file for typed interface serializer.
 *
 */
#ifndef TYPED_INTERFACE_SERIALIZER_UTIL_H
#define TYPED_INTERFACE_SERIALIZER_UTIL_H

#include <ara/core/array.h>
#include <ara/core/vector.h>
#include <ara/core/span.h>
#include <cstdint>
#include "mock_delegatee.h"
#include <gmock/gmock.h>

template<typename T, std::size_t N = 0>
class SerializerUtil_mock
   : public MockDelegatee<SerializerUtil_mock<T, N>>
{
public:
   static inline const char* GetMockName()
   {
      return "SerializerUtil_mock";
   }

   static SerializerUtil_mock& GetDelegatee()
   {
      return MockDelegatee<SerializerUtil_mock>::GetDelegatee();
   }

   // deserialize
   MOCK_METHOD3_T( deserialize, bool ( ara::core::Span<const uint8_t>, T*, size_t* ) );
   // serialize
   MOCK_METHOD3_T( serialize, bool ( uint8_t*, size_t, const T* ) );
   // computeSerializedSize
   MOCK_METHOD1_T( computeSerializedSize, size_t ( const T* ) );
};


template<typename T, std::size_t N>
class SerializerUtil_mock_array
   : public MockDelegatee<SerializerUtil_mock_array<T, N>>
{
public:
   static inline const char* GetMockName()
   {
      return "SerializerUtil_mock_array";
   }

   static SerializerUtil_mock_array& GetDelegatee()
   {
      return MockDelegatee<SerializerUtil_mock_array>::GetDelegatee();
   }

   // deserialize array
   MOCK_METHOD3_T( deserialize, bool ( ara::core::Span<const uint8_t>, ara::core::Array<T, N>*, size_t* ) );
   // serialize array
   MOCK_METHOD3_T( serialize, bool ( uint8_t*, size_t, const ara::core::Array<T, N>* ) );
   // computeSerializedSize array
   MOCK_METHOD1_T( computeSerializedSize, size_t ( const ara::core::Array<T, N>* ) );
};


template<typename T>
class SerializerUtil_mock_vector
   : public MockDelegatee<SerializerUtil_mock_vector<T>>
{
public:
   static inline const char* GetMockName()
   {
      return "SerializerUtil_mock_vector";
   }

   static SerializerUtil_mock_vector& GetDelegatee()
   {
      return MockDelegatee<SerializerUtil_mock_vector>::GetDelegatee();
   }

   // vector deserialize
   MOCK_METHOD3_T( deserialize, bool ( ara::core::Span<const uint8_t>, ara::core::Vector<T>*, size_t* ) );
   // vector serialize
   MOCK_METHOD3_T( serialize, bool ( uint8_t*, size_t, const ara::core::Vector<T>* ) );
   // computeSerializedSize vector
   MOCK_METHOD1_T( computeSerializedSize, size_t ( const ara::core::Vector<T>* ) );
};

namespace ara {

namespace diag {

namespace internal {

namespace typed_interface {

class SerializerUtil
{
public:
   // deserialize basic types + boolean
   template<typename T>
   static bool deserialize( ara::core::Span<const uint8_t> receivebuffer, T* objectp, size_t* readbytes )
   {
      return SerializerUtil_mock<T>::GetDelegatee().deserialize( receivebuffer, objectp, readbytes );
   }

   // deserialize array
   template<typename T, std::size_t N>
   static bool deserialize( ara::core::Span<const uint8_t> receivebuffer, ara::core::Array<T, N>* objectp, size_t* readbytes )
   {
      return SerializerUtil_mock_array<T, N>::GetDelegatee().deserialize( receivebuffer, objectp, readbytes );
   }

   //deserialize vector
   template<typename T>
   static bool deserialize( ara::core::Span<const uint8_t> receivebuffer, ara::core::Vector<T>* objectp, size_t* readbytes )
   {
      return SerializerUtil_mock_vector<T>::GetDelegatee().deserialize( receivebuffer, objectp, readbytes );
   }

   /****************************************************************************************************************************************************/
   // computeSerializedSize basic types + boolean
   template<typename T>
   static size_t computeSerializedSize( const T* p )
   {
      return SerializerUtil_mock<T>::GetDelegatee().computeSerializedSize( p );
   }

   // computeSerializedSize Array
   template<typename T, size_t N>
   static size_t computeSerializedSize( const ara::core::Array<T, N>* p )
   {
      return SerializerUtil_mock_array<T, N>::GetDelegatee().computeSerializedSize( p );
   }

   // computeSerializedSize Vector
   template<typename T>
   static size_t computeSerializedSize( const ara::core::Vector<T>* p )
   {
      return SerializerUtil_mock_vector<T>::GetDelegatee().computeSerializedSize( p );
   }

   /****************************************************************************************************************************************************/
   // serialize basic types + boolean
   template<typename T>
   static bool serialize( uint8_t* targetbuffer, size_t maxsize, const T* objectp )
   {
      return SerializerUtil_mock<T>::GetDelegatee().serialize( targetbuffer, maxsize, objectp );
   }

   // serialize Array
   template<typename T, std::size_t N>
   static bool serialize( uint8_t* targetbuffer, size_t maxsize, const ara::core::Array<T, N>* objectp )
   {
      return SerializerUtil_mock_array<T, N>::GetDelegatee().serialize( targetbuffer, maxsize, objectp );
   }

   // serialize Vector
   template<typename T>
   static bool serialize( uint8_t* targetbuffer, size_t maxsize, const ara::core::Vector<T>* objectp )
   {
      return SerializerUtil_mock_vector<T>::GetDelegatee().serialize( targetbuffer, maxsize, objectp );
   }
};

} // namespace typed_interface

} // namespace internal

} // namespace diag

} // namespace ara

#endif // include protection
