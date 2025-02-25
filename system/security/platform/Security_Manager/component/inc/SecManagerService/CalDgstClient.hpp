#ifndef CALDGSTCLIENT
#define CALDGSTCLIENT

#include "ara/log/logger.h"
#include "impl_type_gethashresult.h"
#include "impl_type_hashalgorithm.h"
#include "CalDgstImpl_ArmCE.hpp"

namespace SecManager {
class CalDgstClient {
 private:
 public:
    CalDgstClient();
    /*methods*/
    gethashresult GetHash(const hashalgorithm hash_alg,
                          const string &file_path) const;
};
} // namespace SecManager

#endif // CALDGSTCLIENT