// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantRequestSomeIP.hpp"

namespace ara {
namespace iam {
namespace grantrequest {

GrantRequestSomeIP::GrantRequestSomeIP(

    std::shared_ptr<
        ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
        store,
    bool isAccessEnabled)
    : IGrantRequest(), m_store(store), m_isAccessEnabled(isAccessEnabled) {}
    
GrantRequestSomeIP::GrantRequestSomeIP(GrantRequestSomeIP const &rhs)
    : IGrantRequest(rhs), m_store(rhs.m_store),
      m_isAccessEnabled(rhs.m_isAccessEnabled) {}

GrantRequestSomeIP &GrantRequestSomeIP::operator=(GrantRequestSomeIP const &rhs) {
  if (this != &rhs) {
    // IGrantRequest::operator=(rhs);
    m_store = rhs.m_store;
  }
  return *this;
}

// Move constructor
GrantRequestSomeIP::GrantRequestSomeIP(GrantRequestSomeIP &&rhs)
    : IGrantRequest(std::move(rhs)), m_store(std::move(rhs.m_store)),
      m_isAccessEnabled(std::move(rhs.m_isAccessEnabled)) {}

// Move assignment operator
GrantRequestSomeIP &GrantRequestSomeIP::operator=(GrantRequestSomeIP &&rhs) {
  if (this != &rhs) {
    m_store = std::move(rhs.m_store);
  }
  return *this;
}

/* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
 * parameters number any further", true) */
bool GrantRequestSomeIP::IsGrantExists(
    const std::string subject, const uint64_t ServiceId,
    const uint64_t InstanceId, const uint64_t OperationId,
    const ara::iam::grant::Operations Operation) const {
  if (m_isAccessEnabled == true) {
    ara::iam::grant::GrantSomeIP grantSomeIP{subject, ServiceId, InstanceId,
                                             OperationId, Operation};
    return m_store->IsGrantExists(grantSomeIP);
  }
  std::cout << "Remote Access Control is Disabled." << std::endl;
  return true;
}

bool GrantRequestSomeIP::IsGrantedOfferService(
    const std::string subject, const uint16_t ServiceId,
    const uint32_t InstanceId) const {
  uint64_t OperationId {static_cast<uint64_t>(0x01)};
  return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId,
                             ara::iam::grant::Operations::offerService);
}

bool GrantRequestSomeIP::IsGrantedFindService(const std::string subject,
                                              const uint16_t ServiceId,
                                              const uint32_t InstanceId) const {
  uint64_t OperationId {static_cast<uint64_t>(0x02)};
  return this->IsGrantExists(subject, ServiceId, InstanceId, OperationId,
                             ara::iam::grant::Operations::findService);
}

/* RULECHECKER_comment(1, 2, check_max_parameters,"Cannot reduce the
 * parameters number any further", true) */
bool GrantRequestSomeIP::IsGrantedRequiredComponent(
    const std::string subject, const uint16_t ServiceId,
    const uint32_t InstanceId, const uint16_t ComponentID) const {
  return this->IsGrantExists(subject, ServiceId, InstanceId, ComponentID,
                             ara::iam::grant::Operations::MethodEventField);
}

} // namespace grantrequest
} // namespace iam
} // namespace ara
