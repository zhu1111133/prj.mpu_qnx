//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_BYTEBUFFER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_BYTEBUFFER_H_INCLUDED

#include <dia_core.h>
#include <vector>

#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class ByteBuffer
{
public:
   ByteBuffer()
   {
   }

   ByteBuffer( const ByteBuffer& )
   {
   }

   ByteBuffer( ByteBuffer&& )
   {
   }

   ByteBuffer( uint8_t [], size_t )
   {
   }

   ByteBuffer( const std::vector<uint8_t>& )
   {
   }

   ByteBuffer( std::shared_ptr<std::vector<uint8_t>> )
   {
   }

   virtual ~ByteBuffer()
   {
   }

   MOCK_METHOD( bool, empty, ( ), ( const ) );
   MOCK_METHOD( size_t, size, ( ), ( const ) );

   MOCK_METHOD( const std::shared_ptr<std::vector<uint8_t>>, getRawData, ( ) );
   MOCK_METHOD( uint8_t, at, ( uint32_t const ) );

   MOCK_METHOD( tDiaResult, assignData, ( std::shared_ptr<std::vector<uint8_t>> ) );
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_BYTEBUFFER_H_INCLUDED
