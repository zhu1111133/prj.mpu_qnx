//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_DYNAMICACCESSLISTTYPE_H_INCLUDED
#define RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_DYNAMICACCESSLISTTYPE_H_INCLUDED
#include <ara/core/array.h>
#include <cstdint>
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_bytematchoperationtype.h"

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

namespace authentication {

// RULECHECKER_comment(1, 4, incomplete-data-member-construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using DynamicAccessListType = struct DynamicAccessListType
{
   ara::core::Array<uint8_t, 4>                                                                                bytePattern;
   ara::core::Array<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType, 4> byteMatchOperationPattern;
};

}

}

}

}

}

}
#endif // RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_IMPL_TYPE_DYNAMICACCESSLISTTYPE_H_INCLUDED
