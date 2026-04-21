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
#define RBVINFO_BUILD_ID             { '2', '0', '9', '3', '7', '8', '1', '6', 'b', 'a', '9', 'd', '4', '8', '2', 'f', 'c', '1', '4', '2', 'd', 'b', 'e', '6', '4', '5', '3', 'f', 'b', 'd', '2', '1' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'c', 'o', 'm', '/', 'b', 'o', 's', 'c', 'h', '-', 'r', 'b', 'a', 'd', 'a', 's', '/', 'm', 'p', 'c', '4', '-', 'm', 'c', 'u', '-', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { 'd', '5', '2', '5', '4', 'd', '2', '1', '9', '0', '2', '5' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'D', 'F', 'L', '_', 'P', 'K', '2', 'C', '_', 'M', 'P', 'C', '4', '_', '1', 'B', 'O', 'X', '_', 'B', 'L', '0', '2', 'V', '4', '.', '1', '-', 'S', 'W', '2' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { 'e', '3', '5', 'b', 'e', '9', '5', 'd', 'c', '5' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'D', 'F', 'L', '_', 'P', 'K', '2', 'C', '_', 'M', 'P', 'C', '4', '_', '1', 'B', 'O', 'X', '_', 'B', 'L', '0', '2', 'V', '4', '.', '1' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
