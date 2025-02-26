/*!
 * \file       dia_ByteBuffer.h
 *
 * \brief      Byte buffer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_UKERNEL_DIA_BYTEBUFFER_H_INCLUDED
#define DIA_UKERNEL_DIA_BYTEBUFFER_H_INCLUDED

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

   ByteBuffer( const ByteBuffer& /*f_buffer*/ )
   {
   }

   ByteBuffer( ByteBuffer&& /*f_buffer*/ )
   {
   }

   ByteBuffer( uint8_t /*f_Data*/[], size_t /*f_Length*/ )
   {
   }

   ByteBuffer( const std::vector<uint8_t>& /*f_rVec*/ )
   {
   }

   ByteBuffer( std::shared_ptr<std::vector<uint8_t>> /*f_spVec*/ )
   {
   }

   // ByteBuffer& operator =( const ByteBuffer& f_buffer )
   // {
   // }

   virtual ~ByteBuffer()
   {
   }

   MOCK_CONST_METHOD0( empty, bool() );
   MOCK_CONST_METHOD0( size, size_t() );

   MOCK_METHOD0( getRawData, const std::shared_ptr<std::vector<uint8_t>>() );
   MOCK_METHOD1( at, uint8_t( uint32_t const ) );

   MOCK_METHOD1( assignData, tDiaResult( std::shared_ptr<std::vector<uint8_t>> ) );
};

} // namespace ukernel

} // namespace dia

#endif /* DIA_UKERNEL_DIA_BYTEBUFFER_H_INCLUDED */
