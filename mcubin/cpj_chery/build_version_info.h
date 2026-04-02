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
#define RBVINFO_BUILD_ID             { '3', '5', 'f', '7', '9', 'b', 'a', '8', '6', '6', '4', 'd', 'e', 'd', '8', 'c', '5', '1', '7', '8', '1', 'f', '4', 'f', 'f', '6', '7', '6', '7', '4', 'e', '7' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'c', 'o', 'm', '/', 'b', 'o', 's', 'c', 'h', '-', 'r', 'b', 'a', 'd', 'a', 's', '/', 'm', 'p', 'c', '4', '-', 'm', 'c', 'u', '-', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { 'd', '2', '6', '5', '1', '2', 'a', '4', '9', '8', '1', '2' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'F', 'V', 'G', '4', '_', 'T', 'R', 'I', 'M', '_', '1', '.', '3', '.', '2' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { 'b', '5', 'f', '0', '3', 'a', '8', '2', 'a', 'f' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', 'T', 'R', 'I', 'M', '_', '1', '.', '3', '.', '1' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
