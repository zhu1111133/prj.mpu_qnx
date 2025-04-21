#ifndef CALDGSTIMPLARMCE
#define CALDGSTIMPLARMCE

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
/* Include ara-libs */

#include "sha256.h"
#include "SecMLog.h"

#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */
#define SHA224_DIGEST_SIZE 28U
#define SHA256_DIGEST_SIZE 32U
#define SHA512_DIGEST_SIZE 64U

namespace SecManager {
class CalDgstImplArmCE {
 private:
    /**
     * @brief: calculate the hash value of the file
     * @param in file_path: Absolute Path of the file
     * @param out hash_str: hash(sha256) vaule of the file
     * @return
     *     - 0: success;
     *     - 1: file operation failure
     *     - -1: armce_sha256_init failure
     *     - -2: armce_sha256_starts failure
     *     - -3: armce_sha256_update failure
     *     - -4: armce_sha256_final failure
     */
    int calculateHash(const string &file_path, std::vector<uint8_t> &hash_str);

 public:
    CalDgstImplArmCE();
    /**
     * @brief: calculate the hash value of the file
     * @param in file_path: Absolute Path of the file
     * @param in hash_alg: SHA_256 or SHA_512
     * @return
     *     gethashresultvalue.result: SUCCESS
     *     gethashresultvalue.hash_str: hash value if gethashresultvalue.result
     *                                  is SUCCESS
     *     gethashresultvalue.result: FAILURE
     */
    virtual gethashresult get_hash_arm_ce(const hashalgorithm hash_alg,
                                          const string &file_path);
};
}  // namespace SecManager

#endif  // CALDGSTIMPLARMCE
