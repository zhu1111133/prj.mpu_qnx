/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/otaclientpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENTPATH_HPP
#define OTACLIENTPATH_HPP

#include "commonpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
const String OTACLIENT_WORK_DIR = OTACLIENT_DIR + "/tmp";
const String VIHICLE_PACKAGE_NAME = "vehiclepkg";
const String OTACLIENT_MANIFEST_NAME = "manifest.json";
const String SW_PACKAGE_PATH = BASE_DIR + "/update.zip";
const String SECURE_CONTAINER_PATH = BASE_DIR + "/update_enc_signed.zip";
const String SECURE_ENCRYPT_CONTAINER_PATH = BASE_DIR + "/update_enc.zip";
const String SECURE_DECRYPT_CONTAINER_PATH = BASE_DIR + "/update_dec.zip";
const String SECURE_HEADER_PATH = BASE_DIR + "/update.header";
const String SECURE_ECDSA_PATH = BASE_DIR + "/update.ecdsa";
const String RSA_PATH = BASE_DIR + "/update.rsa";
const String SIGNATURE_PATH = BASE_DIR + "/sig";
// chery OEM (RSA-PSS) public key, deployed by SecRequester/CMakeLists.txt
const String RSA_PUBKEY_FILE_PATH = "/opt/app/ota_app/ota_client/bin/rsa_pubkey.pem";
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
