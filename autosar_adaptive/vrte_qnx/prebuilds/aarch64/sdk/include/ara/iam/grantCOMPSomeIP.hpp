// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTCOMSOMEIP_HPP
#define GRANTCOMSOMEIP_HPP

#include "grant.hpp"
#include "grantCOMObject.hpp"
#include <cstdint>
#include <string>

namespace ara {
namespace iam {
namespace grant {

class GrantSomeIP final {
public:
  using SubjectType = std::string;

  GrantSomeIP(std::string subject, uint64_t ServiceId, uint64_t InstanceId,
              uint64_t OperationId, Operations operation);

  GrantSomeIP(const GrantSomeIP &);
  GrantSomeIP &operator=(const GrantSomeIP &) = default;

  GrantSomeIP(GrantSomeIP &&);
  GrantSomeIP &operator=(GrantSomeIP &&) = default;
  ~GrantSomeIP() = default;

  const Grant<std::string, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>> &
  getGrant(void) const;
  bool operator==(const GrantSomeIP &rhs);

private:
  Grant<std::string, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>>
      m_grantSomeIP;
};

} // namespace grant
} // namespace iam
} // namespace ara
#endif // GRANTCOMSOMEIP_HPP