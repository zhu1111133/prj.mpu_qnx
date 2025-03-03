// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantRequestPIPC.hpp"

namespace ara {
namespace iam {
namespace grantrequest {
GrantRequestPIPC::GrantRequestPIPC(
    std::shared_ptr<
        ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>>
        store,
    const bool isAccessEnabled)
    : IGrantRequest(), m_store(store), m_isAccessEnabled(isAccessEnabled) {}
    
GrantRequestPIPC::GrantRequestPIPC(GrantRequestPIPC const &rhs)
    : IGrantRequest(rhs), m_store(rhs.m_store),
      m_isAccessEnabled(rhs.m_isAccessEnabled) {}

GrantRequestPIPC &GrantRequestPIPC::operator=(GrantRequestPIPC const &rhs) {
  if (this != &rhs) {
    // IGrantRequest::operator=(rhs);
    m_store = rhs.m_store;
  }
  return *this;
}

// Move constructor
GrantRequestPIPC::GrantRequestPIPC(GrantRequestPIPC &&rhs)
    : IGrantRequest(std::move(rhs)), m_store(std::move(rhs.m_store)),
      m_isAccessEnabled(std::move(rhs.m_isAccessEnabled)) {}

// Move assignment operator
GrantRequestPIPC &GrantRequestPIPC::operator=(GrantRequestPIPC &&rhs) {
  if (this != &rhs) {
    m_store = std::move(rhs.m_store);
  }
  return *this;
}

/* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
 * parameters number any further", true) */
bool GrantRequestPIPC::IsGrantExists(
    const uint64_t subject, const uint64_t ServiceId, const uint64_t InstanceId,
    const uint64_t OperationId,
    const ara::iam::grant::Operations Operation) const {
  if (!m_isAccessEnabled) {
    std::cout << "Local Access Control is Disabled." << std::endl;
    return true; // Assuming true means access is granted when control is
                 // disabled.
  }

  ara::iam::grant::GrantPIPC grantPIPC{subject, ServiceId, InstanceId,
                                       OperationId, Operation};
  return m_store->IsGrantExists(grantPIPC);
}

bool GrantRequestPIPC::IsGrantedOfferService(const uint64_t subject,
                                             const uint16_t ServiceId,
                                             const uint32_t InstanceId) const {
  uint64_t OperationId {static_cast<uint64_t>(0x01)};
  return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId,
                             ara::iam::grant::Operations::offerService);
}

bool GrantRequestPIPC::IsGrantedFindService(const uint64_t subject,
                                            const uint16_t ServiceId,
                                            const uint32_t InstanceId) const {
  uint64_t OperationId {static_cast<uint64_t>(0x02)};
  return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId,
                             ara::iam::grant::Operations::findService);
}

/* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
 * parameters number any further", true) */
bool GrantRequestPIPC::IsGrantedRequiredComponent(
    const uint64_t subject, const uint16_t ServiceId, const uint32_t InstanceId,
    const uint16_t ComponentID) const {
  return this->IsGrantExists(subject, ServiceId, InstanceId, ComponentID,
                             ara::iam::grant::Operations::MethodEventField);
}

} // namespace grantrequest
} // namespace iam
} // namespace ara
