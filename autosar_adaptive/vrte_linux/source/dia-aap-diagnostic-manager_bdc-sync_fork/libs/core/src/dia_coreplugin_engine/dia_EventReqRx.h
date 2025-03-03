/*!
 * \file
 *
 * \brief      EventReqRx Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_engine
 *
 * \copyright  (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_ENGINE_EVENT_REQ_RX_H_INCLUDED
#define DIA_ENGINE_EVENT_REQ_RX_H_INCLUDED

// C++ standard library headers

// project headers
#include <dia_Event.h>
#include <dia_MessageBuffer.h>


namespace dia {

namespace engine {

// event used if a diagnostic request is received from an outside source
class EventReqRx
   : public ukernel::Event
{
public:
   EventReqRx() = delete;

   EventReqRx( MessageBuffer* f_poMsgBuffer )
      : ukernel::Object(),
        ukernel::Event( ukernel::event::enEvIdReqRx ),
        m_pMessageBuffer( f_poMsgBuffer )
   {
   }

   ~EventReqRx() override
   {
      m_pMessageBuffer = nullptr;
   }

   MessageBuffer* poMsgBuffer()
   {
      return m_pMessageBuffer;
   }

protected:
   MessageBuffer* m_pMessageBuffer { nullptr };
};

} // namespace engine

} // namespace dia

#endif // DIA_ENGINE_EVENT_REQ_RX_H_INCLUDED
