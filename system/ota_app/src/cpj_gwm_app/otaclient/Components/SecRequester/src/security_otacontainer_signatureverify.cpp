#include <string>
#include <iostream>
#include <sstream>
#include <memory>
#include <vector>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <openssl/param_build.h>
#include <openssl/core_names.h>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <hb_st_key_manager.h>
#include <hsm_crypto_interface.h>
#include "security_otacontainer_signatureverify.hpp"
 
#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */
 
// PRQA S 2442, 5003, 5225, 4283, 4741, 3803, 5017 EOF
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 5225 # QNX can handle dynamic memory allocation
// 4283 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4741 # OpenSSL APIs require explicit error handling and cleanup, which is implemented correctly in this code
// 3803 # Considered for deinitialization and cleanup
// 5017 # memcpy required for raw byte copy into flexible array member payload and memset for secure zeroing of sensitive data
namespace bosch {
namespace bsw {
namespace otaclient {

/*ECDSA root pub key*/
constexpr uint8_t rootPubKey[178] = {0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x50, 0x55, 0x42,
        0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A, 0x4D, 0x46, 0x6B, 0x77, 0x45,
        0x77, 0x59, 0x48, 0x4B, 0x6F, 0x5A, 0x49, 0x7A, 0x6A, 0x30, 0x43, 0x41, 0x51, 0x59, 0x49, 0x4B, 0x6F, 0x5A, 0x49,
         0x7A, 0x6A, 0x30, 0x44, 0x41, 0x51, 0x63, 0x44, 0x51, 0x67, 0x41, 0x45, 0x50, 0x67, 0x73, 0x31, 0x39, 0x5A, 0x71,
          0x6E, 0x2F, 0x35, 0x33, 0x66, 0x2B, 0x45, 0x78, 0x53, 0x37, 0x65, 0x64, 0x53, 0x31, 0x4E, 0x5A, 0x4B, 0x71, 0x67,
           0x59, 0x58, 0x0A, 0x7A, 0x4C, 0x74, 0x4E, 0x37, 0x59, 0x63, 0x2F, 0x6D, 0x2B, 0x6A, 0x4B, 0x73, 0x58, 0x6F, 0x35,
            0x77, 0x71, 0x57, 0x52, 0x72, 0x66, 0x4D, 0x42, 0x48, 0x32, 0x4B, 0x6F, 0x6A, 0x44, 0x45, 0x4D, 0x7A, 0x45, 0x57,
            0x55, 0x68, 0x74, 0x64, 0x67, 0x58, 0x2F, 0x34, 0x47, 0x2F, 0x66, 0x66, 0x4E, 0x56, 0x6D, 0x30, 0x38, 0x76, 0x6C,
            0x2F, 0x54, 0x63, 0x77, 0x3D, 0x3D, 0x0A, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x50, 0x55, 0x42,
            0x4C, 0x49, 0x43, 0x20, 0x4B, 0x45, 0x59, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0A};

/*GWM RSA-2048 root cert*/
constexpr uint8_t rootCert[] = {
  0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x42, 0x45, 0x47, 0x49, 0x4e, 0x20, 0x43,
  0x45, 0x52, 0x54, 0x49, 0x46, 0x49, 0x43, 0x41, 0x54, 0x45, 0x2d, 0x2d,
  0x2d, 0x2d, 0x2d, 0x0d, 0x0a, 0x4d, 0x49, 0x49, 0x46, 0x6b, 0x44, 0x43,
  0x43, 0x42, 0x48, 0x69, 0x67, 0x41, 0x77, 0x49, 0x42, 0x41, 0x67, 0x49,
  0x55, 0x55, 0x56, 0x53, 0x75, 0x41, 0x74, 0x54, 0x35, 0x2f, 0x59, 0x44,
  0x63, 0x59, 0x38, 0x4a, 0x46, 0x4b, 0x37, 0x4d, 0x59, 0x62, 0x39, 0x52,
  0x4b, 0x75, 0x53, 0x6f, 0x77, 0x44, 0x51, 0x59, 0x4a, 0x4b, 0x6f, 0x5a,
  0x49, 0x68, 0x76, 0x63, 0x4e, 0x41, 0x51, 0x45, 0x4c, 0x0d, 0x0a, 0x42,
  0x51, 0x41, 0x77, 0x67, 0x5a, 0x45, 0x78, 0x46, 0x7a, 0x41, 0x56, 0x42,
  0x67, 0x4e, 0x56, 0x42, 0x41, 0x4d, 0x4d, 0x44, 0x6b, 0x64, 0x58, 0x54,
  0x53, 0x42, 0x4c, 0x54, 0x56, 0x4e, 0x53, 0x62, 0x32, 0x39, 0x30, 0x49,
  0x45, 0x4e, 0x42, 0x4d, 0x52, 0x38, 0x77, 0x48, 0x51, 0x59, 0x44, 0x56,
  0x51, 0x51, 0x4c, 0x44, 0x42, 0x5a, 0x46, 0x52, 0x53, 0x42, 0x54, 0x65,
  0x58, 0x4e, 0x30, 0x0d, 0x0a, 0x5a, 0x57, 0x30, 0x67, 0x52, 0x47, 0x56,
  0x7a, 0x61, 0x57, 0x64, 0x75, 0x49, 0x45, 0x52, 0x6c, 0x63, 0x48, 0x51,
  0x75, 0x4d, 0x53, 0x4d, 0x77, 0x49, 0x51, 0x59, 0x44, 0x56, 0x51, 0x51,
  0x4b, 0x44, 0x42, 0x70, 0x48, 0x63, 0x6d, 0x56, 0x68, 0x64, 0x43, 0x42,
  0x58, 0x59, 0x57, 0x78, 0x73, 0x49, 0x45, 0x31, 0x76, 0x64, 0x47, 0x39,
  0x79, 0x49, 0x45, 0x4e, 0x76, 0x4c, 0x69, 0x77, 0x67, 0x0d, 0x0a, 0x54,
  0x48, 0x52, 0x6b, 0x4c, 0x6a, 0x45, 0x6a, 0x4d, 0x43, 0x45, 0x47, 0x43,
  0x53, 0x71, 0x47, 0x53, 0x49, 0x62, 0x33, 0x44, 0x51, 0x45, 0x4a, 0x41,
  0x51, 0x77, 0x55, 0x59, 0x33, 0x6c, 0x69, 0x5a, 0x58, 0x4a, 0x7a, 0x5a,
  0x57, 0x4e, 0x31, 0x63, 0x6d, 0x6c, 0x30, 0x65, 0x55, 0x42, 0x6e, 0x64,
  0x32, 0x30, 0x75, 0x59, 0x32, 0x34, 0x78, 0x43, 0x7a, 0x41, 0x4a, 0x42,
  0x67, 0x4e, 0x56, 0x0d, 0x0a, 0x42, 0x41, 0x59, 0x54, 0x41, 0x6b, 0x4e,
  0x4f, 0x4d, 0x43, 0x41, 0x58, 0x44, 0x54, 0x49, 0x77, 0x4d, 0x44, 0x55,
  0x77, 0x4f, 0x44, 0x41, 0x33, 0x4e, 0x44, 0x4d, 0x77, 0x4e, 0x56, 0x6f,
  0x59, 0x44, 0x7a, 0x49, 0x78, 0x4d, 0x6a, 0x41, 0x77, 0x4e, 0x44, 0x45,
  0x30, 0x4d, 0x44, 0x63, 0x30, 0x4d, 0x7a, 0x41, 0x31, 0x57, 0x6a, 0x43,
  0x42, 0x6b, 0x54, 0x45, 0x58, 0x4d, 0x42, 0x55, 0x47, 0x0d, 0x0a, 0x41,
  0x31, 0x55, 0x45, 0x41, 0x77, 0x77, 0x4f, 0x52, 0x31, 0x64, 0x4e, 0x49,
  0x45, 0x74, 0x4e, 0x55, 0x31, 0x4a, 0x76, 0x62, 0x33, 0x51, 0x67, 0x51,
  0x30, 0x45, 0x78, 0x48, 0x7a, 0x41, 0x64, 0x42, 0x67, 0x4e, 0x56, 0x42,
  0x41, 0x73, 0x4d, 0x46, 0x6b, 0x56, 0x46, 0x49, 0x46, 0x4e, 0x35, 0x63,
  0x33, 0x52, 0x6c, 0x62, 0x53, 0x42, 0x45, 0x5a, 0x58, 0x4e, 0x70, 0x5a,
  0x32, 0x34, 0x67, 0x0d, 0x0a, 0x52, 0x47, 0x56, 0x77, 0x64, 0x43, 0x34,
  0x78, 0x49, 0x7a, 0x41, 0x68, 0x42, 0x67, 0x4e, 0x56, 0x42, 0x41, 0x6f,
  0x4d, 0x47, 0x6b, 0x64, 0x79, 0x5a, 0x57, 0x46, 0x30, 0x49, 0x46, 0x64,
  0x68, 0x62, 0x47, 0x77, 0x67, 0x54, 0x57, 0x39, 0x30, 0x62, 0x33, 0x49,
  0x67, 0x51, 0x32, 0x38, 0x75, 0x4c, 0x43, 0x42, 0x4d, 0x64, 0x47, 0x51,
  0x75, 0x4d, 0x53, 0x4d, 0x77, 0x49, 0x51, 0x59, 0x4a, 0x0d, 0x0a, 0x4b,
  0x6f, 0x5a, 0x49, 0x68, 0x76, 0x63, 0x4e, 0x41, 0x51, 0x6b, 0x42, 0x44,
  0x42, 0x52, 0x6a, 0x65, 0x57, 0x4a, 0x6c, 0x63, 0x6e, 0x4e, 0x6c, 0x59,
  0x33, 0x56, 0x79, 0x61, 0x58, 0x52, 0x35, 0x51, 0x47, 0x64, 0x33, 0x62,
  0x53, 0x35, 0x6a, 0x62, 0x6a, 0x45, 0x4c, 0x4d, 0x41, 0x6b, 0x47, 0x41,
  0x31, 0x55, 0x45, 0x42, 0x68, 0x4d, 0x43, 0x51, 0x30, 0x34, 0x77, 0x67,
  0x67, 0x45, 0x69, 0x0d, 0x0a, 0x4d, 0x41, 0x30, 0x47, 0x43, 0x53, 0x71,
  0x47, 0x53, 0x49, 0x62, 0x33, 0x44, 0x51, 0x45, 0x42, 0x41, 0x51, 0x55,
  0x41, 0x41, 0x34, 0x49, 0x42, 0x44, 0x77, 0x41, 0x77, 0x67, 0x67, 0x45,
  0x4b, 0x41, 0x6f, 0x49, 0x42, 0x41, 0x51, 0x43, 0x35, 0x56, 0x39, 0x58,
  0x78, 0x73, 0x35, 0x59, 0x54, 0x4c, 0x47, 0x50, 0x45, 0x4d, 0x67, 0x70,
  0x71, 0x53, 0x2b, 0x65, 0x35, 0x63, 0x44, 0x2f, 0x33, 0x0d, 0x0a, 0x69,
  0x6f, 0x69, 0x57, 0x6b, 0x6d, 0x36, 0x41, 0x43, 0x56, 0x4d, 0x37, 0x6d,
  0x72, 0x56, 0x39, 0x78, 0x43, 0x52, 0x6f, 0x38, 0x70, 0x44, 0x4d, 0x6e,
  0x2f, 0x6e, 0x2f, 0x70, 0x51, 0x32, 0x6f, 0x4d, 0x76, 0x4e, 0x39, 0x79,
  0x49, 0x2f, 0x68, 0x33, 0x48, 0x72, 0x59, 0x5a, 0x75, 0x6e, 0x32, 0x56,
  0x43, 0x32, 0x37, 0x64, 0x70, 0x6f, 0x41, 0x77, 0x57, 0x43, 0x48, 0x62,
  0x58, 0x62, 0x45, 0x0d, 0x0a, 0x31, 0x5a, 0x6e, 0x45, 0x6d, 0x50, 0x47,
  0x34, 0x50, 0x75, 0x49, 0x6d, 0x53, 0x6d, 0x4c, 0x53, 0x4f, 0x45, 0x76,
  0x76, 0x56, 0x36, 0x6d, 0x65, 0x34, 0x68, 0x6c, 0x73, 0x74, 0x31, 0x78,
  0x48, 0x46, 0x78, 0x79, 0x73, 0x59, 0x4e, 0x5a, 0x53, 0x71, 0x30, 0x7a,
  0x35, 0x54, 0x41, 0x42, 0x68, 0x62, 0x6b, 0x7a, 0x57, 0x49, 0x74, 0x70,
  0x2b, 0x39, 0x32, 0x50, 0x72, 0x45, 0x77, 0x4b, 0x70, 0x0d, 0x0a, 0x43,
  0x4b, 0x66, 0x4d, 0x53, 0x30, 0x69, 0x73, 0x78, 0x76, 0x78, 0x33, 0x72,
  0x4b, 0x32, 0x42, 0x49, 0x44, 0x35, 0x71, 0x4c, 0x62, 0x45, 0x43, 0x7a,
  0x59, 0x54, 0x65, 0x6c, 0x5a, 0x77, 0x5a, 0x6b, 0x34, 0x47, 0x39, 0x5a,
  0x52, 0x2f, 0x53, 0x68, 0x4e, 0x4c, 0x61, 0x4a, 0x6b, 0x65, 0x62, 0x36,
  0x66, 0x6c, 0x6f, 0x65, 0x51, 0x69, 0x4a, 0x6b, 0x6e, 0x6c, 0x59, 0x71,
  0x38, 0x43, 0x4b, 0x0d, 0x0a, 0x6c, 0x74, 0x66, 0x50, 0x6d, 0x7a, 0x6f,
  0x44, 0x4b, 0x4e, 0x36, 0x52, 0x46, 0x78, 0x59, 0x57, 0x69, 0x33, 0x58,
  0x6d, 0x55, 0x4e, 0x76, 0x58, 0x79, 0x49, 0x48, 0x45, 0x6b, 0x43, 0x5a,
  0x5a, 0x54, 0x47, 0x4d, 0x65, 0x67, 0x55, 0x75, 0x4c, 0x45, 0x66, 0x59,
  0x46, 0x58, 0x6e, 0x4d, 0x51, 0x53, 0x51, 0x62, 0x63, 0x46, 0x4b, 0x6e,
  0x75, 0x61, 0x5a, 0x6d, 0x38, 0x4e, 0x62, 0x7a, 0x5a, 0x0d, 0x0a, 0x47,
  0x2b, 0x74, 0x65, 0x30, 0x59, 0x47, 0x56, 0x49, 0x42, 0x77, 0x6e, 0x61,
  0x35, 0x39, 0x57, 0x6a, 0x7a, 0x75, 0x4e, 0x72, 0x65, 0x6f, 0x6b, 0x78,
  0x32, 0x6b, 0x5a, 0x42, 0x46, 0x46, 0x57, 0x4d, 0x74, 0x44, 0x34, 0x6b,
  0x70, 0x4b, 0x30, 0x5a, 0x52, 0x4d, 0x65, 0x4f, 0x62, 0x6b, 0x71, 0x34,
  0x71, 0x4e, 0x70, 0x39, 0x66, 0x34, 0x41, 0x67, 0x33, 0x69, 0x62, 0x41,
  0x67, 0x4d, 0x42, 0x0d, 0x0a, 0x41, 0x41, 0x47, 0x6a, 0x67, 0x67, 0x48,
  0x61, 0x4d, 0x49, 0x49, 0x42, 0x31, 0x6a, 0x41, 0x64, 0x42, 0x67, 0x4e,
  0x56, 0x48, 0x51, 0x34, 0x45, 0x46, 0x67, 0x51, 0x55, 0x51, 0x71, 0x73,
  0x70, 0x78, 0x6a, 0x6d, 0x4c, 0x43, 0x76, 0x44, 0x72, 0x6a, 0x6b, 0x78,
  0x2f, 0x32, 0x34, 0x59, 0x46, 0x62, 0x36, 0x64, 0x32, 0x55, 0x79, 0x51,
  0x77, 0x44, 0x41, 0x59, 0x44, 0x56, 0x52, 0x30, 0x54, 0x0d, 0x0a, 0x42,
  0x41, 0x55, 0x77, 0x41, 0x77, 0x45, 0x42, 0x2f, 0x7a, 0x41, 0x4f, 0x42,
  0x67, 0x4e, 0x56, 0x48, 0x51, 0x38, 0x42, 0x41, 0x66, 0x38, 0x45, 0x42,
  0x41, 0x4d, 0x43, 0x41, 0x51, 0x59, 0x77, 0x53, 0x67, 0x59, 0x49, 0x4b,
  0x77, 0x59, 0x42, 0x42, 0x51, 0x55, 0x48, 0x41, 0x51, 0x45, 0x45, 0x50,
  0x6a, 0x41, 0x38, 0x4d, 0x44, 0x6f, 0x47, 0x43, 0x43, 0x73, 0x47, 0x41,
  0x51, 0x55, 0x46, 0x0d, 0x0a, 0x42, 0x7a, 0x41, 0x42, 0x68, 0x69, 0x35,
  0x6f, 0x64, 0x48, 0x52, 0x77, 0x4f, 0x69, 0x38, 0x76, 0x57, 0x57, 0x39,
  0x31, 0x63, 0x6c, 0x39, 0x54, 0x5a, 0x58, 0x4a, 0x32, 0x5a, 0x58, 0x4a,
  0x66, 0x54, 0x6d, 0x46, 0x74, 0x5a, 0x54, 0x70, 0x51, 0x62, 0x33, 0x4a,
  0x30, 0x4c, 0x31, 0x52, 0x76, 0x63, 0x45, 0x4e, 0x42, 0x4c, 0x32, 0x78,
  0x76, 0x5a, 0x48, 0x42, 0x66, 0x51, 0x6d, 0x46, 0x7a, 0x0d, 0x0a, 0x5a,
  0x55, 0x52, 0x4f, 0x4d, 0x48, 0x38, 0x47, 0x43, 0x43, 0x73, 0x47, 0x41,
  0x51, 0x55, 0x46, 0x42, 0x77, 0x45, 0x4c, 0x42, 0x48, 0x4d, 0x77, 0x63,
  0x54, 0x42, 0x76, 0x42, 0x67, 0x67, 0x72, 0x42, 0x67, 0x45, 0x46, 0x42,
  0x51, 0x63, 0x77, 0x42, 0x59, 0x5a, 0x6a, 0x61, 0x48, 0x52, 0x30, 0x63,
  0x44, 0x6f, 0x76, 0x4c, 0x7a, 0x45, 0x77, 0x4c, 0x6a, 0x49, 0x31, 0x4e,
  0x53, 0x34, 0x31, 0x0d, 0x0a, 0x4d, 0x69, 0x34, 0x78, 0x4d, 0x6a, 0x51,
  0x36, 0x4f, 0x44, 0x41, 0x34, 0x4d, 0x43, 0x39, 0x55, 0x62, 0x33, 0x42,
  0x44, 0x51, 0x53, 0x39, 0x31, 0x63, 0x32, 0x56, 0x79, 0x52, 0x57, 0x35,
  0x79, 0x62, 0x32, 0x78, 0x73, 0x4c, 0x32, 0x4e, 0x68, 0x51, 0x32, 0x56,
  0x79, 0x64, 0x44, 0x39, 0x6a, 0x5a, 0x58, 0x4a, 0x30, 0x55, 0x32, 0x56,
  0x79, 0x61, 0x57, 0x46, 0x73, 0x54, 0x6e, 0x56, 0x74, 0x0d, 0x0a, 0x59,
  0x6d, 0x56, 0x79, 0x50, 0x54, 0x52, 0x69, 0x4d, 0x6d, 0x55, 0x32, 0x4f,
  0x54, 0x5a, 0x69, 0x4d, 0x57, 0x59, 0x30, 0x4e, 0x6a, 0x6b, 0x33, 0x4d,
  0x44, 0x45, 0x30, 0x4f, 0x57, 0x55, 0x34, 0x4e, 0x7a, 0x6b, 0x31, 0x4d,
  0x7a, 0x42, 0x6d, 0x4e, 0x6a, 0x67, 0x34, 0x4f, 0x44, 0x64, 0x6c, 0x4d,
  0x47, 0x51, 0x47, 0x41, 0x31, 0x55, 0x64, 0x4c, 0x67, 0x52, 0x64, 0x4d,
  0x46, 0x73, 0x77, 0x0d, 0x0a, 0x57, 0x61, 0x42, 0x58, 0x6f, 0x46, 0x57,
  0x47, 0x55, 0x32, 0x68, 0x30, 0x64, 0x48, 0x41, 0x36, 0x4c, 0x79, 0x38,
  0x78, 0x4d, 0x43, 0x34, 0x79, 0x4e, 0x54, 0x55, 0x75, 0x4e, 0x54, 0x49,
  0x75, 0x4d, 0x54, 0x49, 0x30, 0x4f, 0x6a, 0x67, 0x77, 0x4f, 0x44, 0x41,
  0x76, 0x56, 0x47, 0x39, 0x77, 0x51, 0x30, 0x45, 0x76, 0x63, 0x48, 0x56,
  0x69, 0x62, 0x47, 0x6c, 0x6a, 0x4c, 0x32, 0x6c, 0x30, 0x0d, 0x0a, 0x63,
  0x6e, 0x56, 0x7a, 0x59, 0x33, 0x4a, 0x73, 0x50, 0x30, 0x4e, 0x42, 0x50,
  0x54, 0x52, 0x69, 0x4d, 0x6d, 0x55, 0x32, 0x4f, 0x54, 0x5a, 0x69, 0x4d,
  0x57, 0x59, 0x30, 0x4e, 0x6a, 0x6b, 0x33, 0x4d, 0x44, 0x45, 0x30, 0x4f,
  0x57, 0x55, 0x34, 0x4e, 0x7a, 0x6b, 0x31, 0x4d, 0x7a, 0x42, 0x6d, 0x4e,
  0x6a, 0x67, 0x34, 0x4f, 0x44, 0x64, 0x6c, 0x4d, 0x47, 0x51, 0x47, 0x41,
  0x31, 0x55, 0x64, 0x0d, 0x0a, 0x48, 0x77, 0x52, 0x64, 0x4d, 0x46, 0x73,
  0x77, 0x57, 0x61, 0x42, 0x58, 0x6f, 0x46, 0x57, 0x47, 0x55, 0x32, 0x68,
  0x30, 0x64, 0x48, 0x41, 0x36, 0x4c, 0x79, 0x38, 0x78, 0x4d, 0x43, 0x34,
  0x79, 0x4e, 0x54, 0x55, 0x75, 0x4e, 0x54, 0x49, 0x75, 0x4d, 0x54, 0x49,
  0x30, 0x4f, 0x6a, 0x67, 0x77, 0x4f, 0x44, 0x41, 0x76, 0x56, 0x47, 0x39,
  0x77, 0x51, 0x30, 0x45, 0x76, 0x63, 0x48, 0x56, 0x69, 0x0d, 0x0a, 0x62,
  0x47, 0x6c, 0x6a, 0x4c, 0x32, 0x6c, 0x30, 0x63, 0x6e, 0x56, 0x7a, 0x59,
  0x33, 0x4a, 0x73, 0x50, 0x30, 0x4e, 0x42, 0x50, 0x54, 0x52, 0x69, 0x4d,
  0x6d, 0x55, 0x32, 0x4f, 0x54, 0x5a, 0x69, 0x4d, 0x57, 0x59, 0x30, 0x4e,
  0x6a, 0x6b, 0x33, 0x4d, 0x44, 0x45, 0x30, 0x4f, 0x57, 0x55, 0x34, 0x4e,
  0x7a, 0x6b, 0x31, 0x4d, 0x7a, 0x42, 0x6d, 0x4e, 0x6a, 0x67, 0x34, 0x4f,
  0x44, 0x64, 0x6c, 0x0d, 0x0a, 0x4d, 0x41, 0x30, 0x47, 0x43, 0x53, 0x71,
  0x47, 0x53, 0x49, 0x62, 0x33, 0x44, 0x51, 0x45, 0x42, 0x43, 0x77, 0x55,
  0x41, 0x41, 0x34, 0x49, 0x42, 0x41, 0x51, 0x41, 0x32, 0x33, 0x46, 0x61,
  0x73, 0x32, 0x45, 0x33, 0x59, 0x55, 0x78, 0x56, 0x32, 0x53, 0x68, 0x6a,
  0x57, 0x35, 0x64, 0x4a, 0x39, 0x51, 0x45, 0x39, 0x4a, 0x55, 0x47, 0x73,
  0x6e, 0x32, 0x41, 0x4e, 0x66, 0x71, 0x32, 0x6a, 0x4f, 0x0d, 0x0a, 0x55,
  0x55, 0x64, 0x61, 0x6b, 0x71, 0x4c, 0x51, 0x44, 0x61, 0x72, 0x6e, 0x73,
  0x59, 0x58, 0x54, 0x55, 0x78, 0x31, 0x6b, 0x5a, 0x72, 0x2f, 0x64, 0x75,
  0x6c, 0x62, 0x75, 0x63, 0x51, 0x35, 0x4f, 0x45, 0x51, 0x6e, 0x51, 0x36,
  0x61, 0x69, 0x79, 0x6c, 0x34, 0x39, 0x39, 0x63, 0x64, 0x68, 0x6a, 0x31,
  0x4d, 0x4b, 0x35, 0x69, 0x4f, 0x63, 0x71, 0x38, 0x77, 0x31, 0x52, 0x2b,
  0x4a, 0x71, 0x72, 0x0d, 0x0a, 0x31, 0x6f, 0x4b, 0x47, 0x42, 0x6d, 0x49,
  0x54, 0x67, 0x53, 0x57, 0x72, 0x4a, 0x62, 0x2b, 0x45, 0x56, 0x2b, 0x30,
  0x73, 0x42, 0x4d, 0x58, 0x68, 0x36, 0x62, 0x5a, 0x72, 0x44, 0x35, 0x54,
  0x39, 0x76, 0x79, 0x7a, 0x39, 0x2b, 0x6a, 0x38, 0x7a, 0x4d, 0x35, 0x2b,
  0x6d, 0x78, 0x72, 0x69, 0x76, 0x6e, 0x4e, 0x48, 0x54, 0x52, 0x2b, 0x45,
  0x7a, 0x54, 0x72, 0x5a, 0x53, 0x2b, 0x72, 0x44, 0x57, 0x0d, 0x0a, 0x6a,
  0x52, 0x66, 0x4d, 0x4d, 0x42, 0x74, 0x72, 0x54, 0x31, 0x44, 0x36, 0x6e,
  0x67, 0x4a, 0x39, 0x6d, 0x77, 0x31, 0x59, 0x70, 0x38, 0x77, 0x69, 0x72,
  0x32, 0x4b, 0x61, 0x71, 0x54, 0x6e, 0x46, 0x74, 0x64, 0x74, 0x44, 0x4b,
  0x58, 0x42, 0x6d, 0x66, 0x4f, 0x31, 0x2b, 0x69, 0x6d, 0x77, 0x74, 0x32,
  0x52, 0x56, 0x69, 0x4e, 0x37, 0x68, 0x79, 0x70, 0x4e, 0x6d, 0x32, 0x61,
  0x78, 0x41, 0x72, 0x0d, 0x0a, 0x6d, 0x6e, 0x5a, 0x6b, 0x73, 0x39, 0x56,
  0x38, 0x57, 0x36, 0x51, 0x38, 0x72, 0x45, 0x53, 0x2f, 0x42, 0x7a, 0x4e,
  0x57, 0x48, 0x56, 0x50, 0x7a, 0x65, 0x63, 0x67, 0x48, 0x33, 0x78, 0x4f,
  0x31, 0x41, 0x73, 0x55, 0x4d, 0x46, 0x51, 0x58, 0x4c, 0x44, 0x35, 0x35,
  0x59, 0x4a, 0x52, 0x66, 0x65, 0x41, 0x2f, 0x68, 0x4a, 0x33, 0x4b, 0x70,
  0x65, 0x78, 0x64, 0x55, 0x39, 0x49, 0x56, 0x73, 0x4f, 0x0d, 0x0a, 0x56,
  0x31, 0x65, 0x48, 0x4d, 0x6f, 0x4a, 0x4a, 0x41, 0x50, 0x47, 0x54, 0x66,
  0x5a, 0x71, 0x4c, 0x4d, 0x36, 0x59, 0x30, 0x67, 0x72, 0x77, 0x53, 0x52,
  0x71, 0x69, 0x59, 0x73, 0x2b, 0x30, 0x41, 0x37, 0x33, 0x34, 0x57, 0x49,
  0x4f, 0x65, 0x49, 0x46, 0x63, 0x37, 0x5a, 0x67, 0x2b, 0x4b, 0x4e, 0x0d,
  0x0a, 0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x45, 0x4e, 0x44, 0x20, 0x43, 0x45,
  0x52, 0x54, 0x49, 0x46, 0x49, 0x43, 0x41, 0x54, 0x45, 0x2d, 0x2d, 0x2d,
  0x2d, 0x2d, 0x0d, 0x0a
};

// Function to convert 65-byte raw ECDSA public key to PEM format
// PRQA S 6005 ++
// 6005 # High execution path count is inherent to the deterministic parsing logic of this function.
std::vector<uint8_t> convert_raw_ecdsa_to_pem(ComponentParameterRef& m_paraRef,
                                              const std::vector<uint8_t>& raw_key_65bytes) {
    // PRQA S 6005 --                                            
    std::vector<uint8_t> pem_vector;
   
    // Validate input
    if (raw_key_65bytes.size() != 65) {
        Log_Debug(m_paraRef.log) << "Invalid raw key size: " << raw_key_65bytes.size() << ", expected 65 bytes\n";
        return pem_vector;
    }
   
    // Verify it's uncompressed format (first byte should be 0x04)
    if (raw_key_65bytes[0] != 0x04) {
        Log_Debug(m_paraRef.log) << "Invalid public key format, expected uncompressed (0x04), got: 0x"
                  << std::hex << static_cast<uint8_t>(raw_key_65bytes[0]) << std::dec << "\n";
        return pem_vector;
    }
   
    // Build OSSL_PARAM array for EC public key using OpenSSL 3.0 API
    OSSL_PARAM_BLD * const param_bld = OSSL_PARAM_BLD_new();
    if (!param_bld) {
        Log_Debug(m_paraRef.log) << "Failed to create OSSL_PARAM_BLD\n";
        return pem_vector;
    }
   
    // Set the curve name (secp256r1 / prime256v1)
    if (OSSL_PARAM_BLD_push_utf8_string(param_bld, OSSL_PKEY_PARAM_GROUP_NAME,
                                         "prime256v1", 0) == 0) {
        Log_Debug(m_paraRef.log) << "Failed to set curve name\n";
        OSSL_PARAM_BLD_free(param_bld);
        return pem_vector;
    }
   
    // Set the public key as uncompressed octet string (65 bytes with 0x04 prefix)
    if (OSSL_PARAM_BLD_push_octet_string(param_bld, OSSL_PKEY_PARAM_PUB_KEY,
                                          raw_key_65bytes.data(), raw_key_65bytes.size()) == 0) {
        Log_Debug(m_paraRef.log) << "Failed to set public key data\n";
        OSSL_PARAM_BLD_free(param_bld);
        return pem_vector;
    }
   
    OSSL_PARAM * const params = OSSL_PARAM_BLD_to_param(param_bld);
    OSSL_PARAM_BLD_free(param_bld);
    if (!params) {
        Log_Debug(m_paraRef.log) << "Failed to build OSSL_PARAM\n";
        return pem_vector;
    }
   
    // Create EVP_PKEY from parameters using EVP_PKEY_fromdata
    EVP_PKEY_CTX * const pkey_ctx = EVP_PKEY_CTX_new_from_name(nullptr, "EC", nullptr);
    if (!pkey_ctx) {
        Log_Debug(m_paraRef.log) << "Failed to create EVP_PKEY_CTX\n";
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    if (EVP_PKEY_fromdata_init(pkey_ctx) <= 0) {
        Log_Debug(m_paraRef.log) << "Failed to init EVP_PKEY_fromdata\n";
        EVP_PKEY_CTX_free(pkey_ctx);
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    EVP_PKEY *pkey = nullptr;
    // PRQA S 3008 ++
    // 3008 # EVP_PKEY_PUBLIC_KEY is signed integer constant required by OpenSSL API, safe to use as is
    if (EVP_PKEY_fromdata(pkey_ctx, &pkey, EVP_PKEY_PUBLIC_KEY, params) <= 0) {
        // PRQA S 3008 --
        Log_Debug(m_paraRef.log) << "Failed to create EVP_PKEY from data\n";
        EVP_PKEY_CTX_free(pkey_ctx);
        OSSL_PARAM_free(params);
        return pem_vector;
    }
   
    EVP_PKEY_CTX_free(pkey_ctx);
    OSSL_PARAM_free(params);
   
    // Verify the key is valid by checking key parameters
    EVP_PKEY_CTX * const check_ctx = EVP_PKEY_CTX_new(pkey, nullptr);
    if (!check_ctx) {
        Log_Debug(m_paraRef.log) << "Failed to create check context\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    if (EVP_PKEY_public_check(check_ctx) <= 0) {
        Log_Debug(m_paraRef.log) << "Invalid EC key\n";
        EVP_PKEY_CTX_free(check_ctx);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
    EVP_PKEY_CTX_free(check_ctx);
   
    // Convert EVP_PKEY to PEM format
    BIO * const bio = BIO_new(BIO_s_mem());
    if (!bio) {
        Log_Debug(m_paraRef.log) << "Error creating BIO\n";
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    if (PEM_write_bio_PUBKEY(bio, pkey) == 0) {
        Log_Debug(m_paraRef.log) << "Error writing pkey to PEM\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    // Get PEM data from BIO
    char *pem_data = nullptr;
    const long pem_len = BIO_get_mem_data(bio, &pem_data); // PRQA S 3030, 2427, 3080 # safe usage as its freed by BIO_free and we don't modify it
    if (pem_len <= 0 || !pem_data) {
        Log_Debug(m_paraRef.log) << "Failed to get PEM data from BIO\n";
        BIO_free(bio);
        EVP_PKEY_free(pkey);
        return pem_vector;
    }
   
    // Copy PEM data to vector
    pem_vector.assign(pem_data, pem_data + pem_len); // PRQA S 3705 # pem_data is valid and contains pem_len bytes, safe to copy into vector
   
    // Cleanup
    BIO_free(bio);
    EVP_PKEY_free(pkey);
   
    Log_Debug(m_paraRef.log) << "Successfully converted raw ECDSA key to PEM format ("
              << pem_vector.size() << " bytes)\n";
   
    return pem_vector;
}
 
std::vector<uint8_t> read_file_data(ComponentParameterRef &m_paraRef, const std::string &file_path)
{
    std::vector<uint8_t> buffer;
 
    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream fp(file_path, std::ios::binary);
    if (!fp.is_open()) {
        Log_Debug(m_paraRef.log) << "Cannot open file: " << file_path << " (check if file exists and is readable)" << std::endl;
        return buffer;
    }
 
    // Get file size with error checking
    fp.seekg(0, std::ios::end);
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to end of file: " << file_path << std::endl;
        return buffer;
    }
 
    const std::streampos file_size = fp.tellg();
    if (file_size < 0) {
        Log_Debug(m_paraRef.log) << "Failed to get file size: " << file_path << std::endl;
        return buffer;
    }
 
    // Handle zero-size files explicitly
    if (file_size == 0) {
        Log_Debug(m_paraRef.log) << "File is empty: " << file_path << std::endl;
        return buffer; // Return empty vector for empty files
    }
 
    fp.seekg(0, std::ios::beg);
    if (!fp.good()) {
        Log_Debug(m_paraRef.log) << "Failed to seek to start of file: " << file_path << std::endl;
        return buffer;
    }
 
    buffer.resize(static_cast<size_t>(file_size));
    fp.read(reinterpret_cast<char*>(buffer.data()), file_size); // PRQA S 3030 1 # std::ifstream::read requires char* but we use uint8_t for binary data - safe cast
    const std::streamsize bytes_read = fp.gcount();
 
    if (bytes_read != file_size) {
        Log_Debug(m_paraRef.log) << "Warning: Expected " << file_size << " bytes, read " << bytes_read << " bytes from " << file_path << std::endl;
    }
 
    buffer.resize(static_cast<size_t>(bytes_read)); // Resize to actual bytes read
    return buffer;
}

EcdsaVerifyResult init_ImportKey(ComponentParameterRef& m_paraRef,
                                         const char* key_path,
                                         int64_t& key_id) {
    // PRQA S 4678, 4287 --
    int64_t hb_res = HBST_OK;

    Log_Debug(m_paraRef.log) << "Initializing secure storage for key management" << std::endl;
    // Initialize secure storage
    hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "Failed to initialize secure storage, error code: 0x" << std::hex << hb_res << std::endl;
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Secure storage initialized successfully" << std::endl;

    Log_Debug(m_paraRef.log) << "Importing ECDSA key and getting key ID" << std::endl;
    key_id = hb_st_key_import(key_path, nullptr);

    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << key_id << std::endl;
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_IMPORT_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << key_id << std::endl;
    return EcdsaVerifyResult::E_SUCCESS;
}

// --- Key management responsibility ---
// Initialises secure storage, allocates key metadata, stores and imports the ECDSA public key.
// On success returns E_SUCCESS, populates out_key_id and out_key_meta_data.
EcdsaVerifyResult import_ecdsa_key(ComponentParameterRef& m_paraRef,
                                       const uint8_t* key, size_t keylen,
                                       int64_t& out_key_id,
                                       hb_key_meta_data*& out_key_meta_data) {
    // Initialize secure storage
    const int64_t hb_res_init = hb_st_key_init(nullptr, nullptr);
    if (hb_res_init != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed with code 0x" << std::hex << hb_res_init << "\n";
        return EcdsaVerifyResult::E_KEY_INIT_FAIL;
    }

    // Allocate and populate key metadata
    out_key_meta_data = static_cast<hb_key_meta_data*>(
        malloc(sizeof(hb_key_meta_data) + keylen)); // PRQA S 4874, 5259, 3120 # zero size check is done by the caller with keylen == 0 guard
    if (out_key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate memory for key metadata\n";
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_ALLOC_FAIL;
    }

    memset(out_key_meta_data, 0, sizeof(hb_key_meta_data) + keylen); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    out_key_meta_data->version = 0xbadbeef;
    out_key_meta_data->key_src = 0;
    out_key_meta_data->export_type = 0;
    out_key_meta_data->key_st_type = 0;  // Plain key
    out_key_meta_data->key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    out_key_meta_data->keysize = 256;  // P256 curve
    out_key_meta_data->keydata_len = static_cast<uint32_t>(keylen);
    out_key_meta_data->digest_len = 0;

    memcpy(&out_key_meta_data->payload[0], key, keylen); // PRQA S 2840, 2849, 4884 # Caller guarantees key buffer contains keylen bytes (PEM/raw key data)

    // Import the key and obtain its HSM key ID
    out_key_id = hb_st_key_import(nullptr, out_key_meta_data);
    if (out_key_id < 0) {
        Log_Debug(m_paraRef.log) << "Failed to import ECDSA key, error code: 0x" << std::hex << out_key_id << "\n";
        free(out_key_meta_data); // PRQA S 5259 # Freeing allocated memory on error path
        out_key_meta_data = nullptr;
        hb_st_key_deinit();
        return EcdsaVerifyResult::E_KEY_IMPORT_FAIL;
    }

    Log_Debug(m_paraRef.log) << "Successfully imported ECDSA key with ID: " << std::dec << out_key_id << "\n";
    free(out_key_meta_data);
    out_key_meta_data = nullptr;

    return EcdsaVerifyResult::E_SUCCESS;
}

// --- Cipher operation responsibility ---
// Performs ECDSA P256 signature verification using a key already imported into the HSM.
EcdsaVerifyResult hsm_akcipher_ecdsa_verify(ComponentParameterRef& m_paraRef,
                                            const uint8_t* sig, size_t siglen,
                                            const uint8_t* tbs, size_t tbslen,
                                            int64_t key_id) {
    hb_akcipher_config akcipher_config{};
    struct hb_akcipher_params akcipher_param{};
    struct hb_crypto_st context{};

    memset(&akcipher_config, 0, sizeof(hb_akcipher_config)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member

    // Use the key ID instead of raw key data
    akcipher_config.key = reinterpret_cast<uint8_t*>(&key_id); // PRQA S 3030 # expects uint8_t* for key, but we use int64_t key_id - safe cast
    akcipher_config.keylen = static_cast<uint32_t>(sizeof(key_id));
    akcipher_config.mode = EN_MODE_VERIFY;
    akcipher_config.algo = TA_ALGO_ECDSA_P256;

    TEEC_Result ret = TEEC_ERROR_BUSY; // PRQA S 3604 # defined by optee
    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "ECDSA P256 init fail with error code 0x" << std::hex << ret << "\n";
        return EcdsaVerifyResult::E_AKCIPHER_INIT_FAIL;
    }

    memset(&akcipher_param, 0, sizeof(hb_akcipher_params)); // PRQA S 2849, 4884 # zero initialize the entire structure including flexible array member
    akcipher_param.algo = TA_ALGO_ECDSA_P256;

    Log_Debug(m_paraRef.log) << "hb_akcipher_verify\n";
    ret = hb_akcipher_verify(&context, &akcipher_param, tbs, tbslen, sig, siglen);

    hb_akcipher_destroy(&context);

    if (ret == TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify success\n";
        return EcdsaVerifyResult::E_SUCCESS;
    }
    else {
        Log_Debug(m_paraRef.log) << "ECDSA P256 verify fail with error code 0x" << std::hex << ret << "\n";
        return EcdsaVerifyResult::E_VERIFY_FAIL;
    }
}

// Unified function that can handle both file path and array data
// For file: pass file_path, leave arrayData=nullptr (default)
// For array: pass empty string for file_path, set arrayData and arraySize
// PRQA S 2642, 6005 ++
// 2642, 6005 # Default parameters used for optional array processing mode
uint8_t calculateHash(ComponentParameterRef& m_paraRef, const std::string &file_path, const EVP_MD *hashFunction,
                      std::vector<uint8_t> &hash_str,
                      const uint8_t* arrayData = nullptr,
                      size_t arraySize = 0) {
    // PRQA S 2642, 6005 --
    uint8_t rv = 1;
   
    // Input validation
    if (hashFunction == nullptr) {
        Log_Debug(m_paraRef.log)  << "Invalid hash function parameter\n";
        return rv;
    }
   
    unsigned int hashLength = EVP_MD_size(hashFunction); // PRQA S 2427, 3000 # fundamental type is used as needed by openssl API
    if (hashLength <= 0) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length from hash function\n";
        return rv;
    }
   
    hash_str.resize(hashLength);
   
    const bool isFileMode = (arrayData == nullptr);
   
    // Validate mode consistency
    if (!isFileMode && arraySize == 0) {
        Log_Debug(m_paraRef.log)  << "Array mode requires non-zero array size\n";
        return rv;
    }
    if (isFileMode && file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "File mode requires non-empty file path\n";
        return rv;
    }
    const auto startTime = std::chrono::steady_clock::now();
   
    EVP_MD_CTX * const ctx = EVP_MD_CTX_new();
    if (ctx == nullptr) {
        Log_Debug(m_paraRef.log)  << "Create ctx failed\n";
        return rv;
    }
   
    if (EVP_DigestInit_ex(ctx, hashFunction, nullptr) != 1) {
        Log_Debug(m_paraRef.log)  << "Failed to do EVP_DigestInit_ex.\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    if (isFileMode) {
        // File processing mode - retain all original logic
        const char *temp_file_path = file_path.c_str();
        if (access(temp_file_path, F_OK) == -1) {
            Log_Debug(m_paraRef.log)  << "File " << temp_file_path << "does not exist\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
        std::ifstream file{temp_file_path, std::ios::binary};
        if (!(file.is_open())) {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "failed\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        } else {
            Log_Debug(m_paraRef.log)  << "Open file" << file_path.c_str() << "success\n";
        }
       
        const size_t bufferSize{FILE_BUFFER_SIZE};
        std::vector<char> buffer(bufferSize);
        while (file.read(buffer.data(), bufferSize)) {
            if (EVP_DigestUpdate(ctx, buffer.data(), bufferSize) != 1) {
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
        }
       
        // Capture gcount() immediately after read loop to avoid accessing partially initialized object
        const std::streamsize remainingBytes = file.gcount(); //PRQA S 2976 # gcount() is valid after read loop, captures remaining bytes for final hash update
       
        if (!file.eof()) {
            Log_Debug(m_paraRef.log)  << "Failed to read file.\n";
            file.close();
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        if (remainingBytes > 0) {
            if (EVP_DigestUpdate(ctx, buffer.data(), remainingBytes) != 1) { // PRQA S 3000 # buffer is valid and contains remainingBytes of data from last read
                Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
                file.close();
                EVP_MD_CTX_free(ctx);
                return rv;
            }
        }
        file.close();
    } else {
        // Array processing mode
        if (arraySize == 0 || arrayData == nullptr) {
            Log_Debug(m_paraRef.log)  << "Invalid array data or size\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
       
        Log_Debug(m_paraRef.log)  << "Processing array data of size " << arraySize << " bytes\n";
        if (EVP_DigestUpdate(ctx, arrayData, arraySize) != 1) {
            Log_Debug(m_paraRef.log)  << "EVP_DigestUpdate failed.\n";
            EVP_MD_CTX_free(ctx);
            return rv;
        }
    }
   
    // Finalize hash calculation
    if (EVP_DigestFinal_ex(ctx, hash_str.data(), &hashLength) != 1) {
        Log_Debug(m_paraRef.log)  << "Failed to finalize EVP_DigestFinal_ex.\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    // Validate the returned hash length
    if (hashLength == 0 || hashLength > hash_str.size()) {
        Log_Debug(m_paraRef.log)  << "Invalid hash length returned: " << hashLength
                  << ", expected max: " << hash_str.size() << "\n";
        EVP_MD_CTX_free(ctx);
        return rv;
    }
   
    const auto endTime = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration.count()
              << " milliseconds\n";
   
    EVP_MD_CTX_free(ctx);
    rv = 0;
    return rv;
}
 
 
SignatureVerifyResult Otacontainer_Signature_Verify(ComponentParameterRef & m_paraRef,
                         const std::string& package_file_path,
                         const std::string& ecdsa_file_path) {
   // m_paraRef =m_paraRef1;
    // Input validation
    if (package_file_path.empty() || ecdsa_file_path.empty()) {
        Log_Debug(m_paraRef.log)  << "Invalid file paths provided\n";
        return SignatureVerifyResult::E_INVALID_FILE_PATHS;
    }
 
    constexpr char root_key_path[] = "/storage/secure/RB_SEC_STORAGE_2";
 
    const std::vector<uint8_t> ecdsa_hex = read_file_data(m_paraRef, ecdsa_file_path);
   
    // Check if file reading failed
    if (ecdsa_hex.empty()) {
        Log_Debug(m_paraRef.log)  << "Failed to read ECDSA file or file is empty\n";
        return SignatureVerifyResult::E_ECDSA_FILE_READ_FAIL;
    }
   
   
    if (ecdsa_hex.size() != ECDSA_TOTAL_SIZE) {
        Log_Debug(m_paraRef.log)  << "ECDSA data size mismatch (" << ecdsa_hex.size()
                  << " bytes). Required: " << ECDSA_TOTAL_SIZE << " bytes\n";
        return SignatureVerifyResult::E_ECDSA_DATA_MISMATCH;
    }
   
    // Step 1: Extract certificate signature (bytes 223-286) 64 bytes
    std::vector<uint8_t> cert_signature_buffer;
    cert_signature_buffer.assign(ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET,
                               ecdsa_hex.begin() + CERT_SIGNATURE_OFFSET + CERT_SIGNATURE_SIZE);
   
    // Print the extracted certificate signature
    Log_Debug(m_paraRef.log) << "Extracted certificate signature (" << cert_signature_buffer.size() << " bytes): ";
   
    // Step 2: Extract user certificate without signature (bytes 5-220)
    std::vector<uint8_t> user_cert_buffer;
    user_cert_buffer.assign(ecdsa_hex.begin() + E_CONST_VALUE_FIVE, ecdsa_hex.end() - CERT_SIGNATURE_SIZE - E_CONST_VALUE_THREE - CERT_SIGNATURE_SIZE);
   
    // Print the extracted user certificate buffer
    Log_Debug(m_paraRef.log) << "Extracted user certificate buffer (" << user_cert_buffer.size() << " bytes): ";
 
    // Step 3: Calculate hash of user certificate without signature
    std::vector<uint8_t> user_cert_hash;
    const uint8_t hash_result = calculateHash(m_paraRef,"", EVP_sha256(), user_cert_hash,
                                       user_cert_buffer.data(), user_cert_buffer.size());
    if (hash_result != 0) {
        Log_Debug(m_paraRef.log)  << "Failed to calculate user certificate hash\n";
        return SignatureVerifyResult::E_USER_CERT_HASH_FAIL;
    }
 
    // Step 4: Verify certificate signature using hardcoded root public key
    // Step 4a: Import root public key into HSM
    int64_t root_key_id = -1;
    const EcdsaVerifyResult root_import_result = init_ImportKey(m_paraRef,
        &root_key_path[0],
        root_key_id);
    if (root_import_result != EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log) << "Failed to import root public key\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }

    // Step 4b: Verify certificate signature using the imported root key ID
    const EcdsaVerifyResult verify_result = hsm_akcipher_ecdsa_verify(m_paraRef,
        cert_signature_buffer.data(),
        cert_signature_buffer.size(),
        user_cert_hash.data(),
        user_cert_hash.size(),
        root_key_id);

    hb_st_key_deinit();
 
    // Step 5: If certificate signature is verified, extract public key and verify container
    if (verify_result == EcdsaVerifyResult::E_SUCCESS) {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification successful, extracting public key\n";
       
        // Extract public key
        std::vector<uint8_t> public_key_buffer;
        public_key_buffer.assign(ecdsa_hex.begin() + PUBLIC_KEY_OFFSET,
                                ecdsa_hex.begin() + PUBLIC_KEY_OFFSET + PUBLIC_KEY_SIZE);
               
        Log_Debug(m_paraRef.log)  << "Public key extracted successfully, size: " << public_key_buffer.size() << " bytes\n";
       
        // Convert raw 65-byte public key to PEM format
        std::vector<uint8_t> public_key_pem_vector = convert_raw_ecdsa_to_pem(m_paraRef, public_key_buffer);
        if (public_key_pem_vector.empty()) {
            Log_Debug(m_paraRef.log) << "Failed to convert raw public key to PEM format\n";
            return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
        }
       
        // Step 6: Calculate hash of the container/package file
        std::vector<uint8_t> hash_str_container;
        const uint8_t container_hash = calculateHash(m_paraRef,package_file_path, EVP_sha256(), hash_str_container);
        if (container_hash != 0) {
            Log_Debug(m_paraRef.log)  << "Failed to calculate container file hash\n";
            return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
        }
       
        // Step 7: Extract container signature
        std::vector<uint8_t> container_signature_buffer;
        container_signature_buffer.assign(ecdsa_hex.begin() + CONTAINER_SIGNATURE_OFFSET, ecdsa_hex.end());
       
        // Print the extracted container signature
        Log_Debug(m_paraRef.log) << "Extracted container signature (" << container_signature_buffer.size() << " bytes): ";
       
        // Step 8: Verify container signature using extracted public key
        // Step 8a: Import user public key into HSM
        int64_t user_key_id = -1;
        hb_key_meta_data* user_key_meta_data = nullptr;
        const EcdsaVerifyResult user_import_result = import_ecdsa_key(m_paraRef,
            public_key_pem_vector.data(),
            public_key_pem_vector.size(),
            user_key_id,
            user_key_meta_data);
        if (user_import_result != EcdsaVerifyResult::E_SUCCESS) {
            Log_Debug(m_paraRef.log) << "Failed to import user public key\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
        }

        // Step 8b: Verify container signature using the imported user key ID
        const EcdsaVerifyResult verify_result_container = hsm_akcipher_ecdsa_verify(m_paraRef,
            container_signature_buffer.data(),
            container_signature_buffer.size(),
            hash_str_container.data(),
            hash_str_container.size(),
            user_key_id);

        hb_st_key_deinit();
 
        if (verify_result_container == EcdsaVerifyResult::E_SUCCESS) {
            Log_Debug(m_paraRef.log)  << "Container signature verification successful\n";
            return SignatureVerifyResult::E_SUCCESS;        
        } else {
            Log_Debug(m_paraRef.log)  << "Container signature verification failed\n";
            return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
        }
    } else {
        Log_Debug(m_paraRef.log)  << "Certificate signature verification failed\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
}

std::vector<uint8_t> calculateFileMd5(ComponentParameterRef& m_paraRef, const std::string& file_path)
{
    std::vector<uint8_t> md5_hash;
    const uint8_t rv = bosch::bsw::otaclient::calculateHash(
        m_paraRef, file_path, EVP_md5(), md5_hash);

    if (rv != 0) {
        Log_Debug(m_paraRef.log) << "MD5 calculation failed for file: " << file_path;
        md5_hash.clear();
    } else {
        Log_Debug(m_paraRef.log) << "MD5 calculation successful for file: " << file_path;
    }

    return md5_hash;
}

// parse signature and certificates
static OtaSecurityFileData parseOtaSecurityFile(ComponentParameterRef& m_paraRef,
                                                 const std::vector<uint8_t>& file_data)
{
     OtaSecurityFileData result;

    // file head check "AbupdateSecurityHead0"
    const std::string expected_header = "AbupdateSecurityHead0";
    if (file_data.size() < expected_header.size()) {
        Log_Debug(m_paraRef.log) << "File too small to contain header\n";
        return result;
    }
    const std::string actual_header(reinterpret_cast<const char*>(file_data.data()), 
                                     expected_header.size());
    if (actual_header != expected_header) {
        Log_Debug(m_paraRef.log) << "Invalid file header\n";
        return result;
    }

    // Read fields from the header structure (little endian, starting from offset 20)
    // offset 20-23: struct header size
    // offset 24-27: sig data length (ASCII hex string length)
    // offset 28-31: cert count
    // offset 32-35: total header size (end position of signature data, which is the start of certificates)
    uint32_t sig_data_len   = 0U;
    uint32_t cert_count     = 0U;
    uint32_t total_hdr_size = 0U;

    memcpy(&sig_data_len,   file_data.data() + 24U, sizeof(uint32_t));
    memcpy(&cert_count,     file_data.data() + 28U, sizeof(uint32_t));
    memcpy(&total_hdr_size, file_data.data() + 32U, sizeof(uint32_t));

    Log_Debug(m_paraRef.log) << "sig_data_len: "   << sig_data_len   << "\n";
    Log_Debug(m_paraRef.log) << "cert_count: "     << cert_count     << "\n";
    Log_Debug(m_paraRef.log) << "total_hdr_size: " << total_hdr_size << "\n";

    // Basic validity checks
    if (sig_data_len == 0U || cert_count != 2U) {
        Log_Debug(m_paraRef.log) << "Invalid header fields\n";
        return result;
    }
    if (file_data.size() < static_cast<size_t>(total_hdr_size)) {
        Log_Debug(m_paraRef.log) << "File size (" << file_data.size() 
                                 << ") smaller than header size (" << total_hdr_size << ")\n";
        return result;
    }

    // Step 1: Extract Signature
    // Starting at offset 48, sig_data_len bytes of ASCII hex string -> Convert to binary
    const uint32_t sig_offset = 48U;
    if (file_data.size() < static_cast<size_t>(sig_offset + sig_data_len)) {
        Log_Debug(m_paraRef.log) << "File too small for signature data\n";
        return result;
    }

    const std::string hex_sig_str(
        reinterpret_cast<const char*>(file_data.data() + sig_offset),
        sig_data_len);

    result.signature.reserve(sig_data_len / 2U);
    for (uint32_t i = 0U; i < sig_data_len; i += 2U) {
        const std::string byte_str = hex_sig_str.substr(i, 2U);
        result.signature.push_back(
            static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16)));
    }

    Log_Debug(m_paraRef.log) << "Extracted signature: " << result.signature.size() << " bytes\n";

    // Step 2: Extract two-level certificates (PEM format) starting from total_hdr_size offset
    const std::string cert_section(
        reinterpret_cast<const char*>(file_data.data() + total_hdr_size),
        file_data.size() - total_hdr_size);

    const std::string cert_begin = "-----BEGIN CERTIFICATE-----";
    const std::string cert_end   = "-----END CERTIFICATE-----";

    size_t pos = 0U;
    std::vector<std::string> certs;

    while (pos < cert_section.size()) {
        const size_t begin_pos = cert_section.find(cert_begin, pos);
        if (begin_pos == std::string::npos) {
            break;
        }
        const size_t end_pos = cert_section.find(cert_end, begin_pos);
        if (end_pos == std::string::npos) {
            break;
        }
        const size_t cert_total_len = end_pos + cert_end.size() - begin_pos;
        certs.push_back(cert_section.substr(begin_pos, cert_total_len));
        pos = end_pos + cert_end.size();
    }

    if (certs.size() != 2U) {
        Log_Debug(m_paraRef.log) << "Expected 2 certificates, found: " << certs.size() << "\n";
        result.signature.clear();
        return result;
    }

    // The first one is the signer certificate (GWM OTASIGN)
    result.signer_cert.assign(certs[0].begin(), certs[0].end());
    // The second one is the issuer certificate (IOV OTA SubCA)
    result.issuer_cert.assign(certs[1].begin(), certs[1].end());

    Log_Debug(m_paraRef.log) << "Extracted signer cert: " << result.signer_cert.size() << " bytes\n";
    Log_Debug(m_paraRef.log) << "Extracted issuer cert: " << result.issuer_cert.size() << " bytes\n";

    return result;
}

//parse der format pubkey from PEM format cert
static std::vector<uint8_t> extractDerPubkeyFromPemCert(ComponentParameterRef& m_paraRef,
                                                          const uint8_t* cert_data,
                                                          size_t cert_size)
{
    std::vector<uint8_t> der_pubkey;

    BIO* bio = BIO_new_mem_buf(cert_data, static_cast<int>(cert_size));
    if (bio == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create BIO for cert\n";
        return der_pubkey;
    }

    X509* x509 = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (x509 == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to parse PEM certificate\n";
        return der_pubkey;
    }

    EVP_PKEY* pkey = X509_get_pubkey(x509);
    X509_free(x509);
    if (pkey == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to extract public key\n";
        return der_pubkey;
    }

    uint8_t* der_buf = nullptr;
    const int der_len = i2d_PUBKEY(pkey, &der_buf); // PRQA S 3030
    EVP_PKEY_free(pkey);

    if (der_len <= 0 || der_buf == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to convert public key to DER\n";
        return der_pubkey;
    }

    der_pubkey.assign(der_buf, der_buf + der_len);
    OPENSSL_free(der_buf);

    Log_Debug(m_paraRef.log) << "Extracted DER pubkey: " << der_pubkey.size() << " bytes\n";
    return der_pubkey;
}

//parse pem format pubkey from PEM format cert
static std::vector<uint8_t> extractPemPubkeyFromPemCert(ComponentParameterRef& m_paraRef,
                                                          const uint8_t* cert_data,
                                                          size_t cert_size)
{
    std::vector<uint8_t> pem_pubkey;

    BIO* bio = BIO_new_mem_buf(cert_data, static_cast<int>(cert_size));
    if (bio == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create BIO\n";
        return pem_pubkey;
    }

    X509* x509 = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (x509 == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to parse PEM cert\n";
        return pem_pubkey;
    }

    EVP_PKEY* pkey = X509_get_pubkey(x509);
    X509_free(x509);
    if (pkey == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to extract pubkey\n";
        return pem_pubkey;
    }

    BIO* out_bio = BIO_new(BIO_s_mem());
    if (out_bio == nullptr) {
        EVP_PKEY_free(pkey);
        return pem_pubkey;
    }

    PEM_write_bio_PUBKEY(out_bio, pkey);
    EVP_PKEY_free(pkey);

    char* pem_data = nullptr;
    const long pem_len = BIO_get_mem_data(out_bio, &pem_data);
    if (pem_len > 0 && pem_data != nullptr) {
        pem_pubkey.assign(pem_data, pem_data + pem_len);
    }
    BIO_free(out_bio);

    Log_Debug(m_paraRef.log) << "Extracted PEM pubkey: " << pem_pubkey.size() << " bytes\n";
    return pem_pubkey;
}

//parse TBS and signature from PEM format cert
static CertTbsAndSig extractTbsAndSigFromPemCert(ComponentParameterRef& m_paraRef,
                                                   const std::vector<uint8_t>& cert_pem)
{
    CertTbsAndSig result;

    BIO* bio = BIO_new_mem_buf(cert_pem.data(), static_cast<int>(cert_pem.size()));
    if (bio == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create BIO\n";
        return result;
    }

    X509* x509 = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (x509 == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to parse PEM certificate\n";
        return result;
    }

    // extract tbs
    uint8_t* tbs_buf = nullptr;
    const int tbs_len = i2d_re_X509_tbs(x509, &tbs_buf); // PRQA S 3030
    if (tbs_len <= 0 || tbs_buf == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to extract TBS\n";
        X509_free(x509);
        return result;
    }
    result.tbs.assign(tbs_buf, tbs_buf + tbs_len);
    OPENSSL_free(tbs_buf);

    // extract signature
    const ASN1_BIT_STRING* sig_asn1 = nullptr;
    const X509_ALGOR* sig_alg = nullptr;
    X509_get0_signature(&sig_asn1, &sig_alg, x509);
    if (sig_asn1 == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to extract signature\n";
        X509_free(x509);
        return result;
    }
    result.sig.assign(sig_asn1->data, sig_asn1->data + sig_asn1->length);

    X509_free(x509);

    Log_Debug(m_paraRef.log) << "Extracted TBS: " << result.tbs.size() << " bytes\n";
    Log_Debug(m_paraRef.log) << "Extracted sig: " << result.sig.size() << " bytes\n";

    return result;
}

//verify cert time validation
static bool verifyCertTime(ComponentParameterRef& m_paraRef,
                           const std::vector<uint8_t>& cert_data,
                           const char* cert_name)
{
    BIO* bio = BIO_new_mem_buf(cert_data.data(), cert_data.size());
    if (!bio) {
        Log_Debug(m_paraRef.log) << cert_name << ": BIO_new failed\n";
        return false;
    }

    X509* cert = PEM_read_bio_X509(bio, NULL, NULL, NULL);
    if (!cert) {
        Log_Debug(m_paraRef.log) << cert_name << ": parse cert failed\n";
        BIO_free(bio);
        return false;
    }

    // check notBefore
    if (X509_cmp_current_time(X509_get_notBefore(cert)) > 0) {
        Log_Debug(m_paraRef.log) << cert_name << ": not yet valid\n";
        X509_free(cert);
        BIO_free(bio);
        return false;
    }

    // check notAfter
    if (X509_cmp_current_time(X509_get_notAfter(cert)) < 0) {
        Log_Debug(m_paraRef.log) << cert_name << ": expired\n";
        X509_free(cert);
        BIO_free(bio);
        return false;
    }

    Log_Debug(m_paraRef.log) << cert_name << ": time valid\n";

    X509_free(cert);
    BIO_free(bio);
    return true;
}

static bool verifySignerCN(ComponentParameterRef& m_paraRef,
                           const std::vector<uint8_t>& cert_data)
{
    BIO* bio = BIO_new_mem_buf(cert_data.data(), cert_data.size());
    X509* cert = PEM_read_bio_X509(bio, NULL, NULL, NULL);

    char cn[256] = {0};
    X509_NAME* subject = X509_get_subject_name(cert);
    X509_NAME_get_text_by_NID(subject, NID_commonName, cn, sizeof(cn));

    bool ok = (strcmp(cn, "GWM OTASIGN") == 0);

    if (!ok) {
        Log_Debug(m_paraRef.log) << "Signer CN invalid: " << cn << "\n";
    }

    X509_free(cert);
    BIO_free(bio);

    return ok;
}

//RSA verify using HSM
static bool hsmRsaVerify(ComponentParameterRef& m_paraRef,
                             const std::vector<uint8_t>& pubkey_pem,
                             const std::vector<uint8_t>& tbs,
                             const std::vector<uint8_t>& sig,
                             uint32_t algo)
{
    if (pubkey_pem.empty() || tbs.empty() || sig.empty()) {
        Log_Debug(m_paraRef.log) << "hsmRsaVerify: invalid input\n";
        return false;
    }

    // HSM init
    int64_t hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_init failed: 0x" << std::hex << hb_res << "\n";
        return false;
    }

    const char key_path[] = "/storage/secure/temp_rsa_verify_key";
    const char key_name[] = "temp_rsa_verify_key";

    hb_key_meta_data* key_meta_data = static_cast<hb_key_meta_data*>(
        malloc(sizeof(hb_key_meta_data) + pubkey_pem.size())); // PRQA S 4874, 5259, 3120
    if (key_meta_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to allocate key metadata\n";
        hb_st_key_deinit();
        return false;
    }

    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + pubkey_pem.size()); // PRQA S 2849, 4884
    key_meta_data->version     = 0xbadbeef;
    key_meta_data->key_src     = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0;
    key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
    key_meta_data->keysize     = 2048U;
    key_meta_data->keydata_len = static_cast<uint32_t>(pubkey_pem.size());
    key_meta_data->digest_len  = 0U;
    key_meta_data->store_mode  = 0; //TODO: change to RPMB
    memcpy(&key_meta_data->payload[0], pubkey_pem.data(), pubkey_pem.size()); // PRQA S 2840, 2849, 4884
#ifndef RPMB_ENABLED
    hb_res = hb_st_key_store(&key_path[0], key_meta_data);
    if (hb_res < 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_store failed: 0x" << std::hex << hb_res << "\n";
        free(key_meta_data); // PRQA S 5259
        hb_st_key_deinit();
        return false;
    }

    const int64_t key_id = hb_st_keydesc_import(&key_path[0], key_meta_data, &key_name[0]);
    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "hb_st_keydesc_import failed: 0x" << std::hex << key_id << "\n";
        free(key_meta_data); // PRQA S 5259
        hb_st_key_deinit();
        return false;
    }
#else
    // Non-RPMB path: direct import via hb_secsav_import_raw
    const int64_t key_id = hb_st_key_import(nullptr, key_meta_data);
    if (key_id < 0) {
        Log_Debug(m_paraRef.log) << "hb_st_key_import failed: 0x" << std::hex << key_id << "\n";
        free(key_meta_data); // PRQA S 5259
        return false;
    }
#endif
    Log_Debug(m_paraRef.log) << "key import success, key_id: " << std::dec << key_id << "\n";
    
    // 配置RSA PSS验签
    hb_akcipher_config akcipher_config{};
    hb_akcipher_params akcipher_param{};
    hb_crypto_st context{};
    TEEC_Result ret = TEEC_ERROR_BUSY; // PRQA S 3604
    
    memset(&akcipher_config, 0, sizeof(hb_akcipher_config)); // PRQA S 2849, 4884
    akcipher_config.key    = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(&key_id)); // PRQA S 3030
    akcipher_config.keylen = static_cast<uint32_t>(sizeof(key_id));
    akcipher_config.mode   = EN_MODE_VERIFY;
    akcipher_config.algo   = algo;

    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "hb_akcipher_init failed: 0x" << std::hex << ret << "\n";
        hb_st_key_invalidate(key_id);
        hb_st_key_delete(&key_path[0], key_meta_data);
        free(key_meta_data); // PRQA S 5259
        hb_st_key_deinit();
        return false;
    }

    memset(&akcipher_param, 0, sizeof(hb_akcipher_params)); // PRQA S 2849, 4884
    akcipher_param.algo = algo;
    if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256) {
        akcipher_param.param_type.rsa_pss.saltlen = 32; // RSA_PSS_SALTLEN_MAX
    }

    ret = hb_akcipher_verify(&context, &akcipher_param,
                              tbs.data(),  tbs.size(),
                              sig.data(),  sig.size());

    // 清理
    hb_akcipher_destroy(&context);
    hb_st_key_invalidate(key_id);
    hb_st_key_delete(&key_path[0], key_meta_data);
    free(key_meta_data); // PRQA S 5259
    hb_st_key_deinit();

    if (ret == TEEC_SUCCESS) {
        Log_Debug(m_paraRef.log) << "HSM RSA PSS verify success\n";
        return true;
    }
    Log_Debug(m_paraRef.log) << "HSM RSA PSS verify failed: 0x" << std::hex << ret << "\n";
    return false;
}

//verify certificate chain
static bool verifyCertChain(ComponentParameterRef& m_paraRef,
                             const std::vector<uint8_t>& signer_cert,
                             const std::vector<uint8_t>& issuer_cert,
                             const uint8_t* root_cert_data,
                             size_t root_cert_size)
{
    // Step 0: check cert time validation & signer CN
    // if (!verifyCertTime(m_paraRef, issuer_cert, "issuer")) {
    //     return false;
    // }

    // if (!verifyCertTime(m_paraRef, signer_cert, "signer")) {
    //     return false;
    // }

    // if (!verifySignerCN(m_paraRef, signer_cert)) {
    //     return false;
    // }

    // First verification: Use the Root Certificate's public key to verify the Issuer Certificate
    const std::vector<uint8_t> root_pubkey_pem =
        extractPemPubkeyFromPemCert(m_paraRef, root_cert_data, root_cert_size);
    if (root_pubkey_pem.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to extract root pubkey\n";
        return false;
    }

    const CertTbsAndSig issuer_tbs_sig =
        extractTbsAndSigFromPemCert(m_paraRef, issuer_cert);
    if (issuer_tbs_sig.tbs.empty() || issuer_tbs_sig.sig.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to extract issuer TBS/sig\n";
        return false;
    }

    std::vector<uint8_t> issuer_tbs_data_hash;
    uint8_t hash_result = calculateHash(m_paraRef,"", EVP_sha256(), issuer_tbs_data_hash, 
                                       issuer_tbs_sig.tbs.data(), issuer_tbs_sig.tbs.size());
    if (hash_result != 0) {
        Log_Debug(m_paraRef.log)  << "Failed to calculate issuer tbs hash\n";
        return false;
    }

    if (!hsmRsaVerify(m_paraRef, root_pubkey_pem,
                          issuer_tbs_data_hash, issuer_tbs_sig.sig, TA_ALGO_RSASSA_PKCS1_V1_5_SHA256)) {
        Log_Debug(m_paraRef.log) << "Issuer cert verification by root failed\n";
        return false;
    }
    Log_Debug(m_paraRef.log) << "Issuer cert verified by root OK\n";

    // Second verification: Use the Issuer Certificate's public key to verify the Signer Certificate
    const std::vector<uint8_t> issuer_pubkey_pem =
        extractPemPubkeyFromPemCert(m_paraRef, issuer_cert.data(), issuer_cert.size());
    if (issuer_pubkey_pem.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to extract issuer pubkey\n";
        return false;
    }

    const CertTbsAndSig signer_tbs_sig =
        extractTbsAndSigFromPemCert(m_paraRef, signer_cert);
    if (signer_tbs_sig.tbs.empty() || signer_tbs_sig.sig.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to extract signer TBS/sig\n";
        return false;
    }

    std::vector<uint8_t> signer_tbs_data_hash;
    hash_result = calculateHash(m_paraRef,"", EVP_sha256(), signer_tbs_data_hash, 
                                       signer_tbs_sig.tbs.data(), signer_tbs_sig.tbs.size());
    if (hash_result != 0) {
        Log_Debug(m_paraRef.log)  << "Failed to calculate signer tbs hash\n";
        return false;
    }

    if (!hsmRsaVerify(m_paraRef, issuer_pubkey_pem,
                          signer_tbs_data_hash, signer_tbs_sig.sig, TA_ALGO_RSASSA_PKCS1_V1_5_SHA256)) {
        Log_Debug(m_paraRef.log) << "Signer cert verification by issuer failed\n";
        return false;
    }
    Log_Debug(m_paraRef.log) << "Signer cert verified by issuer OK\n";

    return true;
}

//rsa verify signature
static SignatureVerifyResult rsaPssVerify(ComponentParameterRef& m_paraRef,
                                          const std::string& package_file_path,
                                          const std::vector<uint8_t>& signature,
                                          const std::vector<uint8_t>& signer_cert)
{
    // Step 1: Calculate SHA256 of the update package (Binary)
    std::vector<uint8_t> sha256_hash;
    const uint8_t hash_rv = calculateHash(m_paraRef, package_file_path, EVP_sha256(), sha256_hash);
    if (hash_rv != 0U) {
        Log_Debug(m_paraRef.log) << "Failed to calculate package SHA256\n";
        return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
    }
    Log_Debug(m_paraRef.log) << "SHA256 calculated: " << sha256_hash.size() << " bytes\n";

    // Step 2: Encode the SHA256 result into base64 (without newlines) GWM customer requirement
    BIO* mem_bio = BIO_new(BIO_s_mem());
    BIO* b64_bio = BIO_new(BIO_f_base64());
    if (mem_bio == nullptr || b64_bio == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to create BIO for base64\n";
        BIO_free(b64_bio);
        BIO_free(mem_bio);
        return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
    }

    // Set flag to ensure no newlines are added to the base64 output
    BIO_set_flags(b64_bio, BIO_FLAGS_BASE64_NO_NL);
    BIO_push(b64_bio, mem_bio);
    BIO_write(b64_bio, sha256_hash.data(), static_cast<int>(sha256_hash.size()));
    (void)BIO_flush(b64_bio);

    char* base64_data = nullptr;
    const long base64_len = BIO_get_mem_data(mem_bio, &base64_data); // PRQA S 3030, 2427, 3080
    if (base64_len <= 0 || base64_data == nullptr) {
        Log_Debug(m_paraRef.log) << "Failed to get base64 data\n";
        BIO_free_all(b64_bio);
        return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
    }

    const std::string base64_str(base64_data, static_cast<size_t>(base64_len));
    BIO_free_all(b64_bio);
    Log_Debug(m_paraRef.log) << "Base64 hash: " << base64_str << "\n";

    // Step 3: Calculate SHA256 of the base64 string
    std::vector<uint8_t> final_hash;
    const uint8_t final_rv = calculateHash(m_paraRef, "", EVP_sha256(), final_hash,
        reinterpret_cast<const uint8_t*>(base64_str.data()),
        base64_str.size());
    if (final_rv != 0U) {
        Log_Debug(m_paraRef.log) << "Failed to calculate final SHA256\n";
        return SignatureVerifyResult::E_CONTAINER_HASH_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Final hash: " << final_hash.size() << " bytes\n";

    // Step 4: Extract PEM public key from the signer certificate
    const std::vector<uint8_t> signer_pubkey_pem =
        extractPemPubkeyFromPemCert(m_paraRef, signer_cert.data(), signer_cert.size());
    if (signer_pubkey_pem.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to extract signer pubkey\n";
        return SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL;
    }

    // Step 5: Perform HSM RSA PSS signature verification
    if (!hsmRsaVerify(m_paraRef, signer_pubkey_pem, final_hash, signature, TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256)) {
        Log_Debug(m_paraRef.log) << "RSA PSS verification failed\n";
        return SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL;
    }

    Log_Debug(m_paraRef.log) << "RSA PSS verification successful\n";
    return SignatureVerifyResult::E_SUCCESS;
}

SignatureVerifyResult Otacontainer_OEM_Signature_Verify(
    ComponentParameterRef& m_paraRef,
    const std::string& package_file_path,
    const std::string& security_file_path)
{
    // Input parameter validation
    if (package_file_path.empty() || security_file_path.empty()) {
        Log_Debug(m_paraRef.log) << "Invalid file paths\n";
        return SignatureVerifyResult::E_INVALID_FILE_PATHS;
    }

    // Step 1: Read the security file content
    const std::vector<uint8_t> file_data = read_file_data(m_paraRef, security_file_path);
    if (file_data.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to read security file\n";
        return SignatureVerifyResult::E_ECDSA_FILE_READ_FAIL;
    }

    // Step 2: Parse the file to extract the signature and the two-level certificate chain
    const OtaSecurityFileData parsed = parseOtaSecurityFile(m_paraRef, file_data);
    if (parsed.signature.empty() || parsed.signer_cert.empty() || parsed.issuer_cert.empty()) {
        Log_Debug(m_paraRef.log) << "Failed to parse security file\n";
        return SignatureVerifyResult::E_ECDSA_DATA_MISMATCH;
    }

    // Step 3: Verify the certificate chain: root -> issuer -> signer
    if (!verifyCertChain(m_paraRef,
                          parsed.signer_cert,
                          parsed.issuer_cert,
                          rootCert,
                          sizeof(rootCert))) {
        Log_Debug(m_paraRef.log) << "Certificate chain verification failed\n";
        return SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    }
    Log_Debug(m_paraRef.log) << "Certificate chain verified OK\n";

    // Step 4: Perform RSA PSS verification on the update package
    // sha256(zip) → base64 → sha256 → HSM PSS verify
    return rsaPssVerify(m_paraRef, package_file_path, parsed.signature, parsed.signer_cert);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch