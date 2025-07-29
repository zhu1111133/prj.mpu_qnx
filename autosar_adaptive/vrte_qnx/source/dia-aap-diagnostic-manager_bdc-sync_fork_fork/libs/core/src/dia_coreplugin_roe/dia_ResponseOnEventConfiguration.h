/*!
 * \file       dia_ResponseOnEventConfiguration.h
 *
 * \brief      ROE Configuration abstractions
 *
 * \details    ROE Configuration abstractions
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_RESPONSE_ON_EVENT_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_RESPONSE_ON_EVENT_CONFIGURATION_H_INCLUDED


#include "dia_ResponseOnEventTypes.h"

#include <cstdint>

namespace dia {

namespace roe {

struct ResponseOnEventConfiguration
{
   uint32_t        m_msResponseOnEventSchedulerRate { 0U };                  //!< rate of all schedulers of ROE
   uint32_t        m_maxNumChangeOfDataIdentifierEvents { 0U };              //!< maximum number of changeOfDataIdentifier accepted
   uint32_t        m_maxSupportedDIDLength { 0U };                           //!< max number of bytes a monitor DID can have
   bool            m_isEventWindowTimeConfigured { false };                  //!< if event window time is configured or not
   EventWindowType m_eventWindowTime { EventWindowType::unknownWindowTime }; //!< event window time
};

} //roe

} //dia

#endif
