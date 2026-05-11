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
#define RBVINFO_BUILD_ID             { '4', '4', '5', '3', 'b', '0', '8', '9', '1', '2', 'b', 'a', '8', 'c', 'd', '9', '3', '9', 'a', 'b', '5', '6', 'e', '8', '0', 'f', '1', 'a', 'c', '1', '0', '4' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'c', 'o', 'm', '/', 'b', 'o', 's', 'c', 'h', '-', 'r', 'b', 'a', 'd', 'a', 's', '/', 'm', 'p', 'c', '4', '-', 'm', 'c', 'u', '-', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { '8', '9', '0', '2', '4', '5', 'f', 'd', '2', 'b', '5', '3' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'n', 'o', 'n', 'e' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { '3', '8', '8', '7', 'c', '6', 'e', '7', '4', '3' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'C', 'P', 'J', '_', 'C', 'H', 'E', 'R', 'Y', '_', 'E', '0', 'V', 'A', '_', 'D', 'V', '_', 'T', 'E', 'S', 'T', 'I', 'N', 'G' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
