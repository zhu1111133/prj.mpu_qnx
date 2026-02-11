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
#define RBVINFO_BUILD_ID             { 'a', 'f', 'b', '0', '0', '0', '2', '1', 'd', '4', '9', 'f', 'a', 'a', '9', '7', 'e', '3', 'd', '2', '3', '8', '3', 'a', '7', '3', '3', 'a', 'b', '8', '9', '2' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'b', 'o', 's', 'c', 'h', 'd', 'e', 'v', 'c', 'l', 'o', 'u', 'd', '.', 'c', 'o', 'm', '/', 'm', 'p', 'c', '4', '/', 'p', 'r', 'j', '.', 'm', 'c', 'u', '_', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { '8', 'c', 'c', '2', 'e', 'f', '7', 'b', 'e', 'e', '5', 'c' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'D', 'F', 'L', '_', 'L', '4', '2', 'P', '_', 'M', 'P', 'C', '4', '_', '2', 'B', 'O', 'X', '_', 'B', 'L', '0', '2', 'V', '1' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { '0', 'c', '9', '1', 'a', '8', '8', 'a', '2', 'a' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', '2', '6', '0', '2', '.', '4', '.', '0', '.', '0' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
