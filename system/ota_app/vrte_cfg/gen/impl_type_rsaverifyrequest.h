#ifndef IMPL_TYPE_RSAVERIFYREQUEST_H
#define IMPL_TYPE_RSAVERIFYREQUEST_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_rsaverifyrequest.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "impl_type_rsa_public_key_list.h"
#include "impl_type_rsaalrorithm.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using rsaverifyrequest = struct rsaverifyrequest {
                            rsa_public_key_list key_id;
                            rsaalrorithm sig_alg;
                            ara::core::Vector<uint8_t> hash_str;
                            ara::core::Vector<uint8_t> sig_str;
                          };

#endif

