/*!
 * \file
 *
 * \brief     contains helper classes for debugging UDS message
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_ServiceDetail.h"

// 3rd library headers

// C++ standard library headers
#include <map>
#include <string>


namespace dia {

namespace ukernel {

std::map<uint8_t, ServiceDetailItem> ServiceDetail::m_ServiceDetailMap_Svc
{
   // Diagnostic and Communication Management
   { 0x10, { true, "DSC" } },        //!< Diagnostic Session Control
   { 0x50, { true, "DSCPR" } },      //!< Diagnostic Session Control Positive Response

   { 0x11, { true, "ER" } },         //!< ECU Reset
   { 0x51, { true, "ERPR" } },       //!< ECU Reset Positive Response

   { 0x27, { true, "SA" } },         //!< Security Access
   { 0x67, { true, "SAPR" } },       //!< Security Access Positive Response

   { 0x28, { true, "CC" } },         //!< Communication Control
   { 0x68, { true, "CCPR" } },       //!< Communication Control Positive Response

   { 0x29, { true, "ARS" } },        //!< Authentication
   { 0x69, { true, "ARSPR" } },      //!< Authentication Positive Response

   { 0x3E, { true, "TP" } },         //!< Tester Present
   { 0x7E, { true, "TPPR" } },       //!< Tester Present Positive Response

   { 0x83, { true, "ATP" } },        //!< Access Timing Parameter
   { 0xC3, { true, "ATPPR" } },      //!< Access Timing Parameter Positive Response

   { 0x84, { false, "SDT" } },       //!< Secured Data Transmission
   { 0xC4, { false, "SDTPR" } },     //!< Secured Data Transmission Positive Response

   { 0x85, { true, "CDTCS" } },      //!< Control DTC Setting
   { 0xC5, { true, "CDTCSPR" } },    //!< Control DTC Setting Positive Response

   { 0x86, { true, "ROE" } },        //!< Response On Event
   { 0xC6, { true, "ROEPR" } },      //!< Response On Event Positive Response

   { 0x87, { true, "LC" } },         //!< Link Control
   { 0xC7, { true, "LCPR" } },       //!< Link Control Positive Response

   // Data Transmission
   { 0x22, { false, "RDBI" } },      //!< Read Data By Identifier
   { 0x62, { false, "RDBIPR" } },    //!< Read Data By Identifier Positive Response

   { 0x23, { false, "RMBA" } },      //!< Read Memory By Identifier
   { 0x63, { false, "RMBAPR" } },    //!< Read Memory By Identifier Positive Response

   { 0x24, { false, "RSDBI" } },     //!< Read Scaling Data By Identifier
   { 0x64, { false, "RSDBIPR" } },   //!< Read Scaling Data By Identifier Positive Response

   { 0x2A, { false, "RDBPI" } },     //!< Read Data By Periodic Identifier
   { 0x6A, { false, "RDBPIPR" } },   //!< Read Data By Periodic Identifier Positive Response

   { 0x2C, { false, "DDDI" } },      //!< Dynamically Define Data Identifier
   { 0x6C, { false, "DDDIPR" } },    //!< Dynamically Define Data Identifier Positive Response

   { 0x2E, { false, "WDBI" } },      //!< Write Data By Identifier
   { 0x6E, { false, "WDBIPR" } },    //!< Write Data By Identifier Positive Response

   { 0x3D, { false, "WMBA" } },      //!< Write Memory By Address
   { 0x7D, { false, "WMBAPR" } },    //!< Write Memory By Address Positive Response

   // Stored Data Transmission
   { 0x14, { false, "CDTCI" } },     //!< Clear Diagnostic Information
   { 0x54, { false, "CDTCIPR" } },   //!< Clear Diagnostic Information Positive Response

   { 0x19, { true, "RDTCI" } },      //!< Read Diagnostic Information
   { 0x59, { true, "RDTCIPR" } },    //!< Read Diagnostic Information Positive Response

   // Input Output Control
   { 0x2F, { false, "IOCBI" } },     //!< Input Output Control By Identifier
   { 0x6F, { false, "IOCBIPR" } },   //!< Input Output Control By Identifier Positive Response

   // Remote Activation of Routine
   { 0x31, { true, "RC" } },         //!< Routine Control
   { 0x71, { true, "RCPR" } },       //!< Routine Control Positive Response

   // Upload Download
   { 0x34, { false, "RD" } },        //!< Request Download
   { 0x74, { false, "RDPR" } },      //!< Request Download Positive Response

   { 0x35, { false, "RU" } },        //!< Request Upload
   { 0x75, { false, "RUPR" } },      //!< Request Upload Positive Response

   { 0x36, { false, "TD" } },        //!< Transfer Data
   { 0x76, { false, "TDPR" } },      //!< Transfer Data Positive Response

   { 0x37, { false, "RTE" } },       //!< Request Transfer Exit
   { 0x77, { false, "RTEPR" } },     //!< Request Transfer Exit Positive Response

   { 0xBA, { true, "TREN" } },       //!< TRace ENabler
   { 0xBB, { true, "UTIL" } },       //!< Utilities

   { 0xFA, { true, "TRENPR" } },     //!< TRace ENabler Positive Response
   { 0xFB, { true, "UTILPR" } },     //!< Utilities Positive Response

   { 0x7F, { false, "NR_SI" } }      //!< Negative Response Service Identifier
};

std::map<uint8_t, std::string> ServiceDetail::m_MnemonicMap_NRC
{
   { 0x10, "GR" },       //!< General Reject
   { 0x11, "SNS" },      //!< Service Not Supported
   { 0x12, "SFNS" },     //!< Sub-Function Not Supported
   { 0x13, "IMLOIF" },   //!< Incorrect Message Length Or Invalid Format
   { 0x14, "RTL" },      //!< Response Too Long
   { 0x21, "BRR" },      //!< Busy Repeat Request
   { 0x22, "CNC" },      //!< Conditions Not Correct
   { 0x24, "RSE" },      //!< Request Sequence Error
   { 0x25, "NRFSC" },    //!< No Response From Sub-net Component
   { 0x26, "FPEORA" },   //!< Failure Prevents Execution Of Requested Action
   { 0x31, "ROOR" },     //!< Request Out Of Range
   { 0x33, "SAD" },      //!< Security Access Denied
   { 0x35, "IK" },       //!< Invalid Key
   { 0x36, "ENOA" },     //!< Exceeded Number Of Attempts
   { 0x37, "RTDNE" },    //!< Required Time Delay Not Expired
   { 0x70, "UDNA" },     //!< Upload/Download Not Accepted
   { 0x71, "TDS" },      //!< Transfer Data Suspended
   { 0x72, "GPF" },      //!< General Programming Failure
   { 0x73, "WBSC" },     //!< Wrong Block Sequence Counter
   { 0x78, "RCRRP" },    //!< Request Correctly Received, but Response is Pending
   { 0x7E, "SFNSIAS" },  //!< Sub-Function Not Supported In Active Session
   { 0x7F, "SNSIAS" }    //!< Service Not Supported In Active Session
};

std::string ServiceDetail::m_MnemonicNotFound { "---" };

ServiceDetailItem ServiceDetail::m_ServiceDetailItemNotFound {};

} // namespace ukernel

} // namespace dia
