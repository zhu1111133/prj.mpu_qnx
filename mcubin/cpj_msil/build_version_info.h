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
#define RBVINFO_BUILD_ID             { 'f', '0', 'd', '1', 'c', 'c', 'd', '8', '9', '2', '0', '9', 'e', 'b', '7', 'e', 'e', '9', '4', 'c', '0', 'e', '9', 'b', '4', '9', '3', 'd', '8', 'd', '4', '7' }
#define RBVINFO_GIT_REPO             { 'h', 't', 't', 'p', 's', ':', '/', '/', 'g', 'i', 't', 'h', 'u', 'b', '.', 'b', 'o', 's', 'c', 'h', 'd', 'e', 'v', 'c', 'l', 'o', 'u', 'd', '.', 'c', 'o', 'm', '/', 'm', 'p', 'c', '4', '/', 'p', 'r', 'j', '.', 'm', 'c', 'u', '_', 'b', 's', 'w' }
#define RBVINFO_BUILD_GIT_COMMIT_ID  { '6', '6', 'c', '8', '1', '5', 'b', '3', '0', 'b', '3', 'a' }
#define RBVINFO_STATUS_SW            0x00
#define RBVINFO_STATUS_TOOLS         0x00
#define RBVINFO_BUILD_TYPE           0x55
#define RBVINFO_RESERVED             0xFF
#define RBVINFO_TAG_CU8              { 'n', 'o', 'n', 'e' }
#define RBVINFO_VARIANT_CU8          { 'u', 'n', 'k', 'n', 'o', 'w', 'n' }
#define RBVINFO_HOST_CU8             { 'e', 'e', 'e', 'a', 'e', '9', 'b', '8', '5', '7' }
#define RBVINFO_SEPARATOR_CU8        0x2E
#define RBVINFO_CUSTSWID_CU8         { 'F', 'V', 'G', '4', '_', 'T', 'R', 'I', 'M', '_', '1', '.', '1', '.', '1' }
#define RBVINFO_ANTENNA_CU8          { 'u' }

#endif
