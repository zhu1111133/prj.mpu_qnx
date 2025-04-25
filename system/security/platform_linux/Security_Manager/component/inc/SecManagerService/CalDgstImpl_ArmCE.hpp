#ifndef CALDGSTIMPLARMCE
#define CALDGSTIMPLARMCE

#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "impl_type_hashalgorithm.h"
#include <cstdlib>
#include <functional>
#include <fstream>
#include <unistd.h>
/* Include ara-libs */
#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "kcapi.h"
#include "SecMLog.h"

#define FILE_BUFFER_SIZE 10485760 /* 1024*1024*10 */
#define SHA256_DIGEST_SIZE 32U
#define SHA512_DIGEST_SIZE 64U

namespace SecManager {
class CalDgstImplArmCE {
 private:
    // std::shared_ptr<CrypVerifyPKCSImpl> mCrypVerifyPKCSImplPtr{nullptr};
 public:
    CalDgstImplArmCE();
    /*methods*/
    virtual gethashresult get_hash_arm_ce(const hashalgorithm hash_alg,
                                          const string &file_path);
};
} // namespace SecManager

#endif // CALDGSTIMPLARMCE