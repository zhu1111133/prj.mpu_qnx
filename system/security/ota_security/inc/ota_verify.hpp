// Declaration for signature_verify function
#include <string>
#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"
// Define constants for better code maintainability
const size_t CERT_SIGNATURE_OFFSET = 223;
const size_t CERT_SIGNATURE_SIZE = 64;    // Typical ECDSA P256 signature size
const size_t PUBLIC_KEY_OFFSET = 67;
const size_t PUBLIC_KEY_SIZE = 65;        // Typical ECDSA P256 public key size (uncompressed)
const size_t CONTAINER_SIGNATURE_OFFSET = 287;
const size_t CERT_CONTENT_END_OFFSET = 222;
const size_t ECDSA_TOTAL_SIZE = 351;

enum class SignatureVerifyResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_FILE_PATHS,
    E_ECDSA_FILE_READ_FAIL,
    E_ECDSA_DATA_MISMATCH,
    E_CERT_SIGNATURE_EXTRACTION_FAIL,
    E_CONTENT_EXTRACTION_FAIL,
    E_USER_CERT_HASH_FAIL,
    E_CERT_SIGNATURE_VERIFY_FAIL,
    E_PUBLIC_KEY_EXTRACTION_FAIL,
    E_CONTAINER_HASH_FAIL,
    E_CONTAINER_SIGNATURE_EXTRACTION_FAIL,
    E_CONTAINER_SIGNATURE_VERIFY_FAIL
};

enum class EcdsaVerifyResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_PARAMETERS,
    E_INIT_FAIL,
    E_VERIFY_FAIL
};

SignatureVerifyResult signature_verify(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef,int hash_alg, std::string package_file_path, std::string ecdsa_file_path);
// int64_t Ecdsa256_sample(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef);