// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTCOMPIPC_HPP
#define GRANTCOMPIPC_HPP

#include "grant.hpp"
#include "grantCOMObject.hpp"
#include <cstdint>

namespace ara {
namespace iam {
namespace grant {

class GrantPIPC final {
public:
  using SubjectType = uint64_t;

  GrantPIPC(const uint64_t subject, uint64_t ServiceId, uint64_t InstanceId,
            uint64_t OperationId, Operations operation);

  GrantPIPC(const GrantPIPC &);
  GrantPIPC &operator=(const GrantPIPC &) = default;
  GrantPIPC(GrantPIPC &&);
  GrantPIPC &operator=(GrantPIPC &&) = default;

  ~GrantPIPC() = default;
  const Grant<uint64_t, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>> &
  getGrant(void) const;
  bool operator==(const GrantPIPC &rhs);

private:
  Grant<uint64_t, GrantReqCOMObject<uint64_t, uint64_t, uint64_t>> m_grantPIPC;
};

} // namespace grant
} // namespace iam
} // namespace ara

#endif // GRANTCOMPIPC_HPP
