//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_METAINFOTYPE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_METAINFOTYPE_H_INCLUDED

#include <ara/core/array.h>
#include <cstdint>
#include "impl_type_string.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_contexttype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_tatype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

struct MetaInfoType
{
   MetaInfoType()
      :      m_Context( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication ),
             m_SA( { '0', '0', '0', '0' } ),
             m_TA( { '0', '0', '0', '0' } ),
             m_TAType( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid ),
             m_RequestHandle( { '\0', '\0', '\0', '\0', '\0', '\0' } ),
             m_LocalIP( { '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' } ),
             m_LocalPort( { '\0', '\0', '\0', '\0', '\0', '\0' } ),
             m_RemoteIP( { '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' } ),
             m_RemotePort( { '\0', '\0', '\0', '\0', '\0', '\0' } ),
             m_Dtc( { '0', '0', '0', '0', '0', '0' } )
   {
   }

   MetaInfoType( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType context, ara::core::Array<uint8_t, 4> sourceAddress, ara::core::Array<uint8_t, 4> targetAddress, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType targetAddressType, ara::core::Array<uint8_t, 6> requestHandle, ara::core::Array<uint8_t, 46> localIP, ara::core::Array<uint8_t, 6> localPort, ara::core::Array<uint8_t, 46> remoteIP, ara::core::Array<uint8_t, 6> remotePort, ara::core::Array<uint8_t, 6> dtc )
      : m_Context( context ),
        m_SA( sourceAddress ),
        m_TA( targetAddress ),
        m_TAType( targetAddressType ),
        m_RequestHandle( requestHandle ),
        m_LocalIP( localIP ),
        m_LocalPort( localPort ),
        m_RemoteIP( remoteIP ),
        m_RemotePort( remotePort ),
        m_Dtc( dtc )
   {
   }

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType m_Context;

   ara::core::Array<uint8_t, 4>                                                m_SA;
   ara::core::Array<uint8_t, 4>                                                m_TA;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType      m_TAType;
   ara::core::Array<uint8_t, 6>                                                m_RequestHandle;
   ara::core::Array<uint8_t, 46>                                               m_LocalIP;
   ara::core::Array<uint8_t, 6>                                                m_LocalPort;
   ara::core::Array<uint8_t, 46>                                               m_RemoteIP;
   ara::core::Array<uint8_t, 6>                                                m_RemotePort;
   ara::core::Array<uint8_t, 6>                                                m_Dtc;
};

using MetaInfoType = struct MetaInfoType;

}

}

}

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_METAINFOTYPE_H_INCLUDED
