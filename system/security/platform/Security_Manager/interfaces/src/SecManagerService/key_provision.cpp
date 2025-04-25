#include "key_provision.hpp"

#include <openssl/pkcs12.h>
#include <openssl/evp.h>
#include <openssl/x509.h>
#include <openssl/pem.h>
#include <vector>
#include <chrono>

#include <fstream>

namespace TEE_CLIENT {

std::map<uint8_t, uint32_t> CustomerKeyList = {{KEY_191A, KEY_191A_SIZE},
                                               {KEY_0102, KEY_0102_SIZE},
                                               {KEY_PUBKEY, KEY_PUBKEY_SIZE},
                                               {KEY_RPA, KEY_PRA_SIZE}};

struct OpenSSLDeleter {
    void operator()(EVP_PKEY *p) const { EVP_PKEY_free(p); }
    void operator()(X509 *x) const { X509_free(x); }
    void operator()(STACK_OF(X509) * s) const {
        sk_X509_pop_free(s, X509_free);
    }
    void operator()(PKCS12 *p12) const { PKCS12_free(p12); }
};

KeyProv::KeyProv()
    : TEE_CLIENT::GPClient(TEE_CLIENT::KEY_PROV_UUID), service_ready_(false),
      rpmb_ready_(false) {
    service_ready_ = Initialize();
}

bool KeyProv::Initialize() {
    /* open Global TEE session */
    TEE_CLIENT::ErrorCode result = OpenSession(&(ta_session_.session));
    if (TEE_CLIENT::ErrorCode::Success != result) {
        SECM_LOG_E() << "Error Opening TA Session (" << (uint32_t)result << ")";
        return false;
    }
    uint32_t life_cycle = 0;
    if (hb_lifecycle_read(&life_cycle) == 0) {
        if (life_cycle == LIFECYCLE_OHP || life_cycle == LIFECYCLE_IFD) {
            SECM_LOG_D() << "Current HR Life Cycle is (" << life_cycle
                         << "), Save Data to RPMB";
            rpmb_ready_ = true;
        }
    } else {
        return false;
    }
    return true;
}

bool KeyProv::IsServiceValid() { return service_ready_; }

KeyProv::~KeyProv() {
    if (nullptr != ta_session_.session) {
        /* close TA session */
        CloseSession(ta_session_.session);
        ta_session_.session = nullptr;
    }
}

TEE_CLIENT::ErrorCode KeyProv::ResetRPAKey(const std::vector<uint8_t> &data) {
    return StoreRPAKey(RESET_RPA_KEY, data);
}

TEE_CLIENT::ErrorCode KeyProv::GetRPAKeyStatusInternal(uint8_t *key_status) {
    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_GET_RPA_KEY_STATUS_REQUEST)};

    res = SecManager::SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        SecManager::DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_GET_RPA_KEY_STATUS_REQUEST),
        req_data, resp_data);

    if (res == 0 && resp_data.at(0) == 0) {
        if (resp_data.at(1) == KEY_PROVISIONED) {
            *key_status = KEY_PROVISIONED;
        } else {
            *key_status = KEY_NOT_PROVISIONED;
        }
        SECM_LOG_I() << "Success Get RPA Key Status: (" << resp_data.at(1)
                     << ")";
    } else {
        SECM_LOG_E() << "Failed to Get RPA Key Status Res:(" << resp_data.at(0)
                     << ")";
    }
    return TEE_CLIENT::ErrorCode::TaGenericError;
}

TEE_CLIENT::ErrorCode KeyProv::StoreRPAKey(uint8_t op_code,
                                           const std::vector<uint8_t> &data) {
    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data(op_code);

    req_data.insert(req_data.end(), data.begin(), data.end());

    res = SecManager::SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        SecManager::DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_SET_RPA_KEY_REQUEST),
        req_data, resp_data);

    SECM_LOG_D() << "Store RPA Key OP Code: (" << op_code << ") Data Size: ("
                 << resp_data.size() << ") Res: " << res;

    if (res == 0) {
        if (resp_data.at(0) == 0) {
            SECM_LOG_I() << "Store RPA Key Success, Op Code(" << op_code << ")";
            return TEE_CLIENT::ErrorCode::Success;
        } else if (resp_data.at(0) == CODE_NRC22) {
            SECM_LOG_E() << "Forbid to Rewrite RPA Key, OP Code(" << op_code
                         << ")";
            return TEE_CLIENT::ErrorCode::RewriteForbid;
        }
    }
    SECM_LOG_E() << "Store RPA Key Failed, OP Code(" << op_code << ")";
    return TEE_CLIENT::ErrorCode::TaGenericError;
}

TEE_CLIENT::ErrorCode KeyProv::StoreSecData(uint8_t key_index,
                                            const std::vector<uint8_t> &data) {
    uint32_t params_in[4] = {0};
    uint32_t values_out[4] = {0};
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    // Sanity Check
    auto iter = CustomerKeyList.find(key_index);
    if (iter != CustomerKeyList.end()) {
        if (iter->second != data.size()) {
            SECM_LOG_E() << "Data Index(" << key_index << ") Size ("
                         << data.size() << ")is Not Correct";
            return TEE_CLIENT::ErrorCode::InvalidParam;
        }
    } else {
        SECM_LOG_E() << "Data Index(" << key_index << ") is Not Supported";
        return TEE_CLIENT::ErrorCode::InvalidParam;
    }

    if (key_index == KEY_RPA) {
        return StoreRPAKey(SET_RPA_KEY, data);
    }

    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = key_index;
        params_in[2] = DISABLE_REWRITE;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = key_index;
        params_in[2] = ENABLE_REWRITE;
    }

    result = StoreSecDataInternal(params_in, values_out, data);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        if (CODE_NRC22 == values_out[0]) {
            SECM_LOG_E() << "Forbid to Rewrite Key with Index(" << key_index
                         << ")";
            return TEE_CLIENT::ErrorCode::RewriteForbid;
        } else {
            SECM_LOG_I() << "Successful to Store Key with Index(" << key_index
                         << ")";
            return TEE_CLIENT::ErrorCode::Success;
        }
    }

    SECM_LOG_E() << "Failed to Store Key with Index(" << key_index << ")";
    return TEE_CLIENT::ErrorCode::TaGenericError;
}

TEE_CLIENT::ErrorCode KeyProv::RetrievePubKeyCheckSum(
    std::vector<uint8_t> &data) {
    uint32_t params_in[4] = {0};
    uint32_t values_out[4] = {0};
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = KEY_PUBKEY;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = KEY_PUBKEY;
    }

    result = RetrieveSecDataInternal(GET_PUBKEY_CHECKSUM, params_in, values_out,
                                     data);
    if (result == TEE_CLIENT::ErrorCode::Success &&
        data.size() == KEY_PUBKEY_CHECKSUM_SIZE) {
        SECM_LOG_I() << "Success Retrieve Public Key CheckSum";
    } else {
        SECM_LOG_E() << "Failed to Retrieve Public Key CheckSum Res:("
                     << (uint32_t)result << ")";
    }
    return result;
}

TEE_CLIENT::ErrorCode KeyProv::RetrieveSecData(uint8_t key_index,
                                               std::vector<uint8_t> &data) {
    uint32_t params_in[4] = {0};
    uint32_t values_out[4] = {0};
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = key_index;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = key_index;
    }

    result = RetrieveSecDataInternal(GET_SEC_DATA, params_in, values_out, data);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        SECM_LOG_I() << "Success Retrieve Index:("
                     << ara::log::HexFormat(key_index) << ") Data";
    } else {
        SECM_LOG_E() << "Failed to Retrieve Index:("
                     << ara::log::HexFormat(key_index) << ") Data. Error Code:("
                     << (uint32_t)result << ")";
    }
    return result;
}

TEE_CLIENT::ErrorCode KeyProv::GetKeyStatus(uint8_t key_index,
                                            uint8_t *key_status) {
    uint32_t params_in[4] = {0};
    uint32_t values_out[4] = {0};

    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    if (key_index == KEY_RPA) {
        return GetRPAKeyStatusInternal(key_status);
    }

    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = key_index;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = key_index;
    }

    result = InvokeCommand(ta_session_, GET_DATA_STATUS, params_in, values_out);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        if (values_out[0] == KEY_PROVISIONED) {
            *key_status = KEY_PROVISIONED;
        } else {
            *key_status = KEY_NOT_PROVISIONED;
        }
        SECM_LOG_I() << "Success Get Key Status: (" << *key_status << ")";
    } else {
        SECM_LOG_E() << "Failed to Get Key Status Res:(" << result << ")";
    }
    return result;
}

TEE_CLIENT::ErrorCode KeyProv::StoreSecDataInternal(
    uint32_t params_in[4], uint32_t values_out[4],
    const std::vector<uint8_t> &data) {
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    // std::chrono::time_point<std::chrono::high_resolution_clock>
    // start_time,
    //     end_time;
    // std::chrono::milliseconds duration;
    if (data.size() <= 0 || data.size() > MAX_KEY_SIZE) {
        SECM_LOG_E()
            << "FAILED, Max Data Size Less than 8K, Current Data Size is:("
            << data.size() << ")";
        return TEE_CLIENT::ErrorCode::InvalidParam;
    }

    ta_session_.shared_mem_size = MAX_KEY_SIZE;
    result = AllocateSharedMem(ta_session_.session, &(ta_session_.shared_mem),
                               ta_session_.shared_mem_size);
    if (TEE_CLIENT::ErrorCode::Success != result) {
        SECM_LOG_E() << "AllocateSharedMem FAILED, Res(" << result << ")";
        goto err;
    }

    // start_time = std::chrono::high_resolution_clock::now();

    result = InvokeCommand(ta_session_, STORE_SEC_DATA, params_in, values_out,
                           data);
    if (TEE_CLIENT::ErrorCode::Success != result) {
        SECM_LOG_E() << "Store Data FAILED, Res(" << result << ")";
    }
    // end_time = std::chrono::high_resolution_clock::now();
    // duration =
    // std::chrono::duration_cast<std::chrono::milliseconds>(endTime
    // -
    //                                                                  startTime);
    // SECM_LOG_E() << "InvokeCommand elapsed time: ()" << duration.count()
    // <<
    // ")";

err:
    FreeSharedMem(ta_session_.shared_mem);
    ta_session_.shared_mem = nullptr;
    return result;
}

TEE_CLIENT::ErrorCode KeyProv::RetrieveSecDataInternal(
    const uint32_t command_id, uint32_t params_in[4], uint32_t values_out[4],
    std::vector<uint8_t> &data) {
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;

    ta_session_.shared_mem_size = MAX_KEY_SIZE;
    result = AllocateSharedMem(ta_session_.session, &(ta_session_.shared_mem),
                               ta_session_.shared_mem_size);
    if (TEE_CLIENT::ErrorCode::Success != result) {
        SECM_LOG_E() << "AllocateSharedMem FAILED, Res(" << result << ")";
        goto err;
    }

    // std::vector<uint8_t> out_vec;
    result = InvokeCommand(ta_session_, command_id, params_in, values_out,
                           data);
    if (TEE_CLIENT::ErrorCode::Success != result) {
        SECM_LOG_E() << "Retrieve Data FAILED, Res(" << result << ")";
    }

err:
    FreeSharedMem(ta_session_.shared_mem);
    ta_session_.shared_mem = nullptr;
    return result;
}

TEE_CLIENT::ErrorCode KeyProv::ProvionSWk1SWk2(
    const std::vector<uint8_t> &swk1, const std::vector<uint8_t> &swk2) {

    std::vector<uint8_t> private_key;
    std::vector<uint8_t> certificate;
    std::array<uint32_t, 4> params_in;
    std::array<uint32_t, 4> values_out;
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::GenericError;

    if (!ParserPkcs12Cert(swk1, swk2, private_key, certificate)) {
        SECM_LOG_E() << "Error: Parser PKCS12 Data Failed";
        return TEE_CLIENT::ErrorCode::ParserP12Failed;
    }

    // store private key
    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = KEY_SWK1K2_PK;
        params_in[2] = DISABLE_REWRITE;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = KEY_SWK1K2_PK;
        params_in[2] = ENABLE_REWRITE;
    }

    result = StoreSecDataInternal(&params_in[0], &values_out[0], private_key);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        if (CODE_NRC22 == values_out[0]) {
            SECM_LOG_E() << "Forbid to Rewrite Key with Index(" << KEY_SWK1K2_PK
                         << ")";
            return TEE_CLIENT::ErrorCode::RewriteForbid;
        } else {
            SECM_LOG_E() << "Successful to Store Key with Index("
                         << KEY_SWK1K2_PK << ")";
        }
    }

    memset(&params_in[0], 0, sizeof(params_in));
    memset(&values_out[0], 0, sizeof(values_out));
    // store private key
    if (rpmb_ready_) {
        params_in[0] = STORE_RPMB;
        params_in[1] = KEY_SWK1K2_CERT;
        params_in[2] = DISABLE_REWRITE;
    } else {
        params_in[0] = STORE_SFS;
        params_in[1] = KEY_SWK1K2_CERT;
        params_in[2] = ENABLE_REWRITE;
    }

    result = StoreSecDataInternal(&params_in[0], &values_out[0], certificate);
    if (result == TEE_CLIENT::ErrorCode::Success) {
        if (CODE_NRC22 == values_out[0]) {
            SECM_LOG_E() << "Forbid to Rewrite CERT with Index("
                         << KEY_SWK1K2_CERT << ")";
            return TEE_CLIENT::ErrorCode::RewriteForbid;
        } else {
            SECM_LOG_E() << "Successful to Store CERT with Index("
                         << KEY_SWK1K2_CERT << ")";
            result = TEE_CLIENT::ErrorCode::Success;
        }
    }

    return result;
}

bool KeyProv::ParserPkcs12Cert(const std::vector<uint8_t> &swk1,
                               const std::vector<uint8_t> &swk2,
                               std::vector<uint8_t> &private_key,
                               std::vector<uint8_t> &certificate) {
    if (swk1.empty() || swk2.empty()) {
        SECM_LOG_E() << "SWK1K2 is Empty";
        return false;
    }

    const unsigned char *p12_data = swk1.data();
    std::unique_ptr<PKCS12, OpenSSLDeleter> p12(
        d2i_PKCS12(nullptr, &p12_data, swk1.size()));
    if (!p12) {
        SECM_LOG_E() << "Failed to Parse PKCS#12 Structure";
        return false;
    }

    std::unique_ptr<EVP_PKEY, OpenSSLDeleter> pkey;
    std::unique_ptr<X509, OpenSSLDeleter> cert;
    std::unique_ptr<STACK_OF(X509), OpenSSLDeleter> ca;

    EVP_PKEY *raw_pkey = nullptr;
    X509 *raw_cert = nullptr;
    STACK_OF(X509) *raw_ca = nullptr;

    if (!PKCS12_parse(p12.get(), reinterpret_cast<const char *>(swk2.data()),
                      &raw_pkey, &raw_cert, &raw_ca)) {
        SECM_LOG_E() << "Failed to Extract PKCS#12 Contents";
        return false;
    }

    pkey.reset(raw_pkey);
    cert.reset(raw_cert);
    ca.reset(raw_ca);

    // Convert private key to DER format
    if (pkey) {
        BIO *bio = BIO_new(BIO_s_mem());
        if (!bio) {
            SECM_LOG_E() << "Failed to Create BIO for Private Key";
            return false;
        }
        i2d_PrivateKey_bio(bio, pkey.get());
        char *key_data;
        std::size_t key_len = static_cast<std::size_t>(
            BIO_get_mem_data(bio, &key_data));
        private_key.assign(key_data, key_data + key_len);
        BIO_free(bio);
    }

    // Convert certificate to DER format
    if (cert) {
        BIO *bio = BIO_new(BIO_s_mem());
        if (!bio) {
            SECM_LOG_E() << "Failed to Create BIO for Certificate";
            return false;
        }
        i2d_X509_bio(bio, cert.get());
        char *cert_data;
        std::size_t cert_len = static_cast<std::size_t>(
            BIO_get_mem_data(bio, &cert_data));
        certificate.assign(cert_data, cert_data + cert_len);
        BIO_free(bio);
    }

    return true;
}

TEE_CLIENT::ErrorCode KeyProv::VerifySignatureWithKey(
    const std::vector<uint8_t> &sig, const std::vector<uint8_t> &digest,
    uint8_t algorithm) {
    TEE_CLIENT::ErrorCode result = TEE_CLIENT::ErrorCode::TaGenericError;
    // sanity check
    if (sig.size() <= 0 || digest.size() <= 0) {
        SECM_LOG_E() << "FAILED, Invalid data size, signature:(" << sig.size()
                     << ") digest:()" << digest.size() << ")";
        return TEE_CLIENT::ErrorCode::InvalidParam;
    }

    return result;
}
}  // namespace TEE_CLIENT
