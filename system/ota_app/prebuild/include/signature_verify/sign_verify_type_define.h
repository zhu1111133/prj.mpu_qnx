#ifndef SIGN_VERIFY_TYPE_DEFINE_H
#define SIGN_VERIFY_TYPE_DEFINE_H

#include <cstdint>
#include <vector>
#include <string>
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
