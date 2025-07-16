//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef DIA_MESSAGEBUFFERUDS_MOCK_H_
#define DIA_MESSAGEBUFFERUDS_MOCK_H_

#include <dia_MessageBuffer.h>

namespace dia {

namespace engine {

class MessageBufferUDS
   : public MessageBuffer
{
public:
   MessageBufferUDS()
      : MessageBuffer()
   {
   }

   ~MessageBufferUDS()
   {
   }

   MessageBufferUDS( const uint8_t*, uint16_t, tFuncSendResponse )
      : MessageBuffer()
   {
   }

   bool bIsInternalRequest( void ) const
   {
      return false;
   }
};

}

}

#endif // include protection
