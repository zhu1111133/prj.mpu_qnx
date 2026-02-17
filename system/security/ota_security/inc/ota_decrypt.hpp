#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"

enum class AesDecryptResult : uint8_t {
    E_SUCCESS = 0,
    E_INVALID_PARAMETERS,
    E_INIT_FAIL,
    E_UPDATE_FAIL,
    E_HASH_MISMATCH,
    E_FINAL_FAIL
};

AesDecryptResult aes_ctr_decrypt_file(bosch::bsw::otaclient::ComponentParameterRef& m_paraRef, const std::string& encrypted_file_path,
                                     const std::string& decrypted_file_path);