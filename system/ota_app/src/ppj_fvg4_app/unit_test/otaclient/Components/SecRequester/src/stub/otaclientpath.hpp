#ifndef OTACLIENTPATH_HPP
#define OTACLIENTPATH_HPP

#include <string>

namespace bosch {
namespace bsw {
namespace ota_paths {
inline const std::string SECURE_CONTAINER_PATH = "/tmp/update_enc_signed.zip";
inline const std::string SECURE_ENCRYPT_CONTAINER_PATH = "/tmp/update_enc.zip";
inline const std::string SECURE_DECRYPT_CONTAINER_PATH = "/tmp/update_dec.zip";
inline const std::string SECURE_HEADER_PATH = "/tmp/update.header";
inline const std::string SECURE_ECDSA_PATH = "/tmp/update.ecdsa";
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif  // OTACLIENTPATH_HPP
