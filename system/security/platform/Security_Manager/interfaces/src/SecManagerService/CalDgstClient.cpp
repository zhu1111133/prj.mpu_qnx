#include <cstdlib>
#include <functional>

/* Include ara-libs */
#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "impl_type_gethashrequest.h"
#include "impl_type_gethashresult.h"
#include "CalDgstClient.hpp"
#include "SecMLog.h"

namespace SecManager {
CalDgstClient::CalDgstClient(/* args */) {
    SECM_LOG_I() << "CalDgstClient Construct called.";
}

gethashresult CalDgstClient::GetHash(const hashalgorithm hash_alg,
                                     const string &file_path) const {
    gethashresult rv;
    rv.result = crypresult::FAILURE;
    rv.hash_str.assign(32, 0);
    const std::shared_ptr<SecManager::CalDgstImplArmCE> cal_dgst_impl_armcel =
        std::make_shared<SecManager::CalDgstImplArmCE>();
#ifndef GOOGLE_TEST
    if (cal_dgst_impl_armcel != nullptr) {
        rv = cal_dgst_impl_armcel->get_hash_arm_ce(hash_alg, file_path);
    } else {
        SECM_LOG_E() << "make CalDgstImplArmCE Ptr failed.";
    }
#else
    rv = cal_dgst_impl_armcel->get_hash_arm_ce(hash_alg, file_path);
#endif
    return rv;
}
}  // namespace SecManager
