#ifndef SIGN_VERIFY_H
#define SIGN_VERIFY_H

#include "sign_verify_type_define.h"
#include <iostream>
#include <fstream>
#include "openssl/sha.h"
#include "openssl/rsa.h"
#include "openssl/pem.h"
#include "openssl/err.h"
#include <memory>
#include <iomanip>
#include <chrono>
#include <sstream>

namespace bosch {
namespace bsw {
namespace security {

class SigVerify {
 public:
    using Ptr = std::shared_ptr<SigVerify>;
    SigVerify();
    /// Copy Semantics
    SigVerify(const SigVerify &) = default;
    /// Move Semantics
    SigVerify(SigVerify &&that) noexcept = default;
    /// Copy Semantics
    SigVerify &operator=(const SigVerify &that) = default;
    /// Move Semantics
    SigVerify &operator=(SigVerify &&) = default;
    /// destructor
    ~SigVerify() = default;
    gethashresult GetHash(const gethashrequest &hash_req) const;
    crypresult RsaVerify(const rsaverifyrequest &rsa_ver_req) const;

 private:
    gethashresult GetHash_imp(const hashalgorithm hash_alg,
                              const std::string &file_path) const;
    crypresult RsaVerify_imp(const rsa_public_key_list key_id,
                             const rsaalrorithm sig_alg,
                             const std::vector<uint8_t> &hash_str,
                             const std::vector<uint8_t> &sig_str) const;
    bool verifyRSAPSS(const std::string &publicKeyFilePath,
                      const std::vector<uint8_t> &hash,
                      const std::vector<uint8_t> &signature) const;
};

}  // namespace security
}  // namespace bsw
}  // namespace bosch

#endif
