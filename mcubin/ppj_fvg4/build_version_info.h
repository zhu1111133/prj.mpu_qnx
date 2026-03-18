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
#define RBVINFO_BUILD_ID             { '8', '0', 'a', '1', 'd', 'a', '0', 'd', '5', '6', '9', '1', 'a', '2', '8', 'e', '8', 'a', '7', '6', 'd', '1', '4', '3', 'c', '5', '0', '1', 'c', 'e', 'e', 'b' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'b', 'o', 's', 'c', 'h', 'd', 'e', 'v', 'c', 'l', 'o', 'u', 'd', '.', 'c', 'o', 'm', '/', 'm', 'p', 'c', '4', '/', 'p', 'r', 'j', '.', 'm', 'c', 'u', '_', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { 'b', '5', '8', '5', '8', '0', '4', 'b', 'f', 'e', 'a', '2' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'n', 'o', 'n', 'e' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { '4', 'e', '6', 'f', 'f', '2', 'a', 'e', '4', '1' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', 'T', 'R', 'I', 'M', '_', '1', '.', '2', '.', '1' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
