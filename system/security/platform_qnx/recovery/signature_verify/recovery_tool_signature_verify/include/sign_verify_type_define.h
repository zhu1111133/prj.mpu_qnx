#ifndef SIGN_VERIFY_TYPE_DEFINE_H
#define SIGN_VERIFY_TYPE_DEFINE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_crypresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>
#include <vector>
#include <string>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using crypresult = enum class crypresult:uint8_t {
                      SUCCESS = 0U, 
                      FAILURE = 1U
                    };
using hashalgorithm = enum class hashalgorithm:uint8_t {
                         SHA_256 = 0U, 
                         SHA_512 = 1U
                       };
using gethashrequest = struct gethashrequest {
                          hashalgorithm hash_alg;
                          std::string file_path;
                        };
using gethashresult = struct gethashresult {
                         std::vector<uint8_t> hashValue;
                         crypresult result;
                       };
using rsaalrorithm = enum class rsaalrorithm:uint8_t {
                        RSA_3072 = 0U, 
                        RSA_4096 = 1U
                      };
using rsa_public_key_list = enum class rsa_public_key_list:uint8_t {
                               SECURE_FLASH_PUB_KEY = 0U
                             };
using rsaverifyrequest = struct rsaverifyrequest {
                            rsa_public_key_list key_id;
                            rsaalrorithm sig_alg;
                            std::vector<uint8_t> hash_str;
                            std::vector<uint8_t> sig_str;
                          };

#endif
