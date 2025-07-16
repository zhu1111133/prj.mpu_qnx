/*!
 * \file
 *
 * \brief      EventRespTx class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_engine
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_ENGINE_EVENT_RESP_TX_H_INCLUDED
#define DIA_ENGINE_EVENT_RESP_TX_H_INCLUDED

// C++ standard library headers

// project headers
#include <dia_Event.h>
#include <dia_MessageBuffer.h>


namespace dia {

namespace engine {

// event used if a diagnostic request will be responsed between plugins
class EventRespTx
   : public ukernel::Event
{
public:
   EventRespTx() = delete;

   EventRespTx( MessageBuffer* f_msgBuffer_p )
      : ukernel::Object(),
        ukernel::Event( ukernel::event::tenEventId::enEvIdRespTx ),
        m_messageBuffer_p( f_msgBuffer_p )
   {
   }

   ~EventRespTx() override
   {
      m_messageBuffer_p = nullptr;
   }

   MessageBuffer* getMsgBuffer()
   {
      return m_messageBuffer_p;
   }

protected:
   MessageBuffer* m_messageBuffer_p { nullptr };
};

} // namespace engine

} // namespace dia

#endif // DIA_ENGINE_EVENT_RESP_TX_H_INCLUDED
