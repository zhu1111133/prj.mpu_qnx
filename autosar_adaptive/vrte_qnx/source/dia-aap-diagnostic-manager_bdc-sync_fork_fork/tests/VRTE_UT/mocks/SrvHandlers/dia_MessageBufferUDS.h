/*!
 * \file    dia_MessageBufferUDS.h
 *
 * \class   MessageBufferUDS
 *
 * \brief  	Mock for MessageBufferUDS Class
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_MESSAGEBUFFERUDS_MOCK_H_
#define DIA_MESSAGEBUFFERUDS_MOCK_H_

#include <dia_MessageBuffer.h>

namespace dia {
namespace engine {

class MessageBufferUDS: public MessageBuffer {
public:
	MessageBufferUDS():MessageBuffer(){};
	~MessageBufferUDS(){};
	MessageBufferUDS ( const uint8_t byteBuffer[], uint16_t length,
	        tFuncSendResponse funcResponseSend): MessageBuffer(){};
	MOCK_CONST_METHOD0(bIsInternalRequest, bool ( void ));
};


}
}

#endif // include protection
