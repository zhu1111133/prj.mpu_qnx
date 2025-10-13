#ifndef IMPL_TYPE_ICC_STRT_HPAFCNOPERATING_H
#define IMPL_TYPE_ICC_STRT_HPAFCNOPERATING_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_hpafcnoperating.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_hpaoperationid.h"
#include "impl_type_icc_enum_hpaslotsearchoperationid.h"
#include "impl_type_icc_enum_hpaundooperationid.h"
#include "impl_type_icc_enum_learnoperationid.h"
#include "impl_type_icc_uint16_selectslotid.h"
#include "impl_type_icc_uint8_selectpathid.h"
#include "impl_type_icc_strt_hpapathoperation.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_HpaFcnOperating = struct ICC_strt_HpaFcnOperating {
                                    ICC_enum_HPAOperationId m_HPAOperationId;
                                    ICC_enum_LearnOperationId m_HPALearnOperationId;
                                    ICC_strt_HPAPathOperation m_HPAPathOperation;
                                    ICC_uint16_SelectSlotID m_SelectSlotId;
                                    ICC_uint8_SelectPathId m_SelectPathId;
                                    ICC_enum_HPAUndoOperationID m_HPAUndoOperationID;
                                    ICC_enum_HPASlotSearchOperationID m_HPASlotSearchOperationID;
                                  };

#endif

