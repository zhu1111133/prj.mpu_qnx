/*!
 * \file
 *
 * \brief     contains helper classes for debugging UDS message
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MESSAGEBUFFER_UDS_WRAPPER_H_INCLUDED
#define DIA_MESSAGEBUFFER_UDS_WRAPPER_H_INCLUDED

#include <dia_ServiceDetail.h>

namespace dia {

namespace engine {

class MessageBufferUDS;

class MessageBufferUDSWrapper
{
public:
   MessageBufferUDSWrapper( engine::MessageBufferUDS const* const pMsgBufferUDS )
      : m_pMsgBufferUDS( pMsgBufferUDS )
   {
   }

   std::string getTranslation() const;
   bool getServiceHasSubfunction( uint8_t const f_SID ) const;

private:
   MessageBufferUDS const* const m_pMsgBufferUDS;
   static ukernel::ServiceDetail m_ServiceDetail;
};

} // namespace engine

} // namespace dia
#endif // DIA_MESSAGEBUFFER_UDS_WRAPPER_H_INCLUDED
