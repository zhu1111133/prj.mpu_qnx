#ifndef IMPL_TYPE_METAINFOTYPE_H
#define IMPL_TYPE_METAINFOTYPE_H

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_metainfotype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>
#include <ara/core/array.h>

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

using MetaInfoType = struct MetaInfoType
{
   ara::core::Array<uint8_t, 4> m_SA;
};

}

}

}

}

}

}

#endif
