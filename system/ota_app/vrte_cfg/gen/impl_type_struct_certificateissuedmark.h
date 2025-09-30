#ifndef IMPL_TYPE_STRUCT_CERTIFICATEISSUEDMARK_H
#define IMPL_TYPE_STRUCT_CERTIFICATEISSUEDMARK_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_certificateissuedmark.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_enum_certificateissuedmark.h"
#include "impl_type_enum_firstcertificationmark.h"
#include "impl_type_enum_sklearnflag.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_CertificateIssuedMark = struct Struct_CertificateIssuedMark {
                                        Enum_FirstCertificationMark m_FirstCertificationMark;
                                        Enum_CertificateIssuedMark m_CertificateIssuedMark;
                                        Enum_SKLearnFlag m_SKLearnFlag;
                                      };

#endif

