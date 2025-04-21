#ifndef CALDGSTIMPLOPENSSL
#define CALDGSTIMPLOPENSSL

#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "impl_type_hashalgorithm.h"
#include <cstdlib>
#include <functional>
#include <fstream>
#include <unistd.h>
#include <chrono>
#include <sstream>
#include <iomanip>
#include "SecMLog.h"
#include <openssl/evp.h>

#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */
#define SHA256_DIGEST_SIZE 32U
#define SHA512_DIGEST_SIZE 64U

namespace SecManager {
class CalDgstImplOpenssl {
 private:
    /**
     * @brief: calculate the hash value of the file
     * @param in file_path: Absolute Path of the file
     * @param in hashFunction: EVP_sha256() or EVP_sha512()
     * @param out hash_str: hash vaule of the file
     * @return
     *     - 0: success;
     *     - 1: failure
     */
    uint8_t calculateHash(const string &file_path, const EVP_MD *hashFunction,
                          std::vector<uint8_t> &hash_str);

 public:
    CalDgstImplOpenssl();
    /*methods*/
    gethashresult get_hash_openssl(const hashalgorithm hash_alg,
                                   const string &file_path);
};
} // namespace SecManager

#endif // CALDGSTIMPLARMCE