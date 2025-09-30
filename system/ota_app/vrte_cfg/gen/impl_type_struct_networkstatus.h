#ifndef IMPL_TYPE_STRUCT_NETWORKSTATUS_H
#define IMPL_TYPE_STRUCT_NETWORKSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_networkstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_enum_dataconnection.h"
#include "impl_type_enum_mobilenetworktype.h"
#include "impl_type_enum_roaming.h"
#include "impl_type_enum_simcardregistraionstatus.h"
#include "impl_type_integer_signalstrength.h"
#include "impl_type_strvar_routeripaddress.h"
#include "impl_type_strvar_vpnipaddress.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_NetworkStatus = struct Struct_NetworkStatus {
                                Enum_DataConnection m_DataConnection;
                                Enum_SimCardRegistraionStatus m_SimCardRegistraionStatus;
                                Enum_MobileNetworkType m_MobileNetworkType;
                                Enum_Roaming m_Roaming;
                                Integer_SignalStrength m_SignalStrength;
                                StrVar_RouterIPAddress m_RouterIPAddress;
                                StrVar_VPNIPAddress m_VPNIPAddress;
                              };

#endif

