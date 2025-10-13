#ifndef IMPL_TYPE_REACTIONIDLISTITEM_H
#define IMPL_TYPE_REACTIONIDLISTITEM_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_reactionidlistitem.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "impl_type_ereactionidcomstatus.h"
#include "impl_type_ereactionidenablecondition.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ReactionIdListItem = struct ReactionIdListItem {
                              ara::core::Vector<uint8_t> REACTION_ID_STATUS;
                              EReactionIdComStatus REACTION_ID_COM_STATUS;
                              EReactionIdEnableCondition REACTION_ID_ENABLE_CONDITON;
                            };

#endif

