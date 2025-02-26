#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_IMPL_TYPE_SNAPSHOTDATAIDENTIFIERTYPE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_IMPL_TYPE_SNAPSHOTDATAIDENTIFIERTYPE_H_INCLUDED

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_snapshotdataidentifiertype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_bytevectortype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

using SnapshotDataIdentifierType = struct SnapshotDataIdentifierType
{
   uint16_t                                                                           m_dataIdentifer;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::ByteVectorType m_dataElements;
};

}

}

}

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_IMPL_TYPE_SNAPSHOTDATAIDENTIFIERTYPE_H_INCLUDED
