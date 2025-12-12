// =============================================================================
//   C O P Y R I G H T
// -----------------------------------------------------------------------------
//   Copyright (C) 2022 Robert Bosch GmbH.
//   The reproduction, distribution and utilization of this file as well as the
//   communication of its contents to others without express authorization is
//   prohibited. Offenders will be held liable for the payment of damages.
//   All rights reserved in the event of the grant of a patent, utility model or
//   design.
// =============================================================================

///-----------------------------------------------------------------------------
/// This file contains the version and Sw information of the built Sw.
/// The file is intended to be under control of the customer projects and may
/// be adapted according to their needs. The responsibility of the file is
/// therefore also at the customer project.
///=============================================================================

#ifndef VINFO_H
#define VINFO_H

#define RBVINFO_BUILD_USER           { 'A', 'z', 'D', 'e', 'v', 'O' }
#define RBVINFO_BUILD_TIME            __TIME__
#define RBVINFO_BUILD_DATE            __DATE__
<<<<<<< HEAD
#define RBVINFO_BUILD_ID             { '9', '9', 'd', 'd', '0', '7', 'c', 'c', '7', '9', 'e', '0', 'f', 'b', '3', '0', '8', '9', '6', '1', '1', 'e', '5', '8', '2', '4', '9', 'e', '2', '8', '3', '3' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'b', 'o', 's', 'c', 'h', 'd', 'e', 'v', 'c', 'l', 'o', 'u', 'd', '.', 'c', 'o', 'm', '/', 'm', 'p', 'c', '4', '/', 'p', 'r', 'j', '.', 'm', 'c', 'u', '_', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { '6', '9', '5', '1', '1', 'e', '5', '6', '6', 'c', '0', '6' }
=======
#define RBVINFO_BUILD_ID             { 'f', '4', 'e', 'c', 'c', '3', '6', '8', '5', 'e', '8', 'e', '7', 'f', '7', '0', 'e', '8', '3', '1', 'd', 'a', '0', '3', 'a', 'e', '1', '6', '1', '2', '3', 'e' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'b', 'o', 's', 'c', 'h', 'd', 'e', 'v', 'c', 'l', 'o', 'u', 'd', '.', 'c', 'o', 'm', '/', 'm', 'p', 'c', '4', '/', 'p', 'r', 'j', '.', 'm', 'c', 'u', '_', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { 'a', '3', 'b', '2', '1', '3', '2', '2', '7', 'd', 'd', 'e' }
>>>>>>> c7a274b7ac (MPCGIV-12311 mcu bin sync for FVG4_2602.1.0)
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'F', 'V', 'G', '4', '_', '2', '6', '0', '2', '.', '3', '.', '0' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
<<<<<<< HEAD
#define RBVINFO_HOST_CU8             { 'd', 'a', 'e', '0', 'f', '9', '8', '6', '1', 'd' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', '2', '6', '0', '2', '.', '3', '.', '0', '.', '0' }
=======
#define RBVINFO_HOST_CU8             { 'd', '9', 'a', 'c', '6', '0', '3', '9', '2', 'b' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', '2', '6', '0', '2', '.', '1', '.', '0', '.', '0' }
>>>>>>> c7a274b7ac (MPCGIV-12311 mcu bin sync for FVG4_2602.1.0)
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
