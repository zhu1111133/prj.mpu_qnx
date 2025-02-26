
// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantCOMPSomeIP.hpp"

namespace ara {
namespace iam {
namespace grant {

/* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
 * parameters number any further", true) */
GrantSomeIP::GrantSomeIP(std::string subject, uint64_t ServiceId,
                         uint64_t InstanceId, uint64_t OperationId,
                         Operations operation)
    : m_grantSomeIP(subject,
                    GrantReqCOMObject<uint64_t, uint64_t, uint64_t>(
                        ServiceId, InstanceId, OperationId, operation)) {}

GrantSomeIP::GrantSomeIP(const GrantSomeIP &rhs)
    : m_grantSomeIP(rhs.m_grantSomeIP) {}

GrantSomeIP::GrantSomeIP(GrantSomeIP &&rhs)
    : m_grantSomeIP(std::move(rhs.m_grantSomeIP)) {}

const Grant<std::string, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>> &
GrantSomeIP::getGrant(void) const {
  return m_grantSomeIP;
}

bool GrantSomeIP::operator==(const GrantSomeIP &rhs) {
  if (m_grantSomeIP == rhs.m_grantSomeIP) {
    return true;
  }
  return false;
}

} // namespace grant
} // namespace iam
} // namespace ara
