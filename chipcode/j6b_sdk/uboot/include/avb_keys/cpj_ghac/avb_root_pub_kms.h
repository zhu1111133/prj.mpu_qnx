/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * avb_keys/cpj_ghac/avb_root_pub_kms.h
 * AVB root public key for KMS ON builds -- cpj_ghac project.
 *
 * TODO: Populate this file with the RSA-4096 public key bytes for cpj_ghac.
 *
 * Steps to generate:
 *   1. Obtain RSA_4096_pub_for_kms.pem for cpj_ghac from the keystore.
 *   2. python3 avbtool.py extract_public_key --key RSA_4096_pub_for_kms.pem \
 *              --output avb_pubkey.bin
 *   3. xxd -i avb_pubkey.bin
 *   4. Replace the #error below with:
 *        static unsigned char avb_root_pub[1032] = { <xxd output> };
 */
#error "cpj_ghac/avb_root_pub_kms.h: KMS public key not yet populated -- see header comment."
