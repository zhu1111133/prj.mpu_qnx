

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/


#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include <cstdint>
#include "impl_type_crypresult.h"
#include "impl_type_hashalgorithm.h"
#include "impl_type_keyid.h"
#include "impl_type_keyopcode.h"
#include "impl_type_lifecyclestate.h"
#include "impl_type_op_status.h"
#include "impl_type_rsaalrorithm.h"
#include "impl_type_secaccverifyrequest.h"
#include "impl_type_signaturekeytype.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "impl_type_getkeystate.h"
#include "impl_type_getseedresult.h"
#include "impl_type_keyinjectionresult.h"
#include "impl_type_oemsaresponse.h"
#include "impl_type_pubkey_sum.h"
#include "impl_type_rsaverifyrequest.h"
#include "impl_type_secureflagresult.h"
#include "impl_type_vector_keyinjectionreturncode_t.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {



} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com


#endif // SERVICE_SECMANAGERINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
